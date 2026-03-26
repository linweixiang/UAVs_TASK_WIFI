#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <nav_msgs/msg/path.hpp>
#include <geometry_msgs/msg/point_stamped.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>

#include <memory>
#include <vector>
#include <string>
#include <cmath>

class WaypointGenerator : public rclcpp::Node
{
public:
    WaypointGenerator() : Node("waypoint_generator")
    {
        // 声明参数：无人机数量，默认10
        this->declare_parameter<int>("drone_count", 10);
        drone_count_ = this->get_parameter("drone_count").as_int();

        // 为每架无人机分配状态存储
        drone_odom_.resize(drone_count_);
        drone_target_.resize(drone_count_);
        drone_has_target_.resize(drone_count_, false);

        // 创建订阅者和发布者
        for (int i = 0; i < drone_count_; ++i) {
            // 里程计订阅
            std::string odom_topic = "/drone_" + std::to_string(i) + "/visual_slam/odom";
            auto odom_sub = this->create_subscription<nav_msgs::msg::Odometry>(
                odom_topic, 10,
                [this, i](const nav_msgs::msg::Odometry::SharedPtr msg) {
                    this->odom_callback(msg, i);
                });
            odom_subs_.push_back(odom_sub);

            // 目标点订阅
            std::string target_topic = "/drone_" + std::to_string(i) + "_target";
            auto target_sub = this->create_subscription<geometry_msgs::msg::PointStamped>(
                target_topic, 10,
                [this, i](const geometry_msgs::msg::PointStamped::SharedPtr msg) {
                    this->target_callback(msg, i);
                });
            target_subs_.push_back(target_sub);

            // 路径发布者
            std::string path_topic = "/drone_" + std::to_string(i) + "/planning/pos_cmd";
            auto path_pub = this->create_publisher<geometry_msgs::msg::PoseStamped>(path_topic, 10);
            path_pub_.push_back(path_pub);

            // 从参数读取初始目标点（如果提供）
            std::string param_x = "target_x_" + std::to_string(i);
            std::string param_y = "target_y_" + std::to_string(i);
            std::string param_z = "target_z_" + std::to_string(i);
            this->declare_parameter<double>(param_x, 0.0);
            this->declare_parameter<double>(param_y, 0.0);
            this->declare_parameter<double>(param_z, 0.0);

            double tx = this->get_parameter(param_x).as_double();
            double ty = this->get_parameter(param_y).as_double();
            double tz = this->get_parameter(param_z).as_double();
            // 如果参数非零（或根据需要），设置初始目标
            // 这里简单认为只要参数被显式设置（非默认0）就使用
            if (tx != 0.0 || ty != 0.0 || tz != 0.0) {
                drone_target_[i].x = tx;
                drone_target_[i].y = ty;
                drone_target_[i].z = tz;
                drone_has_target_[i] = true;
                RCLCPP_INFO(this->get_logger(), "Drone %d initial target: (%.2f, %.2f, %.2f)", i, tx, ty, tz);
            }
        }

        // 定时器：每隔1秒计算并发布路径
        timer_ = this->create_wall_timer(
            std::chrono::seconds(20),
            std::bind(&WaypointGenerator::publish_paths, this));
    }

private:
    struct Point {
        double x, y, z;
    };

    void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg, int drone_id)
    {
        drone_odom_[drone_id].x = msg->pose.pose.position.x;
        drone_odom_[drone_id].y = msg->pose.pose.position.y;
        drone_odom_[drone_id].z = msg->pose.pose.position.z;
        // 可保存frame_id等，但路径发布时使用固定frame
    }

    void target_callback(const geometry_msgs::msg::PointStamped::SharedPtr msg, int drone_id)
    {
        drone_target_[drone_id].x = msg->point.x;
        drone_target_[drone_id].y = msg->point.y;
        drone_target_[drone_id].z = msg->point.z;
        drone_has_target_[drone_id] = true;
        RCLCPP_INFO(this->get_logger(), "Drone %d target updated: (%.2f, %.2f, %.2f)", 
                    drone_id, msg->point.x, msg->point.y, msg->point.z);
    }

    void publish_paths()
    {
        for (int i = 0; i < drone_count_; ++i) {
            if (!drone_has_target_[i]) {
                // 没有目标点，跳过
                continue;
            }

            // 获取当前位置和目标点
            const Point& cur = drone_odom_[i];
            const Point& tgt = drone_target_[i];

            // 计算距离
            double dx = tgt.x - cur.x;
            double dy = tgt.y - cur.y;
            double dz = tgt.z - cur.z;
            double dist = std::sqrt(dx*dx + dy*dy + dz*dz);

            // 生成路径点
            nav_msgs::msg::Path path;
            path.header.stamp = this->get_clock()->now();
            path.header.frame_id = "odom";  // 可根据实际情况调整

            if (dist < 1e-3) {
                // 已经在目标点，只包含目标点本身
                geometry_msgs::msg::PoseStamped pose;
                pose.header = path.header;
                pose.pose.position.x = tgt.x;
                pose.pose.position.y = tgt.y;
                pose.pose.position.z = tgt.z;
                pose.pose.orientation.w = 1.0;
                
            } else {
                // 计算步数（间隔1米）
                int steps = static_cast<int>(std::ceil(dist));
                for (int s = 1; s <= steps; ++s) {
                    double ratio = static_cast<double>(s) / steps;
                    geometry_msgs::msg::PoseStamped pose;
                    pose.header.stamp = path.header.stamp;  // 每个点的时间戳可设为相同
                    pose.header.frame_id = "odom";
                    pose.pose.position.x = cur.x + dx * ratio;
                    pose.pose.position.y = cur.y + dy * ratio;
                    pose.pose.position.z = cur.z + dz * ratio;
                    pose.pose.orientation.w = 1.0;
            
                }
            }

            // 发布路径
            path_pub_[i]->publish(pose);
        }
    }

    int drone_count_;
    std::vector<Point> drone_odom_;
    std::vector<Point> drone_target_;
    std::vector<bool> drone_has_target_;

    std::vector<rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr> odom_subs_;
    std::vector<rclcpp::Subscription<geometry_msgs::msg::PointStamped>::SharedPtr> target_subs_;
    std::vector<rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr> path_pub_;

    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<WaypointGenerator>());
    rclcpp::shutdown();
    return 0;
}