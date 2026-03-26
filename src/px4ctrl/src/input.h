#ifndef __INPUT_H
#define __INPUT_H

#include <rclcpp/rclcpp.hpp>
#include <Eigen/Dense>
#include <px4_msgs/msg/vehicle_odometry.hpp>
#include <px4_msgs/msg/vehicle_status.hpp>
#include <px4_msgs/msg/sensor_combined.hpp>
#include <px4_msgs/msg/vehicle_land_detected.hpp>
#include <px4_msgs/msg/battery_status.hpp>
#include <px4_msgs/msg/rc_channels.hpp>
#include <px4_msgs/msg/vehicle_attitude.hpp>
#include <px4_msgs/msg/vehicle_command_ack.hpp>
#include <nav_msgs/msg/odometry.hpp>
// #include <sensor_msgs/msg/imu.hpp>
#include <quadrotor_msgs/msg/position_command.hpp>
#include <quadrotor_msgs/msg/takeoff_land.hpp>
#include "geometry_msgs/msg/pose_stamped.hpp"
// #include <mavros_msgs/msg/rc_in.hpp>
// #include <mavros_msgs/msg/state.hpp>
// #include <mavros_msgs/msg/extended_state.hpp>
// #include <sensor_msgs/msg/battery_state.hpp>
#include <uav_utils/utils.h>
#include "PX4CtrlParam.h"

using std::placeholders::_1;

class RC_Data_t
{
public:
  double mode;
  double gear;
  double reboot_cmd;

  double last_mode;
  double last_gear;
  double last_reboot_cmd;

  bool have_init_last_mode{false};
  bool have_init_last_gear{false};
  bool have_init_last_reboot_cmd{false};

  double ch[4];

  px4_msgs::msg::RcChannels msg;
  rclcpp::Time rcv_stamp;


  bool is_command_mode;
  bool enter_command_mode;
  bool is_hover_mode;
  bool enter_hover_mode;
  bool toggle_reboot;

  static constexpr double GEAR_SHIFT_VALUE = 0.75;
  static constexpr double API_MODE_THRESHOLD_VALUE = 0.75;
  static constexpr double REBOOT_THRESHOLD_VALUE = 0.5;
  static constexpr double DEAD_ZONE = 0.25;

  RC_Data_t();
  void check_validity();
  bool check_centered();
  void feed(const std::shared_ptr<const px4_msgs::msg::RcChannels> pMsg, rclcpp::Node::SharedPtr node);
  bool is_received(const rclcpp::Time &now_time);
};

class Odom_Data_t
{
public:

  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Eigen::Vector3d p;
  Eigen::Vector3d v;
  Eigen::Quaterniond q;
  Eigen::Vector3d w;

  px4_msgs::msg::VehicleOdometry msg;
 
  rclcpp::Time rcv_stamp;
  bool recv_new_msg;
  
  Odom_Data_t();
  void feed(const std::shared_ptr<const px4_msgs::msg::VehicleOdometry> pMsg, rclcpp::Node::SharedPtr node,rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_);
 
};
 
class Imu_Data_t
{
public:
  Eigen::Quaterniond q;
  Eigen::Vector3d w;
  Eigen::Vector3d a;

  px4_msgs::msg::SensorCombined msg;
  px4_msgs::msg::VehicleAttitude att_msg;
  rclcpp::Time rcv_stamp;
  rclcpp::Time att_rcv_stamp;
  Imu_Data_t();

  void feed(const std::shared_ptr<const px4_msgs::msg::SensorCombined> pMsg, rclcpp::Node::SharedPtr node);
  void feed_att(const std::shared_ptr<const px4_msgs::msg::VehicleAttitude> pMsg, rclcpp::Node::SharedPtr node);
};

class State_Data_t
{
public:

  px4_msgs::msg::VehicleStatus current_state;
  px4_msgs::msg::VehicleStatus state_before_offboard;

  State_Data_t();
  void feed(const std::shared_ptr<const px4_msgs::msg::VehicleStatus>  pMsg, rclcpp::Node::SharedPtr node);
};
 
class ExtendedState_Data_t
{
public:
  px4_msgs::msg::VehicleLandDetected current_extended_state;

  ExtendedState_Data_t();
  void feed(const std::shared_ptr<const px4_msgs::msg::VehicleLandDetected> pMsg, rclcpp::Node::SharedPtr node);
};

class Command_Data_t
{
public:
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  Eigen::Vector3d p;
  Eigen::Vector3d v;
  Eigen::Vector3d a;
  Eigen::Vector3d j;
  double yaw;
  double yaw_rate;

  quadrotor_msgs::msg::PositionCommand msg;
  rclcpp::Time rcv_stamp;

  Command_Data_t();
  void feed(const std::shared_ptr<const quadrotor_msgs::msg::PositionCommand> pMsg, 
    rclcpp::Node::SharedPtr node);
};

class Command_Data_srv
{
public:
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW

  px4_msgs::msg::VehicleCommandAck msg;
  rclcpp::Time rcv_stamp;
  int last_mode_ack;

  Command_Data_srv();
  void feed(const std::shared_ptr<const px4_msgs::msg::VehicleCommandAck> pMsg, rclcpp::Node::SharedPtr node);
};

class Battery_Data_t
{
public:
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  double volt{0.0};
  double percentage{0.0};

  px4_msgs::msg::BatteryStatus msg;
  rclcpp::Time rcv_stamp;

  Battery_Data_t();
  void feed(const std::shared_ptr<const px4_msgs::msg::BatteryStatus> pMsg, rclcpp::Node::SharedPtr node);
};
 
class Takeoff_Land_Data_t
{
public:
  EIGEN_MAKE_ALIGNED_OPERATOR_NEW
  bool triggered{false};
  uint8_t takeoff_land_cmd; // see TakeoffLand.msg for its defination

  quadrotor_msgs::msg::TakeoffLand msg;
  rclcpp::Time rcv_stamp;

  Takeoff_Land_Data_t();
  void feed(const std::shared_ptr<const quadrotor_msgs::msg::TakeoffLand> pMsg, rclcpp::Node::SharedPtr node);
};

#endif