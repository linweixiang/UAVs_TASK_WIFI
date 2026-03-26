#include "input.h"

RC_Data_t::RC_Data_t()
{
    rcv_stamp = rclcpp::Time(0);

    last_mode = -1.0;
    last_gear = -1.0;

    // Parameter initilation is very important in RC-Free usage!
    is_hover_mode = true;
    enter_hover_mode = false;
    is_command_mode = true;
    enter_command_mode = false;
    toggle_reboot = false;
    for (int i = 0; i < 4; ++i)
    {
        ch[i] = 0.0;
    }
}

void RC_Data_t::feed(const std::shared_ptr<const px4_msgs::msg::RcChannels> pMsg, rclcpp::Node::SharedPtr node)
{
    msg = *pMsg;
    rclcpp::Time now = node->now();
    rcv_stamp = now;

    for (int i = 0; i < 4; i++)
    {
        ch[i] = msg.channels[i];
        if (ch[i] > DEAD_ZONE)
            ch[i] = (ch[i] - DEAD_ZONE) / (1 - DEAD_ZONE);
        else if (ch[i] < -DEAD_ZONE)
            ch[i] = (ch[i] + DEAD_ZONE) / (1 - DEAD_ZONE);
        else
            ch[i] = 0.0;
    }

    mode = (msg.channels[4] + 1.0) * 0.5;
    gear = (msg.channels[5] + 1.0) * 0.5;
    reboot_cmd = (msg.channels[7] + 1.0) * 0.5;

    check_validity();

    if (!have_init_last_mode)
    {
        have_init_last_mode = true;
        last_mode = mode;
    }
    if (!have_init_last_gear)
    {
        have_init_last_gear = true;
        last_gear = gear;
    }
    if (!have_init_last_reboot_cmd)
    {
        have_init_last_reboot_cmd = true;
        last_reboot_cmd = reboot_cmd;
    }

    // 1
    if (last_mode < API_MODE_THRESHOLD_VALUE && mode > API_MODE_THRESHOLD_VALUE)
        enter_hover_mode = true;
    else
        enter_hover_mode = false;

    if (mode > API_MODE_THRESHOLD_VALUE)
        is_hover_mode = true;
    else
        is_hover_mode = false;

    // 2
    if (is_hover_mode)
    {
        if (last_gear < GEAR_SHIFT_VALUE && gear > GEAR_SHIFT_VALUE)
            enter_command_mode = true;
        else if (gear < GEAR_SHIFT_VALUE)
            enter_command_mode = false;

        if (gear > GEAR_SHIFT_VALUE)
            is_command_mode = true;
        else
            is_command_mode = false;
    }

    // 3
    if (!is_hover_mode && !is_command_mode)
    {
        if (last_reboot_cmd < REBOOT_THRESHOLD_VALUE && reboot_cmd > REBOOT_THRESHOLD_VALUE)
            toggle_reboot = true;
        else
            toggle_reboot = false;
    }
    else
        toggle_reboot = false;

    last_mode = mode;
    last_gear = gear;
    last_reboot_cmd = reboot_cmd;
}

void RC_Data_t::check_validity()
{
    if (mode >= -1.1 && mode <= 1.1 && gear >= -1.1 && gear <= 1.1 && reboot_cmd >= -1.1 && reboot_cmd <= 1.1)
    {
        // pass
    }
    else
    {
        // ROS_ERROR("RC data validity check fail. mode=%f, gear=%f, reboot_cmd=%f", mode, gear, reboot_cmd);
        RCLCPP_ERROR(rclcpp::get_logger("RC node"), "RC data validity check fail. mode=%f, gear=%f, reboot_cmd=%f", mode, gear, reboot_cmd);
    }
}

bool RC_Data_t::check_centered()
{
    bool centered = abs(ch[0]) < 1e-5 && abs(ch[0]) < 1e-5 && abs(ch[0]) < 1e-5 && abs(ch[0]) < 1e-5;
    return centered;
}

Odom_Data_t::Odom_Data_t()
{
    rcv_stamp = rclcpp::Time(0);
    q.setIdentity();
    recv_new_msg = false;
};

void Odom_Data_t::feed(const std::shared_ptr<const px4_msgs::msg::VehicleOdometry> pMsg, 
    rclcpp::Node::SharedPtr node, 
    rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_)
{
    // rclcpp::Clock clock_;
    rclcpp::Time now = node->now();
     
    msg = *pMsg;
    rcv_stamp = now;
    recv_new_msg = true;

    uav_utils::extract_px4odometry(pMsg, p, v, q, w);
    p = uav_utils::ned_to_enu(p);
    v = uav_utils::ned_to_enu(v);
    w = uav_utils::ned_to_enu(w);
    q = uav_utils::ned_to_enu_q(q);

    // check the frequency
    static int one_min_count = 9999;
    static rclcpp::Time last_clear_count_time = rclcpp::Time(0.0);
    auto now_ns = now.nanoseconds();
    auto last_ns = last_clear_count_time.nanoseconds();
    if ((now_ns - last_ns) / 1e9 > 1.0)
    {
        if ( one_min_count < 100 )
        {
            RCLCPP_WARN(node->get_logger(),"ODOM frequency seems lower than 100Hz, which is too low!");
        }
        one_min_count = 0;
        last_clear_count_time = now;
    }
    one_min_count ++;

    nav_msgs::msg::Odometry odom_msg;
    odom_msg.header.frame_id = "world";
    odom_msg.header.stamp = now;
    odom_msg.pose.pose.position.x = p.x();
    odom_msg.pose.pose.position.y = p.y();
    odom_msg.pose.pose.position.z = p.z();

    odom_msg.pose.pose.orientation.x = q.x();
    odom_msg.pose.pose.orientation.y = q.y();
    odom_msg.pose.pose.orientation.z = q.z();
    odom_msg.pose.pose.orientation.w = q.w();
  
    odom_pub_->publish(odom_msg);
}

Imu_Data_t::Imu_Data_t()
{
    rcv_stamp = rclcpp::Time(0);
}

void Imu_Data_t::feed(const std::shared_ptr<const px4_msgs::msg::SensorCombined> pMsg, rclcpp::Node::SharedPtr node)
{ 
    rclcpp::Time now = node->now();

    msg = *pMsg;
    rcv_stamp = now;
    w << msg.gyro_rad[0], msg.gyro_rad[1],msg.gyro_rad[2];
    a << msg.accelerometer_m_s2[0], msg.accelerometer_m_s2[1], msg.accelerometer_m_s2[2];

    w = uav_utils::ned_to_enu(w);
    a = uav_utils::ned_to_enu(a);

    // check the frequency
    static int one_min_count = 9999;
    static rclcpp::Time last_clear_count_time = rclcpp::Time(0.0);

    auto now_ns = now.nanoseconds();
    auto last_ns = last_clear_count_time.nanoseconds();

    if ( (now_ns - last_ns) / 1e9 > 1.0 )
    {
        if ( one_min_count < 100 )
        {
            RCLCPP_WARN(node->get_logger(),"IMU frequency seems lower than 100Hz, which is too low!");
        }
        one_min_count = 0;
        last_clear_count_time = now;
    }
    one_min_count ++;
}

void Imu_Data_t::feed_att(const std::shared_ptr<const px4_msgs::msg::VehicleAttitude> pMsg, rclcpp::Node::SharedPtr node)
{
    
    rclcpp::Time now = node->now();
    att_msg = *pMsg;
    att_rcv_stamp = now;

    q = Eigen::Quaterniond(att_msg.q[0], att_msg.q[1], att_msg.q[2], att_msg.q[3]);
    q = uav_utils::ned_to_enu_q(q);
 
};

State_Data_t::State_Data_t()
{
}

void State_Data_t::feed(const std::shared_ptr<const px4_msgs::msg::VehicleStatus>  pMsg, rclcpp::Node::SharedPtr node)
{
    current_state = *pMsg;
}

ExtendedState_Data_t::ExtendedState_Data_t()
{
}

void ExtendedState_Data_t::feed(const std::shared_ptr<const px4_msgs::msg::VehicleLandDetected> pMsg, rclcpp::Node::SharedPtr node) //
{
    current_extended_state = *pMsg;
}

Command_Data_t::Command_Data_t()
{
    rcv_stamp = rclcpp::Time(0);
}

void Command_Data_t::feed(const std::shared_ptr<const quadrotor_msgs::msg::PositionCommand> pMsg, rclcpp::Node::SharedPtr node)
{

    msg = *pMsg;
    rclcpp::Time now = node->now();
    rcv_stamp = now;


    p(0) = msg.position.x;
    p(1) = msg.position.y;
    p(2) = msg.position.z;

    v(0) = msg.velocity.x;
    v(1) = msg.velocity.y;
    v(2) = msg.velocity.z;

    a(0) = msg.acceleration.x;
    a(1) = msg.acceleration.y;
    a(2) = msg.acceleration.z;

    j(0) = msg.jerk.x;
    j(1) = msg.jerk.y;
    j(2) = msg.jerk.z;
 

    yaw = uav_utils::normalize_angle(msg.yaw);
    yaw_rate = msg.yaw_dot;
    std::cout << "recieve cmd_data" << p << std::endl;
}

Command_Data_srv::Command_Data_srv()
{
    rcv_stamp = rclcpp::Time(0);
    last_mode_ack = 11;
}

void Command_Data_srv::feed(const std::shared_ptr<const px4_msgs::msg::VehicleCommandAck> pMsg, rclcpp::Node::SharedPtr node)
{
    if (pMsg->command == px4_msgs::msg::VehicleCommandAck::VEHICLE_CMD_RESULT_ACCEPTED)
    {
        last_mode_ack = pMsg->result;
    }
}

Battery_Data_t::Battery_Data_t()
{
    rcv_stamp = rclcpp::Time(0);
}

void Battery_Data_t::feed(const std::shared_ptr<const px4_msgs::msg::BatteryStatus> pMsg, rclcpp::Node::SharedPtr node)
{

    msg = *pMsg;
    
    rclcpp::Time now = node->now();
    rcv_stamp = now;

    double voltage = 0;
    for (size_t i = 0; i < pMsg->voltage_cell_v.size(); ++i)
    {
        voltage += pMsg->voltage_cell_v[i];
    }
    volt = 0.8 * volt + 0.2 * voltage; // Naive LPF, cell_voltage has a higher frequency

    // volt = 0.8 * volt + 0.2 * pMsg->voltage; // Naive LPF
    percentage = pMsg->remaining;

    static rclcpp::Time last_print_t = rclcpp::Time(0);
    if (percentage > 0.05)
    {
        if ((rcv_stamp - last_print_t).seconds() > 10)
        {
            RCLCPP_INFO(node->get_logger(),"[px4ctrl] Voltage=%.3f, percentage=%.3f", volt, percentage);
            last_print_t = rcv_stamp;
        }
    }
    else
    {
        if ((rcv_stamp - last_print_t).seconds() > 1)
        {
            // ROS_ERROR("[px4ctrl] Dangerous! voltage=%.3f, percentage=%.3f", volt, percentage);
            last_print_t = rcv_stamp;
        }
    }
}

Takeoff_Land_Data_t::Takeoff_Land_Data_t()
{
    rcv_stamp = rclcpp::Time(0);
}

void Takeoff_Land_Data_t::feed(const std::shared_ptr<const quadrotor_msgs::msg::TakeoffLand> pMsg, rclcpp::Node::SharedPtr node)
{
    msg = *pMsg;
    rclcpp::Time now = node->now();
    rcv_stamp = now;

    triggered = true;
    takeoff_land_cmd = pMsg->takeoff_land_cmd;
}
