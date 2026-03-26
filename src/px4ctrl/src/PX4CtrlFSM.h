#ifndef PX4CTRLFSM_H
#define PX4CTRLFSM_H

#include <rclcpp/rclcpp.hpp>

#include <px4_msgs/msg/vehicle_rates_setpoint.hpp>
#include <px4_msgs/msg/vehicle_attitude_setpoint.hpp>
#include <px4_msgs/msg/offboard_control_mode.hpp>
#include <px4_msgs/msg/vehicle_command.hpp>
#include <px4_msgs/msg/trajectory_setpoint.hpp>
#include <px4_msgs/msg/offboard_control_mode.hpp>
#include "controller.h"
#include "input.h"

struct AutoTakeoffLand_t
{
    bool landed{true};
    rclcpp::Time toggle_takeoff_land_time;
    std::pair<bool, rclcpp::Time> delay_trigger{std::pair<bool, rclcpp::Time>(false, rclcpp::Time(0))};
    Eigen::Vector4d start_pose;
    
    static constexpr double MOTORS_SPEEDUP_TIME = 3.0; // motors idle running for 3 seconds before takeoff
    static constexpr double DELAY_TRIGGER_TIME = 2.0;  // Time to be delayed when reach at target height
};

class PX4CtrlFSM
{
public:
	RC_Data_t rc_data;
	State_Data_t state_data;
	ExtendedState_Data_t extended_state_data;
	Odom_Data_t odom_data;
	Imu_Data_t imu_data;
	Command_Data_t cmd_data;
	Battery_Data_t bat_data;
	Takeoff_Land_Data_t takeoff_land_data;
	Command_Data_srv ack_data;
    
	rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr traj_start_trigger_pub;
	rclcpp::Publisher<px4_msgs::msg::VehicleAttitudeSetpoint>::SharedPtr ctrl_FCU_pub;
	rclcpp::Publisher<px4_msgs::msg::TrajectorySetpoint>::SharedPtr ctrl_realfly_pub;
	rclcpp::Publisher<px4_msgs::msg::VehicleRatesSetpoint>::SharedPtr vehicle_rates_setpoint_pub_;
	rclcpp::Publisher<quadrotor_msgs::msg::Px4ctrlDebug>::SharedPtr debug_pub; //debug
	rclcpp::Publisher<px4_msgs::msg::VehicleCommand>::SharedPtr vehicle_command_pub_;
	rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_;
	rclcpp::Publisher<px4_msgs::msg::OffboardControlMode>::SharedPtr offboard_control_mode_pub_;
 
	quadrotor_msgs::msg::Px4ctrlDebug debug_msg;
	Eigen::Vector4d hover_pose;
	rclcpp::Time last_set_hover_pose_time;
    void setNode(rclcpp::Node* node);
	
    enum State_t
    {
        MANUAL_CTRL = 0,
        AUTO_HOVER,
        CMD_CTRL,
        AUTO_TAKEOFF,
        AUTO_LAND
    };
    
    PX4CtrlFSM(Parameter_t &param_, LinearControl &controller_, rclcpp::Node::SharedPtr node);
	void process();
	bool rc_is_received(const rclcpp::Time &now_time);
	bool cmd_is_received(const rclcpp::Time &now_time);
	bool odom_is_received(const rclcpp::Time &now_time);
	bool imu_is_received(const rclcpp::Time &now_time);
	bool bat_is_received(const rclcpp::Time &now_time);
	bool recv_new_odom();
	State_t get_state() { return state; }
	bool get_landed() { return takeoff_land.landed; }


private:
    State_t state; // Should only be changed in PX4CtrlFSM::process() function!
	AutoTakeoffLand_t takeoff_land;
	Eigen::Vector3d takeoff_land_point;

	// ---- heartbeat -----
	void publish_offboard_control_mode(const rclcpp::Time &now_time);
	// ---- control related ----
	Desired_State_t get_hover_des();
	Desired_State_t get_cmd_des();

	// ---- auto takeoff/land ----
	void motors_idling(const Imu_Data_t &imu, Controller_Output_t &u);  //????
	// controller_Realfly_t
	void land_detector(const State_t state, const Desired_State_t &des, const Odom_Data_t &odom); // Detect landing 
	void set_start_pose_for_takeoff_land(const Odom_Data_t &odom);
	Desired_State_t get_rotor_speed_up_des(const rclcpp::Time now);
	Desired_State_t get_takeoff_land_des(const double speed);

	// ---- tools ----
	void set_hov_with_odom();
	void set_hov_with_rc();

	bool toggle_offboard_mode(bool on_off); // It will only try to toggle once, so not blocked.
	bool toggle_arm_disarm(bool arm); // It will only try to toggle once, so not blocked.
	void reboot_FCU();

	void publish_bodyrate_ctrl(const Controller_Output_t &u, const rclcpp::Time &stamp);
	void publish_attitude_ctrl(const Controller_Output_t &u, const rclcpp::Time &stamp);
	void publish_position_ctrl(const controller_Realfly_t &u, const rclcpp::Time &stamp);
	void publish_speed_ctrl(const controller_Realfly_t &u, const rclcpp::Time &stamp);
	void publish_trigger(const px4_msgs::msg::VehicleOdometry &odom_msg);

	void publish_vehicle_command(uint16_t command, float param1, float param2);
	bool wait_mode_ack();
    Parameter_t &param;
    LinearControl &controller;
    rclcpp::Node::SharedPtr node_;

    // rclcpp::Publisher<px4_msgs::msg::VehicleAttitudeSetpoint>::SharedPtr attitude_pub_;
    // rclcpp::Publisher<px4_msgs::msg::VehicleRatesSetpoint>::SharedPtr vehicle_rates_setpoint_pub_;
    // rclcpp::Publisher<px4_msgs::msg::OffboardControlMode>::SharedPtr offboard_pub_;
    // rclcpp::Publisher<px4_msgs::msg::VehicleCommand>::SharedPtr vehicle_cmd_pub_;
 
};

#endif