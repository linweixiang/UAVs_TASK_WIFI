#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <nav_msgs/msg/path.hpp>
#include <cmath>
#include <string>
#include <memory>
#include <quadrotor_msgs/msg/position_command.hpp>

class SimpleWaypointPlanner : public rclcpp::Node {
public:
    SimpleWaypointPlanner() : Node("simple_waypoint_planner") {
        // 1. 声明并获取 drone_id 参数
        this->declare_parameter<int>("drone_id", 0);
        int drone_id = this->get_parameter("drone_id").as_int();

        // 2. 声明并获取目标位置参数（从 launch 传入）
        this->declare_parameter<double>("target_x", 0.0);
        this->declare_parameter<double>("target_y", 0.0);
        this->declare_parameter<double>("target_z", 0.0);

        target_x_ = this->get_parameter("target_x").as_double();
        target_y_ = this->get_parameter("target_y").as_double();
        target_z_ = this->get_parameter("target_z").as_double();

        // 构建话题前缀，实现分布式独立运行
        std::string prefix = "/drone_" + std::to_string(drone_id);

        // 3. 初始化订阅者和发布者
        odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
            prefix + "/my_odom", 10,
            std::bind(&SimpleWaypointPlanner::odomCallback, this, std::placeholders::_1));

        goal_sub_ = this->create_subscription<geometry_msgs::msg::PoseStamped>(
            prefix + "/goal", 10,
            std::bind(&SimpleWaypointPlanner::goalCallback, this, std::placeholders::_1));

        cmd_pub_ = this->create_publisher<quadrotor_msgs::msg::PositionCommand>(
            prefix + "/position_cmd", 10);   // 通常控制器订阅的话题名为 "position_cmd"

        start_time_ = this->now();
        started_ = false;
        // 初始化状态变量
        has_odom_ = false;
        external_goal_received_ = false;
        param_goal_used_ = false;      // 标记参数目标是否已被使用过

        // 创建定时器，每 1 秒触发一次，用于“激活”路径计算
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(20),
            std::bind(&SimpleWaypointPlanner::timerCallback, this));

        RCLCPP_INFO(this->get_logger(), "简易规划器已启动，控制无人机 ID: %d", drone_id);
        RCLCPP_INFO(this->get_logger(), "目标位置: (%.2f, %.2f, %.2f)", target_x_, target_y_, target_z_);
    }

private:
    // 订阅回调：保存里程计数据
    void odomCallback(const nav_msgs::msg::Odometry::SharedPtr msg) {
        current_pose_ = msg->pose.pose;
        has_odom_ = true;
    }

    // 订阅回调：保存外部目标，但不立即计算
    void goalCallback(const geometry_msgs::msg::PoseStamped::SharedPtr msg) {
        latest_external_goal_ = msg;
        external_goal_received_ = true;
        RCLCPP_INFO(this->get_logger(), "收到外部目标，等待定时器触发计算");
    }

    // 定时器回调：核心路径计算触发点
    void timerCallback() {
        if (!has_odom_) {
            RCLCPP_DEBUG(this->get_logger(), "尚无里程计数据，等待中...");
            return; // 没有里程计，无法计算路径
        }
        if (!started_) {
            start_pose_ = current_pose_;
            start_time_ = this->now();
            started_ = true;
        }
        // 优先使用外部目标（一次性）
        if (external_goal_received_ && latest_external_goal_) {
            generateAndPublishPath(latest_external_goal_->pose);
            // 使用后清除外部目标，避免重复计算
            external_goal_received_ = false;
            latest_external_goal_.reset();
            RCLCPP_INFO(this->get_logger(), "已使用外部目标完成规划");
        }
        // 若无外部目标且参数目标尚未使用过，则使用参数目标
        else if (!param_goal_used_) {
            geometry_msgs::msg::Pose target_pose;
            target_pose.position.x = target_x_;
            target_pose.position.y = target_y_;
            target_pose.position.z = target_z_;
            target_pose.orientation.w = 1.0;  // 默认朝向

            generateAndPublishPath(target_pose);
            param_goal_used_ = true; // 标记已使用，防止重复
            RCLCPP_INFO(this->get_logger(), "已使用参数目标完成规划");
        }
 
 
    }
 
    // 实际生成并发布路径的函数
    void generateAndPublishPath(const geometry_msgs::msg::Pose& target_pose) {
 
        target_x_ = target_pose.position.x;
        target_y_ = target_pose.position.y;
        target_z_ = target_pose.position.z;

        double dt = (this->now() - start_time_).seconds();
        double total_distance = std::sqrt(
            std::pow(target_x_ - start_pose_.position.x, 2) +
            std::pow(target_y_ - start_pose_.position.y, 2) +
            std::pow(target_z_ - start_pose_.position.z, 2));

        // 设定期望速度 (m/s)
        double speed = 1.0;
        double target_t = total_distance / speed;  // 预计总时间

        // 当前位置比例因子
        double s = std::min(dt / target_t, 1.0);  // 归一化时间 [0,1]

        // 线性插值计算期望位置
        double x_des = start_pose_.position.x + s * (target_x_ - start_pose_.position.x);
        double y_des = start_pose_.position.y + s * (target_y_ - start_pose_.position.y);
        double z_des = start_pose_.position.z + s * (target_z_ - start_pose_.position.z);

        // 构造 PositionCommand 消息
        quadrotor_msgs::msg::PositionCommand cmd;
        cmd.header.stamp = this->now();
        cmd.header.frame_id = "map";
        cmd.position.x = x_des;
        cmd.position.y = y_des;
        cmd.position.z = z_des;

        // 速度（可选，如果已知）
        cmd.velocity.x = speed * (target_x_ - start_pose_.position.x) / total_distance;
        cmd.velocity.y = speed * (target_y_ - start_pose_.position.y) / total_distance;
        cmd.velocity.z = speed * (target_z_ - start_pose_.position.z) / total_distance;
        
        // 加速度设为零（或根据实际计算）
        cmd.acceleration.x = 0.0;
        cmd.acceleration.y = 0.0;
        cmd.acceleration.z = 0.0;

        // 偏航（这里设为0，或根据 target_pose 的 orientation 设置）
        cmd.yaw = 0.0;
        cmd.yaw_dot = 0.0;

        cmd_pub_->publish(cmd);
    }

    // 成员变量
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr goal_sub_;
    rclcpp::Publisher<quadrotor_msgs::msg::PositionCommand>::SharedPtr cmd_pub_;
    rclcpp::TimerBase::SharedPtr timer_;

    geometry_msgs::msg::Pose current_pose_;
    geometry_msgs::msg::Pose start_pose_;
    rclcpp::Time start_time_;

    bool started_;
 
    bool has_odom_;

    // 外部目标相关
    geometry_msgs::msg::PoseStamped::SharedPtr latest_external_goal_;
    bool external_goal_received_;

    // 参数目标
    double target_x_, target_y_, target_z_;
    bool param_goal_used_;   // 确保参数目标只使用一次
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SimpleWaypointPlanner>());
    rclcpp::shutdown();
    return 0;
}