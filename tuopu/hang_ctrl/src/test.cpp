#include <iostream>
#include <array>
#include <cstring>
#include <thread>
#include <chrono>
#include <mutex>
#include <zmq.hpp> // 依赖 cppzmq
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <Eigen/Dense>
#include <cmath>
#include <cstring>
extern "C" {
#include <mavlink/common/mavlink.h>
}
#pragma pack(push, 1)
struct a {
    int id;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double yaw;
    double roll;
    double pitch;
    double yaw_v;
};

struct MyContainerStdArray {
    std::array<a, 100> items;
};
#pragma pack(pop)  
MyContainerStdArray global_container; // 全局存储 100 架无人机的数据
std::mutex data_mutex;                // 数据保护锁
 
void udp_receiver_thread_func() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        std::cerr << "[UDP 线程] Socket 创建失败!" << std::endl;
        return;
    } 
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9020); 
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "[UDP 线程] 端口 9020 绑定失败!" << std::endl;
        close(sock);
        return;
    } 
    std::cout << "🚀 [UDP 线程] 极速纯净接收端已启动，监听 9020 端口..." << std::endl; 
    uint8_t buf[2048];
    mavlink_message_t msg;
    mavlink_status_t status;

    while (true) {
        // 阻塞等待底层其它 C++ 程序发来的 MAVLink 字节流
        int n = recvfrom(sock, buf, sizeof(buf), 0, nullptr, nullptr);
        
        if (n > 0) {
            for (int i = 0; i < n; i++) {
                if (mavlink_parse_char(MAVLINK_COMM_0, buf[i], &msg, &status)) {
                    
                    // 解析里程计数据
                    if (msg.msgid == MAVLINK_MSG_ID_LOCAL_POSITION_NED) {
                        mavlink_local_position_ned_t lp;
                        mavlink_msg_local_position_ned_decode(&msg, &lp);
                        
                        // 获取无人机 ID (假设 PX4 sysid 从 1 开始，数组索引从 0 开始)
                        int drone_idx = msg.sysid - 2; 

                        if (drone_idx >= 0 && drone_idx < 100) {
                            // 🔒 加锁：防止 ZMQ 线程在此刻读取不完整的数据
                            std::lock_guard<std::mutex> lock(data_mutex);
                            
                            // global_container.items[drone_idx].x = lp.x;
                            // global_container.items[drone_idx].y = lp.y;
                            // global_container.items[drone_idx].z = lp.z;
                            // global_container.items[drone_idx].vx = lp.vx;
                            // global_container.items[drone_idx].vy = lp.vy;
                            // global_container.items[drone_idx].vz = lp.vz;  //北东地
                            global_container.items[drone_idx].x = lp.y;    
                            global_container.items[drone_idx].y = lp.x;
                            global_container.items[drone_idx].z = -lp.z;
                            global_container.items[drone_idx].vx = lp.vy;
                            global_container.items[drone_idx].vy = lp.vx;
                            global_container.items[drone_idx].vz = -lp.vz;  //东北天
                            // 注意：LOCAL_POSITION_NED 包里没有姿态(yaw/roll/pitch)数据
                            // 如果需要姿态，需要额外在这里解析 msg.msgid == MAVLINK_MSG_ID_ATTITUDE
                        }
                    }
                    if (msg.msgid == MAVLINK_MSG_ID_ATTITUDE_QUATERNION) {
                        mavlink_attitude_quaternion_t att_q;
                        mavlink_msg_attitude_quaternion_decode(&msg, &att_q);
                        Eigen::Quaterniond q_ned(att_q.q1, att_q.q2, att_q.q3, att_q.q4);

                        
                        static const Eigen::Quaterniond NED_TO_ENU = 
                            Eigen::Quaterniond(Eigen::AngleAxisd(-M_PI/2.0, Eigen::Vector3d::UnitZ())) * Eigen::Quaterniond(Eigen::AngleAxisd(M_PI, Eigen::Vector3d::UnitX()));
 
                        static const Eigen::Quaterniond FRD_TO_FLU(Eigen::AngleAxisd(M_PI, Eigen::Vector3d::UnitX()));
                        Eigen::Quaterniond q_enu = NED_TO_ENU * q_ned * FRD_TO_FLU;
                        Eigen::Vector3d euler_enu = q_enu.toRotationMatrix().eulerAngles(2, 1, 0);
                        // Eigen::Vector3d euler_enu = q_ned.toRotationMatrix().eulerAngles(2, 1, 0);
                         
                        
                        int drone_idx = msg.sysid - 2; 

                        if (drone_idx >= 0 && drone_idx < 100) {
                            // 🔒 加锁：防止 ZMQ 线程在此刻读取不完整的数据
                            std::lock_guard<std::mutex> lock(data_mutex);
                             
                            global_container.items[drone_idx].yaw = euler_enu[0];
                            global_container.items[drone_idx].pitch = euler_enu[1];
                            global_container.items[drone_idx].roll = euler_enu[2];
                            global_container.items[drone_idx].yaw_v = -att_q.yawspeed;//东北天
                            // global_container.items[drone_idx].yaw_v = att_q.yawspeed;//北东地
                            
                        }
                    }
                }
            }
        }
    }
    close(sock);
}

int main() { 
    for (int i = 0; i < 100; ++i) { 
        global_container.items[i].id = i + 1;   
    }  
    std::thread udp_thread(udp_receiver_thread_func);
    udp_thread.detach(); // detach 后台运行，主线程不被阻塞 
    try {
        zmq::context_t context(1);
        zmq::socket_t publisher(context, zmq::socket_type::pub); 
        std::string bind_address = "tcp://0.0.0.0:40001";
        publisher.bind(bind_address);
        std::cout << "📡 [主线程] ZMQ 发送端已启动: " << bind_address << std::endl; 
        int count = 0;  
        while (true) {  
            zmq::message_t message(sizeof(MyContainerStdArray)); 
            { 
                std::lock_guard<std::mutex> lock(data_mutex);
                std::memcpy(message.data(), &global_container, sizeof(MyContainerStdArray));
            } // 离开大括号作用域，锁自动释放，UDP 线程又可以继续写数据了 
            publisher.send(message, zmq::send_flags::none);

            count++;
            if (count % 10 == 0) { // 每秒打印一次，防止刷屏
                std::cout << "ZMQ 已发送 " << count << " 次包 | ID[0] 的 x 坐标 = " 
                          << global_container.items[0].x << std::endl;
            }
            std::cout << "第 " << count << " 次发送 | ID[0]=" << global_container.items[0].id
                    << " | ID[99]=" << global_container.items[99].id
                    << " | yaw=" << global_container.items[0].yaw
                    << " | 坐标系=" << "ENU" << std::endl;   
            // 严格控制发送频率：100ms (10Hz)
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

    } catch (const zmq::error_t& e) {
        std::cerr << "ZMQ 错误: " << e.what() << std::endl;
    }

    return 0;
}
 
 

 