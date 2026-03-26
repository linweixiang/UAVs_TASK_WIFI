#include <rclcpp/rclcpp.hpp>
#include "PX4CtrlFSM.h"
#include <signal.h>
#include <rclcpp/qos.hpp>

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::NodeOptions options;
    options.arguments(std::vector<std::string>(argv, argv + argc));
    options.allow_undeclared_parameters(true);
    options.automatically_declare_parameters_from_overrides(true);
    rclcpp::QoS px4_qos_profile = rclcpp::QoS(rclcpp::KeepLast(10))
        .best_effort()
        .durability_volatile();

    rclcpp::QoS reliable_qos = rclcpp::QoS(rclcpp::KeepLast(10))
        .reliable()
        .durability_volatile();

 
    auto node = std::make_shared<rclcpp::Node>("px4ctrl", options);
    node->set_parameter(rclcpp::Parameter("use_sim_time", true));
    // 等价于 ros::Duration(1.0).sleep();
    rclcpp::sleep_for(std::chrono::seconds(1));

    Parameter_t param;
    // 这里你需要在 Parameter_t 里
    // 把 config_from_ros_handle(ros::NodeHandle)
    // 改成接收 rclcpp::Node::SharedPtr
    
    param.config_from_node(node);
  
    LinearControl controller(param);
    PX4CtrlFSM fsm(param, controller, node);
 
    /* ======================= Subscribers from PX4======================= */

    auto state_sub =
        node->create_subscription<px4_msgs::msg::VehicleStatus>(
            "out/vehicle_status",
            px4_qos_profile,
            [&fsm,node](const px4_msgs::msg::VehicleStatus::SharedPtr pMsg){
                try {
                    fsm.state_data.feed(pMsg, node);
                }
                catch (const std::exception &e) {
                    RCLCPP_ERROR(node->get_logger(), 
                        "Error in state_sub callback: %s", e.what());
                }
            });
  

    auto extended_state_sub =
        node->create_subscription<px4_msgs::msg::VehicleLandDetected>(
            "out/vehicle_land_detected",
            px4_qos_profile,
            [&fsm,node](const px4_msgs::msg::VehicleLandDetected::SharedPtr pMsg){
                try 
                {
                    fsm.extended_state_data.feed(pMsg, node);
                }
                catch (const std::exception &e) {
                    RCLCPP_ERROR(node->get_logger(), 
                        "Error in extended_state_data callback: %s", e.what());
                }
            });

    
    std::string odom_world_topic = "odom";
    fsm.odom_pub_ =
        node->create_publisher<nav_msgs::msg::Odometry>(
            odom_world_topic, reliable_qos);
 

    auto odom_sub =
        node->create_subscription<px4_msgs::msg::VehicleOdometry>(
            "out/vehicle_odometry",
            px4_qos_profile,
            [&fsm,node](const px4_msgs::msg::VehicleOdometry::SharedPtr pMsg){
                try
                {
                    fsm.odom_data.feed(pMsg, node, fsm.odom_pub_);
                }catch (const std::exception &e) {
                    RCLCPP_ERROR(node->get_logger(), 
                    "Error in odom_data callback: %s", e.what());
                }
            });
 


    auto cmd_sub =
        node->create_subscription<quadrotor_msgs::msg::PositionCommand>(
            "cmd",
            px4_qos_profile,
            [&fsm,node](const quadrotor_msgs::msg::PositionCommand::SharedPtr pMsg){
                try 
                {
                    fsm.cmd_data.feed(pMsg, node);
                }catch (const std::exception &e) {
                    RCLCPP_ERROR(node->get_logger(), 
                    "Error in cmd_data callback: %s", e.what());
                }
                
            });
 


    auto imu_sub =
        node->create_subscription<px4_msgs::msg::SensorCombined>(
            "out/sensor_combined", // 不要换成 data_raw
            px4_qos_profile,
            [&fsm,node](const px4_msgs::msg::SensorCombined::SharedPtr pMsg){
                try 
                {
                    fsm.imu_data.feed(pMsg, node);
                }catch (const std::exception &e) {
                    RCLCPP_ERROR(node->get_logger(), 
                    "Error in imu_data callback: %s", e.what());
                }
                    
            });
   


    auto cmd_sub_srv =
        node->create_subscription<px4_msgs::msg::VehicleCommandAck>(
            "out/vehicle_command_ack",
            px4_qos_profile,
            [&fsm,node](const px4_msgs::msg::VehicleCommandAck::SharedPtr pMsg){
                try 
                {
                    fsm.ack_data.feed(pMsg, node);
                }catch (const std::exception &e) {
                    RCLCPP_ERROR(node->get_logger(), 
                    "Error in cmd_sub_srv callback: %s", e.what());
                }
            });
    

    rclcpp::Subscription<px4_msgs::msg::RcChannels>::SharedPtr rc_sub;
    if (!param.takeoff_land.no_RC)
    {
        rc_sub =
            node->create_subscription<px4_msgs::msg::RcChannels>(
                "out/rc_channels",
                px4_qos_profile,
                [&fsm,node](const px4_msgs::msg::RcChannels::SharedPtr pMsg){
                fsm.rc_data.feed(pMsg, node);
            });
    }
  
    auto bat_sub =
        node->create_subscription<px4_msgs::msg::BatteryStatus>(
            "out/battery_status",
            px4_qos_profile,
            [&fsm,node](const px4_msgs::msg::BatteryStatus::SharedPtr pMsg){
                fsm.bat_data.feed(pMsg, node);
            });

    auto takeoff_land_sub =
        node->create_subscription<quadrotor_msgs::msg::TakeoffLand>(
            "takeoff_land",
            rclcpp::QoS(100),
            [&fsm,node](const quadrotor_msgs::msg::TakeoffLand::SharedPtr pMsg){
                fsm.takeoff_land_data.feed(pMsg, node);
            }
        );
    
    /* ======================= Publishers ======================= */
    fsm.offboard_control_mode_pub_ = 
        node->create_publisher<px4_msgs::msg::OffboardControlMode>(
            "in/offboard_control_mode", 10);

    fsm.ctrl_realfly_pub =
        node->create_publisher<px4_msgs::msg::TrajectorySetpoint>(
            "in/trajectory_setpoint", 10);
 
    fsm.ctrl_FCU_pub =
        node->create_publisher<px4_msgs::msg::VehicleAttitudeSetpoint>(
            "in/vehicle_attitude_setpoint", 10);

    fsm.vehicle_rates_setpoint_pub_ =
        node->create_publisher<px4_msgs::msg::VehicleRatesSetpoint>(
            "in/vehicle_rates_setpoint", 10);
    
    fsm.traj_start_trigger_pub =
        node->create_publisher<geometry_msgs::msg::PoseStamped>(
            "traj_start_trigger", 10);

    fsm.debug_pub =
        node->create_publisher<quadrotor_msgs::msg::Px4ctrlDebug>(
            "debugPx4ctrl", 10);
            
    // std::string odom_world_topic = "/drone_" + std::to_string(drone_id) + "_" + odometry_topic;

    /* ======================= Service Clients ======================= */

    fsm.vehicle_command_pub_ = 
        node->create_publisher<px4_msgs::msg::VehicleCommand>(
            "in/vehicle_command", 10);
    rclcpp::sleep_for(std::chrono::milliseconds(500));

    /* ======================= RC Waiting ======================= */

    if (param.takeoff_land.no_RC)
    {
        RCLCPP_WARN(node->get_logger(),
                    "[PX4CTRL] Remote controller disabled, be careful!");
        RCLCPP_INFO(node->get_logger(), "no_RC = %d", param.takeoff_land.no_RC);
    }
    else
    {
        RCLCPP_INFO(node->get_logger(),
                    "[PX4CTRL] Waiting for RC");
        RCLCPP_INFO(node->get_logger(), "no_RC = %d", param.takeoff_land.no_RC);
        
        while (rclcpp::ok())
        {   
        
            rclcpp::spin_some(node);
     
            if (fsm.rc_is_received(node->now()))
            {
                RCLCPP_INFO(node->get_logger(),
                            "[PX4CTRL] RC received.");
                break;
            }

            rclcpp::sleep_for(std::chrono::milliseconds(10));
 
        }
    }

    /* ======================= PX4 Connection ======================= */

    int trials = 0;
    while (rclcpp::ok() && fsm.state_data.current_state.system_id != 0)
    {
 
        rclcpp::spin_some(node);
        rclcpp::sleep_for(std::chrono::seconds(1));

        if (trials++ > 5)
        {
            RCLCPP_ERROR(node->get_logger(),
                         "Unable to connect to PX4!!!");
        }
    }

    /* ======================= Main Control Loop ======================= */

    rclcpp::Rate rate(param.ctrl_freq_max);
    
    while (rclcpp::ok())
    {
        rate.sleep();
      
        rclcpp::spin_some(node);

        fsm.process();
    }

    rclcpp::shutdown();
    return 0;
}

