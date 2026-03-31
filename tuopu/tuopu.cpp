#include <memory>
#include <vector>
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"

class SwarmOdomListener : public rclcpp::Node {
public:
    SwarmOdomListener(int num_drones) : Node("swarm_odom_listener"), num_drones_(num_drones) {
        // 1. 初始化 Unix Socket 用于发送数据给 Python
        setup_socket();

        // 2. 为 100 个无人机创建订阅
        for (int i = 1; i <= num_drones_; ++i) {
            std::string topic = "/drone_" + std::to_string(i) + "/odom";
            auto sub = this->create_subscription<nav_msgs::msg::Odometry>(
                topic, 10,
                [this, i](const nav_msgs::msg::Odometry::SharedPtr msg) {
                    this->handle_odom(i, msg);
                });
            subs_.push_back(sub);
        }
    }

private:
    void handle_odom(int id, const nav_msgs::msg::Odometry::SharedPtr msg) {
        // C++ 极速处理：格式化为简易字符串发送给 Python
        // 格式: "ID,X,Y,Z"
        char buffer[128];
        int n = snprintf(buffer, sizeof(buffer), "%d,%.2f,%.2f,%.2f\n", 
                         id, msg->pose.pose.position.x, 
                         msg->pose.pose.position.y, 
                         msg->pose.pose.position.z);
        
        send(sock_, buffer, n, 0);
    }

    void setup_socket() {
        sock_ = socket(AF_UNIX, SOCK_STREAM, 0);
        struct sockaddr_un addr;
        memset(&addr, 0, sizeof(addr));
        addr.sun_family = AF_UNIX;
        strncpy(addr.sun_path, "/tmp/mininet_odom.sock", sizeof(addr.sun_path) - 1);
        connect(sock_, (struct sockaddr *)&addr, sizeof(addr));
    }

    int num_drones_;
    int sock_;
    std::vector<rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr> subs_;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<SwarmOdomListener>(100);
    
    // 使用多线程执行器，充分利用多核 CPU 处理 100 个回调
    rclcpp::executors::MultiThreadedExecutor executor;
    executor.add_node(node);
    executor.spin();
    
    rclcpp::shutdown();
    return 0;
}