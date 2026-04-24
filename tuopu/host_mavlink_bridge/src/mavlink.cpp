#include <rclcpp/rclcpp.hpp>
#include <arpa/inet.h>
#include <unistd.h>
#include <vector>
#include <map>
#include <sys/un.h> // wifi
#include <cmath>    //wifi
#include <cstring>
#include <rosgraph_msgs/msg/clock.hpp>
// #include "drone_bridge/mavlink.h"
extern "C" {
#include <mavlink/common/mavlink.h>
}
#pragma pack(push,1)
struct ControlPacket
{
    uint8_t msg_type;  //1 traj 2 offboard 3 cmd

    float x;
    float y;
    float z;
    float vx;
    float vy;
    float vz;
    float yaw;
    uint16_t mask;
    

    uint16_t command;
    float param1;
    float param2;
    float param3;
    float param4;
    float param5;
    float param6;
    float param7;

};

struct TelemetryPacket
{
    uint8_t msg_type; //10 status 11 odom 12 land 13 ack
 
    uint8_t system_status; 
    uint8_t base_mode;     
    uint32_t custom_mode;

    bool landed;

    float x;
    float y;
    float z;

    float vx;
    float vy;
    float vz;

    float qx;
    float qy;
    float qz;
    float qw;


    uint16_t ack_command;
    uint8_t ack_result;
};

struct Clock
{
    uint8_t msg_type; // 固定为 14
    int32_t clock_sec;
    uint32_t clock_nanosec;
};
#pragma pack(pop)

struct DroneBridge
{
    int drone_id;

    int ctrl_recv_sock;
    int telem_send_sock;

    int mav_recv_sock;
    int mav_send_sock;

    sockaddr_in pod_addr;
    sockaddr_in px4_addr;

    float last_x=0;
    float last_y=0;
    float last_z=0;
    float last_vx=0;
    float last_vy=0;
    float last_vz=0;

    float last_yaw=0;
    uint16_t last_mask;


};

class HostBridge : public rclcpp::Node
{
public:
    HostBridge():Node("host_bridge")
    {
        declare_parameter("drone_min", 1);
        declare_parameter("drone_max", 3);
        
        drone_min_ = get_parameter("drone_min").as_int();
        drone_max_ = get_parameter("drone_max").as_int();
        declare_parameter("extern_target_ip", "127.0.0.1");
        declare_parameter("extern_target_port", 8888);
        declare_parameter("mn_socket_path", "/tmp/mn_wifi.sock");

        std::string extern_ip = get_parameter("extern_target_ip").as_string();
        int extern_port = get_parameter("extern_target_port").as_int();
        std::string mn_path = get_parameter("mn_socket_path").as_string();

        // ================= 3. 初始化 UDP Socket (发给另一个C++) =================
        extern_udp_sock_ = socket(AF_INET, SOCK_DGRAM, 0);
        extern_target_addr_.sin_family = AF_INET;
        extern_target_addr_.sin_port = htons(extern_port);
        inet_pton(AF_INET, extern_ip.c_str(), &extern_target_addr_.sin_addr);
        
        
        RCLCPP_INFO(this->get_logger(), "配置透传 MAVLink 目标 => %s:%d", extern_ip.c_str(), extern_port);

        // ================= 4. 初始化 Unix Socket 地址 (发给Mininet) =================
        mn_addr_.sun_family = AF_UNIX;
        strncpy(mn_addr_.sun_path, mn_path.c_str(), sizeof(mn_addr_.sun_path) - 1);

        clock_sub_ = this->create_subscription<rosgraph_msgs::msg::Clock>(
            "/clock", 
            rclcpp::QoS(1).best_effort(), 
            [this](const rosgraph_msgs::msg::Clock::SharedPtr msg) {

                Clock clo{};
                clo.msg_type = 14; 
                clo.clock_sec = msg->clock.sec;
                clo.clock_nanosec = msg->clock.nanosec;
                
                for (auto const& [id, d] : drones_) {
                    if (d.telem_send_sock > 0 && d.pod_addr.sin_port != 0) { 
                        sendto(d.telem_send_sock, &clo, sizeof(clo), 0, 
                            (sockaddr*)&d.pod_addr, sizeof(d.pod_addr));
                    }
                }
            }
        );
        
        for(int id = drone_min_; id <= drone_max_; id++)
        {
            
            std::string param_name = "pod_ip_" + std::to_string(id);
            declare_parameter(param_name, "");
            std::string current_pod_ip = get_parameter(param_name).as_string();
    
            if(current_pod_ip.empty() || current_pod_ip == "0.0.0.0")
            {
                RCLCPP_FATAL(this->get_logger(), 
                    " 初始化失败！未获取到 Drone %d (Pod %d) 的有效 IP 地址！程序拒绝启动。", 
                    id, id - 1);
                
                // 抛出异常，强制节点崩溃退出，避免发错指令
                throw std::runtime_error("Missing Pod IP configuration for Drone " + std::to_string(id));
            }

            int show_port = 21000 + id; 
 
            RCLCPP_INFO(this->get_logger(), 
                "✅ Drone %d 初始化成功，绑定目标 => %s:%d", 
                id, current_pod_ip.c_str(), show_port);
 
            initDrone(id, current_pod_ip);
        }

        timer_ = create_wall_timer(
            std::chrono::milliseconds(20),
            std::bind(&HostBridge::mainLoop, this));
            
    }

private:
    
void initDrone(int id, const std::string& current_pod_ip)
    {
        DroneBridge d;
        d.drone_id = id;

        d.ctrl_recv_sock = socket(AF_INET, SOCK_DGRAM, 0);
        d.telem_send_sock = socket(AF_INET, SOCK_DGRAM, 0);
        d.mav_recv_sock = socket(AF_INET, SOCK_DGRAM, 0);
        d.mav_send_sock = socket(AF_INET, SOCK_DGRAM, 0);

        sockaddr_in ctrl{};
        ctrl.sin_family = AF_INET;
        ctrl.sin_port = htons(20000 + id); // ⚠️ 注意：这里应该是 20000 还是 21000？根据你的表格，接收 Pod 控制指令是 20000+id
        ctrl.sin_addr.s_addr = INADDR_ANY;
        if (bind(d.ctrl_recv_sock, (sockaddr*)&ctrl, sizeof(ctrl)) < 0) {
            RCLCPP_ERROR(this->get_logger(), "❌ 致命错误: 无法绑定控制端口 %d！可能是被占用。", 20000 + id);
        }

        // --- 核心报警器：PX4 接收端口绑定校验 ---
        sockaddr_in mav{};
        mav.sin_family = AF_INET;
        mav.sin_port = htons(14540 + id); 
        mav.sin_addr.s_addr = INADDR_ANY;
        if (bind(d.mav_recv_sock, (sockaddr*)&mav, sizeof(mav)) < 0) {
            RCLCPP_ERROR(this->get_logger(), "❌ 致命错误: 无法绑定 PX4 数据端口 %d！请先执行: killall -9 host_bridge", 14540 + id);
        }

        // --- 发送给 PX4 的目标地址 ---
        d.px4_addr.sin_family = AF_INET;
        d.px4_addr.sin_port = htons(15540 + id); 
        inet_pton(AF_INET, "127.0.0.1", &d.px4_addr.sin_addr);
        
        // --- 发送给 Pod 的目标地址 ---
        d.pod_addr.sin_family = AF_INET;
        d.pod_addr.sin_port = htons(21000 + id); 
        inet_pton(AF_INET, current_pod_ip.c_str(), &d.pod_addr.sin_addr);

        drones_[id] = d;
    }


    bool recv_control(DroneBridge &d,ControlPacket &pkt)
    {   
        int n=recv(d.ctrl_recv_sock,&pkt,sizeof(pkt),MSG_DONTWAIT);
        if (n > 0) {
        }
        
        return n>0;
    }

    void handle_control(DroneBridge &d,const ControlPacket &pkt)
    {
        if(pkt.msg_type==1)
        {
            d.last_x=pkt.x;
            d.last_y=pkt.y;
            d.last_z=pkt.z;
            d.last_vx=pkt.vx;
            d.last_vy=pkt.vy;
            d.last_vz=pkt.vz;
            d.last_mask=pkt.mask;
            d.last_yaw=pkt.yaw;
        }

        if(pkt.msg_type==3)
        {
            send_command(d,pkt);
        }
    }

    void send_command(DroneBridge &d,const ControlPacket &pkt)
    {
        mavlink_message_t msg;
        mavlink_command_long_t cmd{};
        cmd.target_system = 1 + d.drone_id;      // PX4 默认系统 ID 通常是 1（或者是 d.drone_id，取决于配置）
        cmd.target_component = 1;
        cmd.command=pkt.command;
        cmd.param1=pkt.param1;
        cmd.param2=pkt.param2;
        cmd.param3=pkt.param3;
        cmd.param4=pkt.param4;
        cmd.param5=pkt.param5;
        cmd.param6=pkt.param6;
        cmd.param7=pkt.param7;
        RCLCPP_INFO(this->get_logger(), 
        "🔥 [PodSender] 发送控制指令 -> 命令ID: %u, P1: %.1f, P2: %.1f", pkt.command, pkt.param1, pkt.param2, pkt.param4, pkt.param5, pkt.param6, pkt.param7);
        // 作为网桥发送，你的身份是 GCS(255)，所以 SystemID 写 255
        // mavlink_msg_command_long_encode(255, 0, &msg, &cmd);
        mavlink_msg_command_long_encode_chan(255, 0, d.drone_id, &msg, &cmd);
        // mavlink_msg_command_long_encode(1,200,&msg,&cmd);

        send_msg(d,msg);
    }

    void send_setpoint(DroneBridge &d)
    {
        if(d.last_mask != 3064) return;
        mavlink_message_t msg;
        mavlink_set_position_target_local_ned_t sp{};

        sp.coordinate_frame=MAV_FRAME_LOCAL_NED;
        // sp.type_mask=0b0000111111000111;
        sp.type_mask=0b101111111000;
        sp.x=d.last_x;
        sp.y=d.last_y;
        sp.z=d.last_z;
        sp.vx=d.last_vx;
        sp.vy=d.last_vy;
        sp.vz=d.last_vz;
        sp.yaw=d.last_yaw;
        
        mavlink_msg_set_position_target_local_ned_encode_chan(255, 0, d.drone_id, &msg, &sp);
        // mavlink_msg_set_position_target_local_ned_encode(
        //     1,200,&msg,&sp);

        send_msg(d,msg);
    }

    void send_heartbeat(DroneBridge &d)
    {
        mavlink_message_t msg;
        mavlink_heartbeat_t hb{};

        hb.type = MAV_TYPE_ONBOARD_CONTROLLER; // 身份：机载控制器
        hb.autopilot = MAV_AUTOPILOT_INVALID;  // 选 INVALID 即可，因为你不是飞控本身
        hb.base_mode = 0;
        hb.custom_mode = 0;
        hb.system_status = MAV_STATE_ACTIVE;
 
        mavlink_msg_heartbeat_encode(255, 0, &msg, &hb);

        send_msg(d, msg);
    }

    void send_msg(DroneBridge &d,mavlink_message_t &msg)
    {
        uint8_t buf[300];
        int len=mavlink_msg_to_send_buffer(buf,&msg);

        sendto(
            d.mav_recv_sock,
            buf,
            len,
            0,
            (sockaddr*)&d.px4_addr,
            sizeof(d.px4_addr));

        // ==========================================
        //  2. 将发出的 MAVLink 消息反向解码，提取具体数值 
        // ==========================================
        if (msg.msgid == MAVLINK_MSG_ID_COMMAND_LONG) // 76号消息：控制指令
        {
            mavlink_command_long_t cmd;
            mavlink_msg_command_long_decode(&msg, &cmd);
            
            // 强力全量打印：输出具体的 Command ID 和所有 7 个参数
            RCLCPP_INFO(this->get_logger(), 
                "🚀 [Pod -> PX4] Drone %d 发送指令! 命令ID: %u | Params: [P1:%.1f, P2:%.1f, P3:%.1f, P4:%.1f, P5:%.1f, P6:%.1f, P7:%.1f]", 
                d.drone_id, cmd.command, 
                cmd.param1, cmd.param2, cmd.param3, cmd.param4, 
                cmd.param5, cmd.param6, cmd.param7); 
        } 
        else if (msg.msgid == MAVLINK_MSG_ID_SET_POSITION_TARGET_LOCAL_NED) // 84号消息：目标航点 
        { 
            mavlink_set_position_target_local_ned_t sp; 
            mavlink_msg_set_position_target_local_ned_decode(&msg, &sp); 
            
            // 限流抽样打印：输出具体的期望坐标和掩码 (每2秒看一次) 
            RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 2000,  
                "📤 [Pod -> PX4] Drone %d 发送期望航点 => X: %.2f, Y: %.2f, Z: %.2f | Yaw: %.2f | 掩码: %u",  
                d.drone_id, sp.x, sp.y, sp.z, sp.yaw, sp.type_mask); 
        } 
        else if (msg.msgid == MAVLINK_MSG_ID_HEARTBEAT) // 0号消息：心跳 
        {
            mavlink_heartbeat_t hb;
            mavlink_msg_heartbeat_decode(&msg, &hb);
            
            RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 2000, 
                "💓 [Pod -> PX4] Drone %d 发送网桥心跳维持 => Type: %d", 
                d.drone_id, hb.type);
        }
    }
    

    // bool recv_mavlink(DroneBridge &d,mavlink_message_t &msg)
    // {
    //     uint8_t buf[300];
    //     int n=recv(d.mav_recv_sock,buf,sizeof(buf),MSG_DONTWAIT);

    //     if(n<=0) return false;

    //     mavlink_status_t status;

    //     for(int i=0;i<n;i++)
    //     {
    //         if(mavlink_parse_char(MAVLINK_COMM_0,buf[i],&msg,&status))
    //             return true;
    //     }

    //     return false;
    // }

    void parse_mavlink(DroneBridge &d,mavlink_message_t &msg)
    {
        TelemetryPacket pkt{};
        
        if(msg.msgid==MAVLINK_MSG_ID_HEARTBEAT)
        {
            mavlink_heartbeat_t hb;
            mavlink_msg_heartbeat_decode(&msg,&hb);
            static int hb_count = 0;
            RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 5000, 
                "💖 [PX4 -> Pod] Drone %d 收到心跳 | 系统状态: %u, 基础模式: %u, 飞行模式：%u",
                d.drone_id, hb.system_status, hb.base_mode, hb.custom_mode);
            pkt.msg_type=10;
            pkt.system_status = hb.system_status;
            pkt.base_mode = hb.base_mode;
            pkt.custom_mode = hb.custom_mode; 
        }

        if (msg.msgid == MAVLINK_MSG_ID_ATTITUDE_QUATERNION) 
        {
            mavlink_attitude_quaternion_t att_q;
            mavlink_msg_attitude_quaternion_decode(&msg, &att_q);
            RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 5000, 
                "💖 [PX4 -> Pod] Drone %d 收到姿态 | qx: %f, qy: %f, qw: %f",
                d.drone_id, att_q.q2, att_q.q3, att_q.q1);
            
            if (extern_udp_sock_ != -1) {
                uint8_t raw_buf[MAVLINK_MAX_PACKET_LEN];
                
            int len = mavlink_msg_to_send_buffer(raw_buf, &msg);
            sendto(extern_udp_sock_, raw_buf, len, MSG_DONTWAIT, 
                       (sockaddr*)&extern_target_addr_, sizeof(extern_target_addr_));

            pkt.qx=att_q.q2;
            pkt.qy=att_q.q3;
            pkt.qz=att_q.q3;
            pkt.qw=att_q.q1; 
            // double roll_v  = att_q.rollspeed;
            // double pitch_v = att_q.pitchspeed;
            // double yaw_v   = att_q.yawspeed; 
            }
        }

        if(msg.msgid==MAVLINK_MSG_ID_LOCAL_POSITION_NED)
        {
            mavlink_local_position_ned_t lp;
            mavlink_msg_local_position_ned_decode(&msg,&lp);
            if (extern_udp_sock_ != -1) {
                uint8_t raw_buf[MAVLINK_MAX_PACKET_LEN];
                
                // 黑魔法：将解析好的单一 MAVLink 消息，重新转换为底层的原生二进制字节流
                int len = mavlink_msg_to_send_buffer(raw_buf, &msg);

                // 直接把这几十个字节的纯净流透传出去
                sendto(extern_udp_sock_, raw_buf, len, MSG_DONTWAIT, 
                       (sockaddr*)&extern_target_addr_, sizeof(extern_target_addr_));
            }
            
            RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 2000, 
                "📍 [PX4 -> Pod] Drone %d 真实物理里程计 => 位置: [X:%.2f, Y:%.2f, Z:%.2f]  ", 
                d.drone_id, lp.x, lp.y, lp.z );

            pkt.msg_type=11;
            pkt.x=lp.x;
            pkt.y=lp.y;
            pkt.z=lp.z;
            pkt.vx=lp.vx;
            pkt.vy=lp.vy;
            pkt.vz=lp.vz;

            double dist = std::sqrt(std::pow(lp.x - mn_last_pos_[d.drone_id].first, 2) + 
                                    std::pow(lp.y - mn_last_pos_[d.drone_id].second, 2));
            if (dist > 0.1) {
                // 2. 懒加载连接：如果还没连接，尝试连一下
                if (mn_sock_ == -1) {
                    mn_sock_ = socket(AF_UNIX, SOCK_STREAM, 0);
                    if (connect(mn_sock_, (struct sockaddr*)&mn_addr_, sizeof(mn_addr_)) < 0) {
                        close(mn_sock_);
                        mn_sock_ = -1; // 连不上就静默放弃，下一次再试
                    } else {
                        RCLCPP_INFO(this->get_logger(), "🔌 成功连接到 Mininet-WiFi Socket!");
                    }
                }
                
                // 3. 发送数据
                if (mn_sock_ != -1) {
                    // 注意：这里按你的逻辑传入 ID, X, Y
                    std::string mn_data = std::to_string(d.drone_id) + "," + 
                                          std::to_string(lp.x) + "," + 
                                          std::to_string(lp.y) + "\n";
                    
                    // MSG_NOSIGNAL 非常重要！如果 Python 端突然关闭，C++ 不会被强制 kill
                    if (send(mn_sock_, mn_data.c_str(), mn_data.length(), MSG_NOSIGNAL) < 0) {
                        RCLCPP_WARN(this->get_logger(), "⚠️ Mininet-WiFi 连接断开，准备自动重连...");
                        close(mn_sock_);
                        mn_sock_ = -1;
                    } else {
                        mn_last_pos_[d.drone_id] = {lp.x, lp.y}; // 更新记录
                    }
                }
            }
            // ===================================================================
        }

        if(msg.msgid==MAVLINK_MSG_ID_EXTENDED_SYS_STATE)
        {
            mavlink_extended_sys_state_t st;
            mavlink_msg_extended_sys_state_decode(&msg,&st);
             
            pkt.msg_type=12;
            pkt.landed=(st.landed_state==MAV_LANDED_STATE_ON_GROUND);
        }

        if(msg.msgid==MAVLINK_MSG_ID_COMMAND_ACK)
        {
            mavlink_command_ack_t ack;
            mavlink_msg_command_ack_decode(&msg,&ack);
            if (ack.result == MAV_RESULT_ACCEPTED) {
                RCLCPP_INFO(this->get_logger(),   
                    "✅ [PX4 -> Pod] Drone %d 飞控已接受并执行指令! 命令ID: %u", d.drone_id, ack.command);
            } else {
                RCLCPP_WARN(this->get_logger(), 
                    "❌ [PX4 -> Pod] Drone %d 飞控拒绝执行指令! 命令ID: %u | 拒绝原因码(Result): %u", 
                    d.drone_id, ack.command, ack.result);
            }
            pkt.msg_type=13;
            pkt.ack_command=ack.command;
            pkt.ack_result=ack.result;
        }

        // sendto(
        //     d.telem_send_sock,
        //     &pkt,
        //     sizeof(pkt),
        //     0,
        //     (sockaddr*)&d.pod_addr,
        //     sizeof(d.pod_addr));
        if (pkt.msg_type != 0) 
        {
            int len = sendto(
                d.telem_send_sock,
                &pkt,
                sizeof(pkt),
                0,
                (sockaddr*)&d.pod_addr,
                sizeof(d.pod_addr));

        struct sockaddr_in* addr_in = (struct sockaddr_in*)&d.pod_addr;
            std::string pod_ip = inet_ntoa(addr_in->sin_addr);
            int pod_port = ntohs(addr_in->sin_port);
            
 
        }
    }

    void process_drone(DroneBridge &d)
    {
        ControlPacket pkt;

        // 1. 处理 Pod 发来的控制指令
        while(recv(d.ctrl_recv_sock, &pkt, sizeof(pkt), MSG_DONTWAIT) > 0)
        {
            handle_control(d, pkt);
        }

        send_setpoint(d);
        send_heartbeat(d);

        // 2. 处理 PX4 发来的全部 MAVLink 数据
        uint8_t buf[2048];
        while(true)
        {
            int n = recv(d.mav_recv_sock, buf, sizeof(buf), MSG_DONTWAIT);
            if (n <= 0) break; // 没数据了，退出循环
    
            mavlink_message_t msg;
            mavlink_status_t status;

            for(int i = 0; i < n; i++)
            {
                if(mavlink_parse_char(d.drone_id, buf[i], &msg, &status))
                {
                    parse_mavlink(d, msg);
                }
            }
        }
    }

    void mainLoop()
    {
        for(auto &it:drones_)
        {
            process_drone(it.second);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            
        }
    }

private:
    int drone_min_;
    int drone_max_;
    std::string pod_ip_;

    std::map<int,DroneBridge> drones_;
    rclcpp::Subscription<rosgraph_msgs::msg::Clock>::SharedPtr clock_sub_;
    rclcpp::TimerBase::SharedPtr timer_;
    int extern_udp_sock_;
    struct sockaddr_in extern_target_addr_;
    // wifi
    int mn_sock_ = -1;
    struct sockaddr_un mn_addr_{};
    std::map<int, std::pair<float, float>> mn_last_pos_;
    // wifi
};

int main(int argc,char** argv)
{
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<HostBridge>());
    rclcpp::shutdown();
}