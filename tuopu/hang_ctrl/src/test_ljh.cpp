// #include <iostream>
// #include <cstring>
// #include <zmq.hpp>          // 依赖 cppzmq
// #include <cstdio>           // 用于 printf

// // --- 必须与发送端保持绝对一致的结构体定义 ---
// #pragma pack(push, 1)
// struct Stationask {
//     int DroneId;
//     int TaskId;
// };
// #pragma pack(pop)

// int main() {
//     try {
//         zmq::context_t ctx(1);
//         zmq::socket_t sock(ctx, zmq::socket_type::sub);
//         zmq::context_t ctxall(1);
//         zmq::socket_t sockall(ctxall, zmq::socket_type::sub);
//         // 连接到发送端
//         std::string connect_address = "tcp://192.168.0.254:40003";
//         std::string connect_addressall = "tcp://192.168.0.254:40002";

//         sock.connect(connect_address);
//         sock.set(zmq::sockopt::subscribe, "");   // 订阅所有消息

//         sockall.connect(connect_addressall);
//         sockall.set(zmq::sockopt::subscribe, "");   // 订阅所有消息
//         std::cout << "接收端已启动，监听: " << connect_address << std::endl;
//         std::cout << "接收端已启动，监听: " << connect_addressall << std::endl;
        
//         std::vector<zmq::pollitem_t> items = {
//             {sock, 0, ZMQ_POLLIN, 0},
//             {sockall, 0, ZMQ_POLLIN, 0}
//         };

//         while (true) {
//             zmq::poll(items, std::chrono::milliseconds(-1)); // 阻塞等待
//             for (auto& item : items) {
//                 if (item.revents & ZMQ_POLLIN) {
//                     zmq::socket_t& socket = (item.socket == sock) ? sock : sockall;
//                     // 循环接收该 socket 的多帧消息
//                     bool first = true;
//                     while (true) {
//                         zmq::message_t msg;
//                         auto res = socket.recv(msg, zmq::recv_flags::none);
                        
//                         std::cout << "  大小: " << msg.size() << " 字节" << std::endl;
//                         if (msg.size() == sizeof(Stationask)) {
//                             Stationask task;
//                             std::memcpy(&task, msg.data(), sizeof(Stationask));
//                             std::cout << "  解析成功: DroneId=" << task.DroneId
//                                     << ", TaskId=" << task.TaskId << std::endl;
//                         }
//                         if (!res) break;
//                         // 处理 msg
//                         if (!msg.more()) break;
//                     }
//                 }
//             }
       
//         }

//     } catch (const zmq::error_t& e) {
//         std::cerr << "ZMQ 错误: " << e.what() << std::endl;
//         return 1;
//     }

//     return 0;
// }

////上面可以用
/////////
#include <iostream>
#include <cstring>
#include <vector>
#include <array>
#include <zmq.hpp>

#pragma pack(push, 1)
struct Stationask {
    int DroneId;
    int TaskId;
};

struct Task {    
    int TaskId;     
    double x;     
    double y;     
    double z;     
    int TaskType; 
};  

struct TaskList {     
    int flag;     
    int TaskNum;     
    std::array<Task, 50> items; 
}; 
#pragma pack(pop)

int main() {
    try {
        // 建议：共用一个 context
        zmq::context_t context(1);

        zmq::socket_t sock(context, zmq::socket_type::sub);
        zmq::socket_t sockall(context, zmq::socket_type::sub);
        zmq::socket_t socktask(context, zmq::socket_type::sub);

        // 连接地址
        sock.connect("tcp://192.168.0.254:40003");
        sock.set(zmq::sockopt::subscribe, "");

        sockall.connect("tcp://192.168.0.254:40002");
        sockall.set(zmq::sockopt::subscribe, "");

        socktask.connect("tcp://192.168.0.254:40004");
        socktask.set(zmq::sockopt::subscribe, "");

        // 构造 poll items
        // 直接传入 socket 对象，cppzmq 会自动处理转换
        std::vector<zmq::pollitem_t> items = {
            { sock, 0, ZMQ_POLLIN, 0 },
            { sockall, 0, ZMQ_POLLIN, 0 },
            { socktask, 0, ZMQ_POLLIN, 0 }
        };

        std::cout << "接收端已启动，开始轮询..." << std::endl;

        while (true) {
            // 阻塞等待
            zmq::poll(items, std::chrono::milliseconds(-1));

            // --- 端口 40003 (Stationask) ---
            if (items[0].revents & ZMQ_POLLIN) {
                zmq::message_t msg;
                if (sock.recv(msg, zmq::recv_flags::none)) {
                    if (msg.size() == sizeof(Stationask)) {
                        Stationask s;
                        std::memcpy(&s, msg.data(), sizeof(s));
                        std::cout << "[40003] DroneId=" << s.DroneId << " TaskId=" << s.TaskId << std::endl;
                    }
                }
            }

            // --- 端口 40002 (sockall) ---
            if (items[1].revents & ZMQ_POLLIN) {
                zmq::message_t msg;
                if (sockall.recv(msg, zmq::recv_flags::none)) {
                    std::cout << "[40002] 收到数据，大小: " << msg.size() << std::endl;
                }
            }

            // --- 端口 40004 (TaskList) ---
            if (items[2].revents & ZMQ_POLLIN) {
                zmq::message_t msg;
                if (socktask.recv(msg, zmq::recv_flags::none)) {
                    if (msg.size() == sizeof(TaskList)) {
                        TaskList list;
                        std::memcpy(&list, msg.data(), sizeof(list));
                        std::cout << "[40004] TaskNum=" << list.TaskNum << std::endl;
                        
                        int count = std::min(list.TaskNum, 50);
                        for(int i=0; i<count; ++i) {
                            std::cout << "  Task " << i << ": ID=" << list.items[i].TaskId << std::endl;
                            std::cout << "  x  : =" << list.items[i].x << std::endl;
                            std::cout << "  y  : =" << list.items[i].y << std::endl;
                            std::cout << "  z  : =" << list.items[i].z << std::endl;
                        }
                    } else {
                        std::cout << "[40004] 长度错误: " << msg.size() << " 期望: " << sizeof(TaskList) << std::endl;
                    }
                }
            }
        }
    } catch (const zmq::error_t& e) {
        std::cerr << "ZMQ 错误: " << e.what() << std::endl;
    }
    return 0;
}

 