#include "PX4CtrlFSM.h"
#include <uav_utils/converters.h>

using namespace std;
using namespace uav_utils;

PX4CtrlFSM::PX4CtrlFSM(Parameter_t &param_, LinearControl &controller_, rclcpp::Node::SharedPtr node)
    : param(param_), controller(controller_), node_(node)
{
    state = MANUAL_CTRL;
    hover_pose.setZero();

}

void PX4CtrlFSM::process()
{
    rclcpp::Time now_time = node_->now();
    Controller_Output_t u;
    controller_Realfly_t u_realfly;
    Desired_State_t des(odom_data);
    bool rotor_low_speed_during_land = false;

    // STEP1: state machine runs
    switch (state)
    {              
    case MANUAL_CTRL:
    {   
        if (rc_data.enter_hover_mode) // Try to jump to AUTO_HOVER
        {
            if (!odom_is_received(now_time))
            {
                RCLCPP_ERROR(node_->get_logger(), "[px4ctrl] Reject AUTO_HOVER(L2). No odom!");
                break;
            }
            if (cmd_is_received(now_time))
            {
                RCLCPP_ERROR(node_->get_logger(), "[px4ctrl] Reject AUTO_HOVER(L2). You are sending commands before toggling into AUTO_HOVER, which is not allowed. Stop sending commands now!");
                break;
            }
            if (odom_data.v.norm() > 3.0)
            {
                RCLCPP_ERROR(node_->get_logger(), "[px4ctrl] Reject AUTO_HOVER(L2). Odom_Vel=%fm/s, which seems that the locolization module goes wrong!", odom_data.v.norm());
                break;
            }

            state = AUTO_HOVER;
            controller.resetThrustMapping();
            set_hov_with_odom();
            // toggle_offboard_mode(true);
            takeoff_land.toggle_takeoff_land_time = now_time;

            RCLCPP_INFO(node_->get_logger(), "\033[32m[px4ctrl] MANUAL_CTRL(L1) --> AUTO_HOVER(L2)\033[32m");
        }
        else if (param.takeoff_land.enable && takeoff_land_data.triggered && takeoff_land_data.takeoff_land_cmd == quadrotor_msgs::msg::TakeoffLand::TAKEOFF)// Try to jump to AUTO_TAKEOFF 
        // else if (param.takeoff_land.enable && 
        //     state_data.current_state.nav_state == px4_msgs::msg::VehicleStatus::NAVIGATION_STATE_OFFBOARD)//
        {
            if (!odom_is_received(now_time))
            {
                RCLCPP_ERROR(node_->get_logger(), "[px4ctrl] Reject AUTO_TAKEOFF. No odom!");
                break;
            }
            if (cmd_is_received(now_time))
            {
                RCLCPP_ERROR(node_->get_logger(), "[px4ctrl] Reject AUTO_TAKEOFF. You are sending commands before toggling into AUTO_TAKEOFF, which is not allowed. Stop sending commands now!");
                break;
            }
            if (odom_data.v.norm() > 0.1)
            {
                RCLCPP_ERROR(node_->get_logger(), "[px4ctrl] Reject AUTO_TAKEOFF. Odom_Vel=%fm/s, non-static takeoff is not allowed!", odom_data.v.norm());
                break;
            }
            if (!get_landed())
            {
                RCLCPP_ERROR(node_->get_logger(), "[px4ctrl] Reject AUTO_TAKEOFF. land detector says that the drone is not landed now!");
                break;
            }
            if (rc_is_received(now_time)) // Check this only if RC is connected.
            {
                if (!rc_data.is_hover_mode || !rc_data.is_command_mode || !rc_data.check_centered())
                {
                    RCLCPP_ERROR(node_->get_logger(), "[px4ctrl] Reject AUTO_TAKEOFF. If you have your RC connected, keep its switches at \"auto hover\" and \"command control\" states, and all sticks at the center, then takeoff again.");
                    while (rclcpp::ok())
                    {
                        std::this_thread::sleep_for(std::chrono::milliseconds(10));
                        rclcpp::spin_some(node_);
                        if (rc_data.is_hover_mode && rc_data.is_command_mode && rc_data.check_centered())
                        {
                            RCLCPP_INFO(node_->get_logger(), "\033[32m[px4ctrl] OK, you can takeoff again.\033[32m");
                            break;
                        }
                    }
                    break;
                }
            }

            state = AUTO_TAKEOFF;
            controller.resetThrustMapping();
            set_start_pose_for_takeoff_land(odom_data);
            toggle_offboard_mode(true);                           // toggle on offboard before arm
            // for (int i = 0; i < 10 && rclcpp::ok(); ++i) // wait for 0.1 seconds to allow mode change by FMU
            // {
            //     std::this_thread::sleep_for(std::chrono::milliseconds(10));
            //     rclcpp::spin_some(node_);
            // }
            // if (param.takeoff_land.enable_auto_arm)
            // {
            //     toggle_arm_disarm(true);
            // }
            takeoff_land.toggle_takeoff_land_time = now_time;

            RCLCPP_INFO(node_->get_logger(), "\033[32m[px4ctrl] MANUAL_CTRL(L1) --> AUTO_TAKEOFF\033[32m");
        }

        if (rc_data.toggle_reboot) // Try to reboot. EKF2 based PX4 FCU requires reboot when its state estimator goes wrong.
        {
            if (state_data.current_state.arming_state == px4_msgs::msg::VehicleStatus::ARMING_STATE_ARMED)
            {
                RCLCPP_ERROR(node_->get_logger(), "[px4ctrl] Reject reboot! Disarm the drone first!");
                break;
            }
            reboot_FCU();
        }

        break;
    }

    case AUTO_HOVER:
    {
        // if (!ever_hover)
        // {
        //     hover_time = now_time;
        //     ever_hover = true;
        // }
        // else
        // {
        //     if((hover_time - now_time)>10){
        //         takeoff_land_data.takeoff_land_cmd = 2;
        //         takeoff_land_data.triggered = true;
        //     }   
        // }

        if (!rc_data.is_hover_mode || !odom_is_received(now_time))
        {
            state = MANUAL_CTRL;
            toggle_offboard_mode(false);

            RCLCPP_WARN(node_->get_logger(), "[px4ctrl] AUTO_HOVER(L2) --> MANUAL_CTRL(L1)");
        }
        else if (rc_data.is_command_mode && cmd_is_received(now_time))
        {
            if (state_data.current_state.nav_state == px4_msgs::msg::VehicleStatus::NAVIGATION_STATE_OFFBOARD)// 
            {
                state = CMD_CTRL;
                des = get_cmd_des();
                RCLCPP_INFO(node_->get_logger(), "\033[32m[px4ctrl] AUTO_HOVER(L2) --> CMD_CTRL(L3)\033[32m");
            }
        }
        else if (takeoff_land_data.triggered && takeoff_land_data.takeoff_land_cmd == quadrotor_msgs::msg::TakeoffLand::LAND)
        {

            state = AUTO_LAND;
            set_start_pose_for_takeoff_land(odom_data);

            RCLCPP_INFO(node_->get_logger(), "\033[32m[px4ctrl] AUTO_HOVER(L2) --> AUTO_LAND\033[32m");
        }
        else
        {
            set_hov_with_rc();
            des = get_hover_des();
            if ((rc_data.enter_command_mode) ||
                (takeoff_land.delay_trigger.first && now_time > takeoff_land.delay_trigger.second))
            {
                takeoff_land.delay_trigger.first = false;
                publish_trigger(odom_data.msg);
                RCLCPP_INFO(node_->get_logger(), "\033[32m[px4ctrl] TRIGGER sent, allow user command.\033[32m");
            }
        }

        break;
    }

    case CMD_CTRL:
    {
        if (!rc_data.is_hover_mode || !odom_is_received(now_time))
        {
            state = MANUAL_CTRL;
            toggle_offboard_mode(false);

            RCLCPP_WARN(node_->get_logger(), "[px4ctrl] From CMD_CTRL(L3) to MANUAL_CTRL(L1)!");
        }
        else if (!rc_data.is_command_mode || !cmd_is_received(now_time))
        {
            state = AUTO_HOVER;
            set_hov_with_odom();
            des = get_hover_des();
            RCLCPP_INFO(node_->get_logger(), "[px4ctrl] From CMD_CTRL(L3) to AUTO_HOVER(L2)!");
        }
        else
        {
            des = get_cmd_des();
        }

        if (takeoff_land_data.triggered && takeoff_land_data.takeoff_land_cmd == quadrotor_msgs::msg::TakeoffLand::LAND)
        {
            RCLCPP_ERROR(node_->get_logger(), "[px4ctrl] Reject AUTO_LAND, which must be triggered in AUTO_HOVER. \
                    Stop sending control commands for longer than %fs to let px4ctrl return to AUTO_HOVER first.",
                         param.msg_timeout.cmd);
        }

        break;
    }

    case AUTO_TAKEOFF:
    {   
        double dt = (now_time - takeoff_land.toggle_takeoff_land_time).seconds();

    
        if (dt < 0.5) 
        {
            des.p = takeoff_land.start_pose.head<3>();
            des.v = Eigen::Vector3d::Zero();
            des.a = Eigen::Vector3d::Zero();
            des.yaw = takeoff_land.start_pose(3);
            des.yaw_rate = 0.0;
        }
    
        else if (state_data.current_state.nav_state != px4_msgs::msg::VehicleStatus::NAVIGATION_STATE_OFFBOARD)
        {
            static double last_req_time = 0;
      
            if (now_time.seconds() - last_req_time > 0.2) {
                toggle_offboard_mode(true);
                last_req_time = now_time.seconds();
            }
       
            des.p = takeoff_land.start_pose.head<3>();
            des.v = Eigen::Vector3d::Zero();
            des.a = Eigen::Vector3d::Zero();
            des.yaw = takeoff_land.start_pose(3);
            des.yaw_rate = 0.0;
        }
 
        else if (param.takeoff_land.enable_auto_arm && state_data.current_state.arming_state != px4_msgs::msg::VehicleStatus::ARMING_STATE_ARMED)
        {
            static double last_req_time = 0;
            if (now_time.seconds() - last_req_time > 0.2) {
                toggle_arm_disarm(true);
                last_req_time = now_time.seconds();
            }
            des.p = takeoff_land.start_pose.head<3>();
            des.v = Eigen::Vector3d::Zero();
            des.a = Eigen::Vector3d::Zero();
            des.yaw = takeoff_land.start_pose(3);
            des.yaw_rate = 0.0;
 
            takeoff_land.toggle_takeoff_land_time = now_time - rclcpp::Duration::from_seconds(0.5); 
        }
 
        else if (dt < 0.5 + AutoTakeoffLand_t::MOTORS_SPEEDUP_TIME) 
        {
            des = get_rotor_speed_up_des(now_time - rclcpp::Duration::from_seconds(0.5));
        }
      
        else if (odom_data.p(2) >= (takeoff_land.start_pose(2) + param.takeoff_land.height)) 
        {
            state = AUTO_HOVER;
            set_hov_with_odom();
            RCLCPP_INFO(node_->get_logger(), "\033[32m[px4ctrl] AUTO_TAKEOFF --> AUTO_HOVER(L2)\033[32m");

            takeoff_land.delay_trigger.first = true;
            takeoff_land.delay_trigger.second = now_time + rclcpp::Duration::from_seconds(AutoTakeoffLand_t::DELAY_TRIGGER_TIME);
        }
     
        else
        {
            des = get_takeoff_land_des(param.takeoff_land.speed); 
        }

        break;
    }
    case AUTO_LAND:
    {
        if (!rc_data.is_hover_mode || !odom_is_received(now_time))
        {
            state = MANUAL_CTRL;
            toggle_offboard_mode(false);

            RCLCPP_WARN(node_->get_logger(), "[px4ctrl] From AUTO_LAND to MANUAL_CTRL(L1)!");
        }
        else if (!rc_data.is_command_mode)
        {
            state = AUTO_HOVER;
            set_hov_with_odom();
            des = get_hover_des();
            RCLCPP_INFO(node_->get_logger(), "[px4ctrl] From AUTO_LAND to AUTO_HOVER(L2)!");
        }
        else if (!get_landed())
        {
            des = get_takeoff_land_des(param.takeoff_land.speed);
        }
        else
        {
            rotor_low_speed_during_land = true;

            static bool print_once_flag = true;
            if (print_once_flag)
            {
                RCLCPP_INFO(node_->get_logger(), "\033[32m[px4ctrl] Wait for abount 10s to let the drone arm.\033[32m");
                print_once_flag = false;
            }

            if (extended_state_data.current_extended_state.landed) //  
            {
                static double last_trial_time = 0; // Avoid too frequent calls
                if (now_time.seconds() - last_trial_time > 1.0)
                {
                    if (toggle_arm_disarm(false)) // disarm
                    {
                        print_once_flag = true;
                        state = MANUAL_CTRL;
                        toggle_offboard_mode(false); // toggle off offboard after disarm
                        RCLCPP_INFO(node_->get_logger(), "\033[32m[px4ctrl] AUTO_LAND --> MANUAL_CTRL(L1)\033[32m");
                    }

                    last_trial_time = now_time.seconds();
                }
            }
        }

        break;
    }

    default:
        break;
    }

    // STEP2: estimate thrust model
    if (state == AUTO_HOVER || state == CMD_CTRL)
    {
        controller.estimateThrustModel(imu_data.a, param);
    }

    // STEP3: solve and update new control commands
    if (rotor_low_speed_during_land) // used at the start of auto takeoff
    {
        motors_idling(imu_data, u);
    }
    else
    {
        if(param.use_speed_ctrl || param.use_position_ctrl)
        {
            debug_msg = controller.calculateControl_realfly(des, odom_data, imu_data, u_realfly);
            debug_msg.header.stamp = now_time;
            debug_pub->publish(debug_msg);
        }else{
            debug_msg = controller.calculateControl(des, odom_data, imu_data, u);
            debug_msg.header.stamp = now_time;
            debug_pub->publish(debug_msg);
        }

    }

    // STEP4: publish control commands to mavros
    if (!param.use_speed_ctrl && !param.use_position_ctrl){
        if (param.use_bodyrate_ctrl)
        {
            publish_bodyrate_ctrl(u, now_time);
        }
        else
        {
            publish_attitude_ctrl(u, now_time);
            
        }
    }


    if (param.use_speed_ctrl && !param.use_position_ctrl)
    {
        publish_speed_ctrl(u_realfly, now_time);
        
    }
    else if (!param.use_speed_ctrl && param.use_position_ctrl)
    {
        publish_position_ctrl(u_realfly, now_time);
    }
    else if (param.use_speed_ctrl && param.use_position_ctrl)
    {
        RCLCPP_INFO(node_->get_logger(), "error_true_fly_setting");
    }
    
    // STEP5: Detect if the drone has landed
    land_detector(state, des, odom_data);

    // STEP6: Clear flags beyound their lifetime
    rc_data.enter_hover_mode = false;
    rc_data.enter_command_mode = false;
    rc_data.toggle_reboot = false;
    takeoff_land_data.triggered = false;  
}

void PX4CtrlFSM::motors_idling(const Imu_Data_t &imu, Controller_Output_t &u)
{
    u.q = imu.q;
    u.bodyrates = Eigen::Vector3d::Zero();
    u.thrust = 0.04;
}

void PX4CtrlFSM::land_detector(const State_t state, const Desired_State_t &des, const Odom_Data_t &odom)
{
    static State_t last_state = State_t::MANUAL_CTRL;
    if (last_state == State_t::MANUAL_CTRL && (state == State_t::AUTO_HOVER || state == State_t::AUTO_TAKEOFF))
    {
        takeoff_land.landed = false; // Always holds
    }
    last_state = state;

    if (state == State_t::MANUAL_CTRL && state_data.current_state.arming_state != px4_msgs::msg::VehicleStatus::ARMING_STATE_ARMED)
    {
        takeoff_land.landed = true;
        return; // No need of other decisions
    }

    // land_detector parameters
    constexpr double POSITION_DEVIATION_C = -0.5; // Constraint 1: target position below real position for POSITION_DEVIATION_C meters.
    constexpr double VELOCITY_THR_C = 0.1;        // Constraint 2: velocity below VELOCITY_MIN_C m/s.
    constexpr double TIME_KEEP_C = 3.0;           // Constraint 3: Time(s) the Constraint 1&2 need to keep.

    static rclcpp::Time time_C12_reached;
    static bool is_last_C12_satisfy;
    if (takeoff_land.landed)
    {
        time_C12_reached = node_->now();
        is_last_C12_satisfy = false;
    }
    else
    {
        bool C12_satisfy = (des.p(2) - odom.p(2)) < POSITION_DEVIATION_C && odom.v.norm() < VELOCITY_THR_C;
        if (C12_satisfy && !is_last_C12_satisfy)
        {
            time_C12_reached = node_->get_clock()->now();
        }
        else if (C12_satisfy && is_last_C12_satisfy)
        {
            if ((node_->get_clock()->now() - time_C12_reached).seconds() > TIME_KEEP_C) //Constraint 3 reached
            {
                takeoff_land.landed = true;
            }
        }

        is_last_C12_satisfy = C12_satisfy;
    }
}

Desired_State_t PX4CtrlFSM::get_hover_des()
{
    Desired_State_t des;
    des.p = hover_pose.head<3>();
    des.v = Eigen::Vector3d::Zero();
    des.a = Eigen::Vector3d::Zero();
    des.j = Eigen::Vector3d::Zero();
    des.yaw = hover_pose(3);
    des.yaw_rate = 0.0;

    return des;
}

Desired_State_t PX4CtrlFSM::get_cmd_des()
{
    Desired_State_t des;
    des.p = cmd_data.p;
    des.v = cmd_data.v;
    des.a = cmd_data.a;
    des.j = cmd_data.j;
    des.yaw = cmd_data.yaw;
    des.yaw_rate = cmd_data.yaw_rate;
    return des;
}

Desired_State_t PX4CtrlFSM::get_rotor_speed_up_des(const rclcpp::Time now)
{
    double delta_t = (now - takeoff_land.toggle_takeoff_land_time).seconds();
    double des_a_z = exp((delta_t - AutoTakeoffLand_t::MOTORS_SPEEDUP_TIME) * 6.0) * 7.0 - 7.0; // Parameters 6.0 and 7.0 are just heuristic values which result in a saticfactory curve.
    if (des_a_z > 0.1)
    {
        RCLCPP_ERROR(node_->get_logger(), "des_a_z > 0.1!, des_a_z=%f", des_a_z);
        des_a_z = 0.0;
    }

    Desired_State_t des;
    des.p = takeoff_land.start_pose.head<3>();
    std::cout << "des_start" << des.p.x() << " " <<  des.p.y()  << "  " << des.p.z() << std::endl;
    des.v = Eigen::Vector3d::Zero();
    des.a = Eigen::Vector3d(0, 0, des_a_z);
    des.j = Eigen::Vector3d::Zero();
    des.yaw = takeoff_land.start_pose(3);
    des.yaw_rate = 0.0;

    return des;
}

Desired_State_t PX4CtrlFSM::get_takeoff_land_des(const double speed)
{
    rclcpp::Time now = node_->now();
    double delta_t = (now - takeoff_land.toggle_takeoff_land_time).seconds() - (speed > 0 ? AutoTakeoffLand_t::MOTORS_SPEEDUP_TIME : 0); // speed > 0 means takeoff

    Desired_State_t des;
    des.p = takeoff_land.start_pose.head<3>() + Eigen::Vector3d(0, 0, speed * delta_t);
    des.v = Eigen::Vector3d(0, 0, speed);
    des.a = Eigen::Vector3d::Zero();
    des.j = Eigen::Vector3d::Zero();
    des.yaw = takeoff_land.start_pose(3);
    des.yaw_rate = 0.0;
    return des;
}

void PX4CtrlFSM::set_hov_with_odom()
{
    hover_pose.head<3>() = odom_data.p;
    hover_pose(3) = get_yaw_from_quaternion(odom_data.q);

    last_set_hover_pose_time = node_->now();
}

void PX4CtrlFSM::set_hov_with_rc()
{
    rclcpp::Time now = node_->now();
    double delta_t = (now - last_set_hover_pose_time).seconds();
    last_set_hover_pose_time = now;

    hover_pose(0) += rc_data.ch[1] * param.max_manual_vel * delta_t * (param.rc_reverse.pitch ? 1 : -1);
    hover_pose(1) += rc_data.ch[0] * param.max_manual_vel * delta_t * (param.rc_reverse.roll ? 1 : -1);
    hover_pose(2) += rc_data.ch[2] * param.max_manual_vel * delta_t * (param.rc_reverse.throttle ? 1 : -1);
    hover_pose(3) += rc_data.ch[3] * param.max_manual_vel * delta_t * (param.rc_reverse.yaw ? 1 : -1);

    if (hover_pose(2) < -0.3)
        hover_pose(2) = -0.3;
}

void PX4CtrlFSM::set_start_pose_for_takeoff_land(const Odom_Data_t &odom)
{
    takeoff_land.start_pose.head<3>() = odom_data.p;
    takeoff_land.start_pose(3) = get_yaw_from_quaternion(odom_data.q);

    takeoff_land.toggle_takeoff_land_time = node_->now();
}

bool PX4CtrlFSM::rc_is_received(const rclcpp::Time &now_time)
{   
 
    // return (now_time - rc_data.rcv_stamp).seconds() < param.msg_timeout.rc;
    auto now_ns = now_time.nanoseconds();
    auto rcv_ns = rc_data.rcv_stamp.nanoseconds();
    return (now_ns - rcv_ns) / 1e9 < param.msg_timeout.rc;
}

bool PX4CtrlFSM::cmd_is_received(const rclcpp::Time &now_time)
{
    auto now_ns = now_time.nanoseconds();
    auto rcv_ns = cmd_data.rcv_stamp.nanoseconds();
    
    return (now_ns - rcv_ns) / 1e9 < param.msg_timeout.cmd;
    // return (now_time - cmd_data.rcv_stamp).seconds() < param.msg_timeout.cmd;
}

bool PX4CtrlFSM::odom_is_received(const rclcpp::Time &now_time)
{
    auto now_ns = now_time.nanoseconds();
    auto rcv_ns = odom_data.rcv_stamp.nanoseconds();
    return (now_ns - rcv_ns) / 1e9 < param.msg_timeout.odom;
    // return (now_time - odom_data.rcv_stamp).seconds() < param.msg_timeout.odom;
}

bool PX4CtrlFSM::imu_is_received(const rclcpp::Time &now_time)
{

    // return (now_time - imu_data.rcv_stamp).seconds() < param.msg_timeout.imu;
    auto now_ns = now_time.nanoseconds();
    auto rcv_ns = imu_data.rcv_stamp.nanoseconds();
    return (now_ns - rcv_ns) / 1e9 < param.msg_timeout.imu;
}

bool PX4CtrlFSM::bat_is_received(const rclcpp::Time &now_time)
{
    // return (now_time - bat_data.rcv_stamp).seconds() < param.msg_timeout.bat;
    auto now_ns = now_time.nanoseconds();
    auto bat_ns = bat_data.rcv_stamp.nanoseconds();
    return (now_ns - bat_ns) / 1e9 < param.msg_timeout.bat;
}

bool PX4CtrlFSM::recv_new_odom()
{
    if (odom_data.recv_new_msg)
    {
        odom_data.recv_new_msg = false;
        return true;
    }

    return false;
}

 
void PX4CtrlFSM::publish_bodyrate_ctrl(const Controller_Output_t &u, const rclcpp::Time &stamp)
{
    px4_msgs::msg::VehicleRatesSetpoint msg;
    msg.timestamp = stamp.nanoseconds() / 1000; 
    // this->get_clock()->now().nanoseconds() / 1000;
    px4_msgs::msg::OffboardControlMode offboard_msg{};
    offboard_msg.timestamp = msg.timestamp;
    offboard_msg.position = false;
    offboard_msg.velocity = false;
    offboard_msg.acceleration = false;
    offboard_msg.attitude = false;
    offboard_msg.body_rate = true;

    offboard_control_mode_pub_->publish(offboard_msg);

    msg.roll  = u.bodyrates.x();
    msg.pitch = u.bodyrates.y();
    msg.yaw   = u.bodyrates.z();

    msg.thrust_body[0] = 0.0;
    msg.thrust_body[1] = 0.0;
    msg.thrust_body[2] = -u.thrust;

    vehicle_rates_setpoint_pub_->publish(msg); //nostart
}


void PX4CtrlFSM::publish_attitude_ctrl( const Controller_Output_t &u, const rclcpp::Time &stamp) //stamp sure
{
    px4_msgs::msg::VehicleAttitudeSetpoint msg;
    msg.timestamp = stamp.nanoseconds() / 1000;
    px4_msgs::msg::OffboardControlMode offboard_msg{};
    offboard_msg.timestamp = msg.timestamp;
    offboard_msg.position = false;
    offboard_msg.velocity = false;
    offboard_msg.acceleration = false;
    offboard_msg.attitude = true;
    offboard_msg.body_rate = false;
    offboard_control_mode_pub_->publish(offboard_msg);
    
    Eigen::Quaterniond u_out;
    u_out = uav_utils::ned_to_enu_q(u.q);
    msg.q_d[0] = u_out.w();
    msg.q_d[1] = u_out.x();
    msg.q_d[2] = u_out.y();
    msg.q_d[3] = u_out.z();

    msg.thrust_body[0] = 0.0;
    msg.thrust_body[1] = 0.0;
    msg.thrust_body[2] = -u.thrust;

    ctrl_FCU_pub->publish(msg);
    
}

void PX4CtrlFSM::publish_position_ctrl( const controller_Realfly_t &u, const rclcpp::Time &stamp) //stamp sure
{
    px4_msgs::msg::TrajectorySetpoint msg;

    msg.timestamp = stamp.nanoseconds() / 1000;
    
    px4_msgs::msg::OffboardControlMode offboard_msg{};
    offboard_msg.timestamp = msg.timestamp;
    offboard_msg.position = true;
    offboard_msg.velocity = false;
    offboard_msg.acceleration = false;
    offboard_msg.attitude = false;
    offboard_msg.body_rate = false;

    offboard_control_mode_pub_->publish(offboard_msg);
        // node_->get_clock()->now().nanoseconds() / 1000;
    Eigen::Vector3d p;
    p = uav_utils::ned_to_enu(u.p);
    msg.position[0] = p.x();
    msg.position[1] = p.y();
    msg.position[2] = p.z();

    // Eigen::Vector3d v;
    // v = uav_utils::ned_to_enu(u.v);
    // msg.velocity[0] = v.x();
    // msg.velocity[1] = v.y();
    // msg.velocity[2] = v.z();
    msg.velocity[0] = NAN;
    msg.velocity[1] = NAN;
    msg.velocity[2] = NAN;
    // Eigen::Vector3d a;
    // a = uav_utils::ned_to_enu(u.a);
    // msg.acceleration[0] = a.x();
    // msg.acceleration[1] = a.y();
    // msg.acceleration[2] = a.z();
    // msg.yaw = -u.q;

    ctrl_realfly_pub->publish(msg);
}
void PX4CtrlFSM::publish_speed_ctrl( const controller_Realfly_t &u, const rclcpp::Time &stamp) //stamp sure
{
    px4_msgs::msg::TrajectorySetpoint msg;

    msg.timestamp = stamp.nanoseconds() / 1000;
    
    px4_msgs::msg::OffboardControlMode offboard_msg{};
    offboard_msg.timestamp = msg.timestamp;
    offboard_msg.position = false;
    offboard_msg.velocity = true;
    offboard_msg.acceleration = false;
    offboard_msg.attitude = false;
    offboard_msg.body_rate = false;

    offboard_control_mode_pub_->publish(offboard_msg);
        // node_->get_clock()->now().nanoseconds() / 1000;
    Eigen::Vector3d p;
    p = uav_utils::ned_to_enu(u.p);
    msg.position[0] = p.x();
    msg.position[1] = p.y();
    msg.position[2] = p.z();

    Eigen::Vector3d v;
    v = uav_utils::ned_to_enu(u.v);
    msg.velocity[0] = v.x();
    msg.velocity[1] = v.y();
    msg.velocity[2] = v.z();

    Eigen::Vector3d a;
    a = uav_utils::ned_to_enu(u.a);
    msg.acceleration[0] = a.x();
    msg.acceleration[1] = a.y();
    msg.acceleration[2] = a.z();
    msg.yaw = -u.q;

    ctrl_realfly_pub->publish(msg);
}

void PX4CtrlFSM::publish_vehicle_command(uint16_t command, float param1, float param2)
{
    px4_msgs::msg::VehicleCommand msg;
 
    msg.timestamp = node_->now().nanoseconds() / 1000;
    msg.param1 = param1;
    msg.param2 = param2;

    msg.command = command;

    msg.target_system = 2;
    msg.target_component = 1;

    msg.source_system = 1;
    msg.source_component = 1;

    msg.from_external = true;

    vehicle_command_pub_->publish(msg);

}


void PX4CtrlFSM::publish_trigger(const px4_msgs::msg::VehicleOdometry &odom_msg) //to egoplanner
{
    geometry_msgs::msg::PoseStamped msg;
    msg.header.frame_id = "world";
 
    msg.pose.position.x = odom_msg.position[0];
    msg.pose.position.y = odom_msg.position[1];
    msg.pose.position.z = odom_msg.position[2];

    msg.pose.orientation.x = odom_msg.q[0];
    msg.pose.orientation.y = odom_msg.q[1];
    msg.pose.orientation.z = odom_msg.q[2];
    msg.pose.orientation.w = odom_msg.q[3];

    traj_start_trigger_pub->publish(msg);
} 

bool PX4CtrlFSM::wait_mode_ack()
{
    // rclcpp::Time start = node_->now();
    // while ((node_->now()-start).seconds() < 0.5)
    // {
    //     rclcpp::spin_some(node_->get_node_base_interface());

    //     if(ack_data.last_mode_ack == 0)
    //         {return true;}

    //     if(ack_data.last_mode_ack > 0)
    //         {return false;}
    //     // if (ack_data.last_mode_ack != -1)
    //     // {
    //     //     if (ack_data.last_mode_ack == 0)
    //     //     {
    //     //         RCLCPP_INFO(node_->get_logger(), "Command accepted by PX4");
    //     //         return true;
    //     //     }
    //     //     else
    //     //     {
    //     //         RCLCPP_ERROR(node_->get_logger(), "Command rejected by PX4, result=%d", 
    //     //                     ack_data.last_mode_ack);
    //     //         return false;
    //     //     }
    //     // }

    // }
    // return false;
    return true;
}

bool PX4CtrlFSM::toggle_offboard_mode(bool on_off)
{
    px4_msgs::msg::VehicleCommand cmd{};

    cmd.timestamp = node_->now().nanoseconds() / 1000;

    cmd.command = px4_msgs::msg::VehicleCommand::VEHICLE_CMD_DO_SET_MODE;

    if (on_off)
    {
        state_data.state_before_offboard = state_data.current_state;
        if (state_data.state_before_offboard.nav_state == px4_msgs::msg::VehicleStatus::NAVIGATION_STATE_OFFBOARD) // Not allowedcurrent_state.arming_state != px4_msgs::msg::VehicleStatus::ARMING_STATE_ARMED
            state_data.state_before_offboard.nav_state = px4_msgs::msg::VehicleStatus::NAVIGATION_STATE_MANUAL;

        // offb_set_mode->custom_mode = "OFFBOARD";
        publish_vehicle_command(
            px4_msgs::msg::VehicleCommand::VEHICLE_CMD_DO_SET_MODE,
            1.0f,
            6.0f
        );
        // if (!wait_mode_ack())
        // {
        //     RCLCPP_ERROR(node_->get_logger(),"ENTER OFFBOARD rejected by PX4");
        //     return false ;
            
        // }
        RCLCPP_INFO(node_->get_logger(),"Enter OFFBOARD");
        // cmd.param1 = 1;  // base mode
        // cmd.param2 = 6;  // PX4_CUSTOM_MAIN_MODE_OFFBOARD
        // cmd.param3 = 0;
    }
    else
    {
        uint8_t restore_mode = state_data.state_before_offboard.nav_state;
        uint8_t px4_mode = 3;
        if (restore_mode == px4_msgs::msg::VehicleStatus::NAVIGATION_STATE_MANUAL)
            px4_mode = 1;

        if (restore_mode == px4_msgs::msg::VehicleStatus::NAVIGATION_STATE_POSCTL)
            px4_mode = 3;
        
        publish_vehicle_command(
            px4_msgs::msg::VehicleCommand::VEHICLE_CMD_DO_SET_MODE,
            1.0f,
            px4_mode
        );
        // if (!wait_mode_ack())
        // {
        //     RCLCPP_ERROR(node_->get_logger(),"ENTER OFFBOARD rejected by PX4");
        //     return false ;
            
        // }
 
    }


    return true;
}
 
bool PX4CtrlFSM::toggle_arm_disarm(bool arm)
{
    // ack_data.last_mode_ack = -1; 
    publish_vehicle_command(
        px4_msgs::msg::VehicleCommand::VEHICLE_CMD_COMPONENT_ARM_DISARM,
        arm ? 1.0f : 0.0f,
        0.0f
    );

    // if (!wait_mode_ack())
    // {
    //     if (arm)
    //         RCLCPP_ERROR(node_->get_logger(), "ARM rejected by PX4!");
    //     else
    //         RCLCPP_ERROR(node_->get_logger(), "DISARM rejected by PX4!");

    //     return false;
    // }

    return true;
}


void PX4CtrlFSM::reboot_FCU()  //远程重启飞控，但是可以不管
{
    publish_vehicle_command(
        px4_msgs::msg::VehicleCommand::VEHICLE_CMD_PREFLIGHT_REBOOT_SHUTDOWN,
        1.0f,
        0.0f);
    RCLCPP_INFO(node_->get_logger(), "Reboot FCU");
     
}