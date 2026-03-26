#include "PX4CtrlParam.h"
#include <rclcpp/rclcpp.hpp>
#include <cmath>  // for M_PI

Parameter_t::Parameter_t()
{
}

void Parameter_t::config_from_node(const rclcpp::Node::SharedPtr &node)
{
 
    auto get_required_param = [&](const std::string &name, auto &value) {
    // 直接获取参数，如果不存在则抛出异常
    if (!node->get_parameter(name, value)) {
        RCLCPP_ERROR(node->get_logger(), "Required parameter '%s' not set!", name.c_str());
        throw std::runtime_error("Missing required parameter: " + name);
    }
};

    // Gains
    get_required_param("gain.Kp0", gain.Kp0);
    get_required_param("gain.Kp1", gain.Kp1);
    get_required_param("gain.Kp2", gain.Kp2);
    get_required_param("gain.Kv0", gain.Kv0);
    get_required_param("gain.Kv1", gain.Kv1);
    get_required_param("gain.Kv2", gain.Kv2);
    get_required_param("gain.Kvi0", gain.Kvi0);
    get_required_param("gain.Kvi1", gain.Kvi1);
    get_required_param("gain.Kvi2", gain.Kvi2);
    get_required_param("gain.KAngR", gain.KAngR);
    get_required_param("gain.KAngP", gain.KAngP);
    get_required_param("gain.KAngY", gain.KAngY);

    // Rotor drag
    get_required_param("rotor_drag.x", rt_drag.x);
    get_required_param("rotor_drag.y", rt_drag.y);
    get_required_param("rotor_drag.z", rt_drag.z);
    get_required_param("rotor_drag.k_thrust_horz", rt_drag.k_thrust_horz);

    // Timeouts
    get_required_param("msg_timeout.odom", msg_timeout.odom);
    get_required_param("msg_timeout.rc", msg_timeout.rc);
    get_required_param("msg_timeout.cmd", msg_timeout.cmd);
    get_required_param("msg_timeout.imu", msg_timeout.imu);
    get_required_param("msg_timeout.bat", msg_timeout.bat);

    // General parameters
    get_required_param("pose_solver", pose_solver);
    get_required_param("mass", mass);
    get_required_param("gra", gra);
    get_required_param("ctrl_freq_max", ctrl_freq_max);
    get_required_param("use_bodyrate_ctrl", use_bodyrate_ctrl);
    get_required_param("use_speed_ctrl", use_speed_ctrl);
    get_required_param("use_position_ctrl", use_position_ctrl);
    get_required_param("max_manual_vel", max_manual_vel);
    get_required_param("max_angle", max_angle);
    get_required_param("low_voltage", low_voltage);

    // RC reverse
    get_required_param("rc_reverse.roll", rc_reverse.roll);
    get_required_param("rc_reverse.pitch", rc_reverse.pitch);
    get_required_param("rc_reverse.yaw", rc_reverse.yaw);
    get_required_param("rc_reverse.throttle", rc_reverse.throttle);

    // Auto takeoff/land
    get_required_param("auto_takeoff_land.enable", takeoff_land.enable);
    get_required_param("auto_takeoff_land.enable_auto_arm", takeoff_land.enable_auto_arm);
    get_required_param("auto_takeoff_land.no_RC", takeoff_land.no_RC);
    get_required_param("auto_takeoff_land.takeoff_height", takeoff_land.height);
    get_required_param("auto_takeoff_land.takeoff_land_speed", takeoff_land.speed);

    // Thrust model
    get_required_param("thrust_model.print_value", thr_map.print_val);
    get_required_param("thrust_model.K1", thr_map.K1);
    get_required_param("thrust_model.K2", thr_map.K2);
    get_required_param("thrust_model.K3", thr_map.K3);
    get_required_param("thrust_model.accurate_thrust_model", thr_map.accurate_thrust_model);
    get_required_param("thrust_model.hover_percentage", thr_map.hover_percentage);

    // Convert max_angle from degrees to radians
    max_angle /= (180.0 / M_PI);

    // Validation checks
    if (takeoff_land.enable_auto_arm && !takeoff_land.enable)
    {
        takeoff_land.enable_auto_arm = false;
        RCLCPP_ERROR(node->get_logger(), "\"enable_auto_arm\" is only allowed with \"auto_takeoff_land\" enabled.");
    }
    
    if (takeoff_land.no_RC && (!takeoff_land.enable_auto_arm || !takeoff_land.enable))
    {
        takeoff_land.no_RC = false;
        RCLCPP_ERROR(node->get_logger(), "\"no_RC\" is only allowed with both \"auto_takeoff_land\" and \"enable_auto_arm\" enabled.");
    }

    if (thr_map.print_val)
    {
        RCLCPP_WARN(node->get_logger(), "You should disable \"print_value\" if you are in regular usage.");
    }
}