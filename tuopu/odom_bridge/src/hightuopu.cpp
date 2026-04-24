#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <sys/socket.h>
#include <sys/un.h>
#include <cmath>
#include <thread>

class HighFreqOdomBridge : public rclcpp::Node {
public:

    HighFreqOdomBridge() : Node("odom_bridge") {
        // 1. 初始化 Socket 连接 Python 端
        sock_ = socket(AF_UNIX, SOCK_STREAM, 0);
        struct sockaddr_un addr;
        memset(&addr, 0, sizeof(addr));
        addr.sun_family = AF_UNIX;
        strncpy(addr.sun_path, "/tmp/mn_wifi.sock", sizeof(addr.sun_path)-1);

        // 🌟 增加循环重试机制，直到连接成功
        RCLCPP_INFO(this->get_logger(), "尝试连接 Mininet Socket...");
        while (connect(sock_, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
            RCLCPP_WARN(this->get_logger(), "连接失败 (可能是 Python 还没起)，2秒后重试...");
            std::this_thread::sleep_for(std::chrono::seconds(2));
        }
        RCLCPP_INFO(this->get_logger(), "成功连接到 Mininet Python 端！");
 
        // 2. 创建 100 个订阅器
        for (int i = 0; i < 100; ++i) {
            std::string topic = "/drone_" + std::to_string(i) + "/odom";
            last_positions_[i] = {0.0, 0.0, 0.0};
            
            subs_.push_back(this->create_subscription<nav_msgs::msg::Odometry>(
                topic, 10, [this, i](const nav_msgs::msg::Odometry::SharedPtr msg) {
                    auto p = msg->pose.pose.position;
                    // 🌟 核心优化：死区过滤。位移小于 10cm 不更新，减少内核负担
                    double dist = std::sqrt(std::pow(p.x - last_positions_[i][0], 2) + 
                                            std::pow(p.y - last_positions_[i][1], 2));
                    if (dist > 0.1) {
                        last_positions_[i] = {p.x, p.y, p.z};
                        std::string data = std::to_string(i) + "," + 
                                           std::to_string(p.x) + "," + 
                                           std::to_string(p.y) + "\n";
                        send(sock_, data.c_str(), data.length(), 0);
                    }
                }));
        }
    }

private:
    int sock_;
    std::vector<rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr> subs_;
    std::map<int, std::vector<double>> last_positions_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<HighFreqOdomBridge>();
    // 使用多线程执行器利用多核处理 100 个话题
    rclcpp::executors::MultiThreadedExecutor executor;
    executor.add_node(node);
    executor.spin();
    rclcpp::shutdown();
    return 0;
}
