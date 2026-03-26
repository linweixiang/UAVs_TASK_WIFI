#include <rclcpp/rclcpp.hpp>
#include <chrono>
#include <memory>

#include "PX4CtrlFSM.h"

// px4_ros_com 消息
#include "px4_msgs/msg/vehicle_status.hpp"
#include "px4_msgs/msg/vehicle_odometry.hpp"
#include "px4_msgs/msg/sensor_combined.hpp"
#include "px4_msgs/msg/manual_control_setpoint.hpp"
#include "px4_msgs/msg/battery_status.hpp"
#include "px4_msgs/msg/offboard_control_mode.hpp"
#include "px4_msgs/msg/vehicle_attitude_setpoint.hpp"
#include "px4_msgs/msg/vehicle_command.hpp"

using namespace std::chrono_literals;

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<rclcpp::Node>("px4ctrl");

    rclcpp::sleep_for(1s);

    /* ================= Parameter ================= */

    Parameter_t param;
    param.config_from_ros_handle(node);

    LinearControl controller(param);
    PX4CtrlFSM fsm(param, controller);

    /* ================= Subscribers ================= */

    auto status_sub =
        node->create_subscription<px4_msgs::msg::VehicleStatus>(
            "/fmu/out/vehicle_status",
            10,
            std::bind(&State_Data_t::feed,
                      &fsm.state_data,
                      std::placeholders::_1));

    auto odom_sub =
        node->create_subscription<px4_msgs::msg::VehicleOdometry>(
            "/fmu/out/vehicle_odometry",
            rclcpp::QoS(100),
            std::bind(&Odom_Data_t::feed,
                      &fsm.odom_data,
                      std::placeholders::_1));

    auto imu_sub =
        node->create_subscription<px4_msgs::msg::SensorCombined>(
            "/fmu/out/sensor_combined",
            rclcpp::QoS(100),
            std::bind(&Imu_Data_t::feed,
                      &fsm.imu_data,
                      std::placeholders::_1));

    auto rc_sub =
        node->create_subscription<px4_msgs::msg::ManualControlSetpoint>(
            "/fmu/out/manual_control_setpoint",
            10,
            std::bind(&RC_Data_t::feed,
                      &fsm.rc_data,
                      std::placeholders::_1));

    auto bat_sub =
        node->create_subscription<px4_msgs::msg::BatteryStatus>(
            "/fmu/out/battery_status",
            10,
            std::bind(&Battery_Data_t::feed,
                      &fsm.bat_data,
                      std::placeholders::_1));

    /* ================= Publishers ================= */

    // 必须持续发送
    fsm.offboard_mode_pub =
        node->create_publisher<px4_msgs::msg::OffboardControlMode>(
            "/fmu/in/offboard_control_mode", 10);

    fsm.attitude_setpoint_pub =
        node->create_publisher<px4_msgs::msg::VehicleAttitudeSetpoint>(
            "/fmu/in/vehicle_attitude_setpoint", 10);

    fsm.command_pub =
        node->create_publisher<px4_msgs::msg::VehicleCommand>(
            "/fmu/in/vehicle_command", 10);

    rclcpp::sleep_for(500ms);

    /* ================= PX4 Connection ================= */

    int trials = 0;
    while (rclcpp::ok() && !fsm.state_data.connected)
    {
        rclcpp::spin_some(node);
        rclcpp::sleep_for(1s);

        if (trials++ > 5)
        {
            RCLCPP_ERROR(node->get_logger(),
                         "Unable to connect to PX4!!!");
        }
    }

    RCLCPP_INFO(node->get_logger(), "PX4 connected.");

    /* ================= Main Control Loop ================= */

    rclcpp::Rate rate(param.ctrl_freq_max);

    while (rclcpp::ok())
    {
        rclcpp::spin_some(node);

        /* 必须持续发送 OffboardControlMode */
        px4_msgs::msg::OffboardControlMode mode_msg{};
        mode_msg.timestamp = node->now().nanoseconds() / 1000;
        mode_msg.attitude = true;
        mode_msg.body_rate = false;
        mode_msg.position = false;
        mode_msg.velocity = false;
        mode_msg.acceleration = false;

        fsm.offboard_mode_pub->publish(mode_msg);

        fsm.process();

        rate.sleep();
    }

    rclcpp::shutdown();
    return 0;
}