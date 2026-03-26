#include <rclcpp/rclcpp.hpp>
#include <boost/thread.hpp>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>
#include <memory>
#include <traj_utils/msg/multi_bsplines.hpp>
#include <traj_utils/msg/bspline.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <std_msgs/msg/empty.hpp>
#include <cbba_interfaces/msg/cbba_task_bid.hpp>
#include <cbba_interfaces/msg/cpp_state_array.hpp>
#include <cbba_interfaces/msg/state.hpp>
#include <cbba_interfaces/msg/cbba_time_stamp.hpp>
#include <cbba_interfaces/msg/cpp_state.hpp>
#include <cbba_interfaces/msg/cbba_state.hpp>
#include <cbba_interfaces/msg/task.hpp>

#include <cstring>
#include <vector>
// 引入 ZMQ 头文件
#include <zmq.hpp>
 
#define BUF_LEN 1048576    // 1MB
#define BUF_LEN_SHORT 1024 // 1KB

using namespace std;

// ZMQ 全局资源
zmq::context_t zmq_ctx_(1);
std::unique_ptr<zmq::socket_t> pub_sock_;
std::unique_ptr<zmq::socket_t> sub_sock_;

rclcpp::Subscription<traj_utils::msg::MultiBsplines>::SharedPtr swarm_trajs_sub_;
rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr other_odoms_sub_;
rclcpp::Subscription<std_msgs::msg::Empty>::SharedPtr emergency_stop_sub_;
rclcpp::Subscription<traj_utils::msg::Bspline>::SharedPtr one_traj_sub_;
rclcpp::Subscription<cbba_interfaces::msg::Task>::SharedPtr my_task_sub_;
rclcpp::Subscription<cbba_interfaces::msg::CPPState>::SharedPtr my_CPPS_sub_;
rclcpp::Subscription<cbba_interfaces::msg::CBBAState>::SharedPtr my_CBBA_sub_;

rclcpp::Publisher<traj_utils::msg::MultiBsplines>::SharedPtr swarm_trajs_pub_;
rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr other_odoms_pub_;
rclcpp::Publisher<std_msgs::msg::Empty>::SharedPtr emergency_stop_pub_;
rclcpp::Publisher<traj_utils::msg::Bspline>::SharedPtr one_traj_pub_;
rclcpp::Publisher<cbba_interfaces::msg::Task>::SharedPtr other_task_pub_;
rclcpp::Publisher<cbba_interfaces::msg::CPPState>::SharedPtr other_CPPS_pub_;
rclcpp::Publisher<cbba_interfaces::msg::CBBAState>::SharedPtr other_CBBA_pub_;
string multicast_address_; // 例如: epgm://wlan0;239.192.1.1:8080
int drone_id_;
double odom_broadcast_freq_;
char send_buf_[BUF_LEN], recv_buf_[BUF_LEN], udp_recv_buf_[BUF_LEN], udp_send_buf_[BUF_LEN];

traj_utils::msg::MultiBsplines::SharedPtr bsplines_msg_;
nav_msgs::msg::Odometry::SharedPtr odom_msg_;
std_msgs::msg::Empty::SharedPtr stop_msg_;
traj_utils::msg::Bspline::SharedPtr bspline_msg_;
cbba_interfaces::msg::Task::SharedPtr task_msg_;
cbba_interfaces::msg::CPPState::SharedPtr CPPS_State_msg_;
cbba_interfaces::msg::CBBAState::SharedPtr CBBA_State_msg_;

enum MESSAGE_TYPE
{
  ODOM = 888,
  MULTI_TRAJ,
  ONE_TRAJ,
  STOP,
  CBBA_STATE,
  CPPS_STATE,
  TASK,
} massage_type_;

// ==========================================================
// 序列化与反序列化函数 (保持你原有逻辑不变)
// ==========================================================

int serializeMultiBsplines(const std::shared_ptr<const traj_utils::msg::MultiBsplines> &msg) {
  char *ptr = send_buf_;
  unsigned long total_len = 0;
  total_len += sizeof(MESSAGE_TYPE) + sizeof(int32_t) + sizeof(size_t);
  for (size_t i = 0; i < msg->traj.size(); i++) {
    total_len += sizeof(int32_t) + sizeof(int32_t) + sizeof(double) + sizeof(int64_t) + sizeof(double);
    total_len += sizeof(size_t) + msg->traj[i].knots.size() * sizeof(double);
    total_len += sizeof(size_t) + (3 * msg->traj[i].pos_pts.size()) * sizeof(double);
    total_len += sizeof(size_t) + msg->traj[i].yaw_pts.size() * sizeof(double);
  }
  if (total_len + 1 > BUF_LEN) {
    RCLCPP_ERROR(rclcpp::get_logger("serializeMultiBsplines"), "[bridge_node] Topic is too large");
    return -1;
  }

  *((MESSAGE_TYPE *)ptr) = MESSAGE_TYPE::MULTI_TRAJ; ptr += sizeof(MESSAGE_TYPE);
  *((int32_t *)ptr) = msg->drone_id_from; ptr += sizeof(int32_t);
  *((size_t *)ptr) = msg->traj.size(); ptr += sizeof(size_t);
  for (size_t i = 0; i < msg->traj.size(); i++) {
    *((int32_t *)ptr) = msg->traj[i].drone_id; ptr += sizeof(int32_t);
    *((int32_t *)ptr) = msg->traj[i].order; ptr += sizeof(int32_t);
    *((double *)ptr) = msg->traj[i].start_time.sec + msg->traj[i].start_time.nanosec / 1e9; ptr += sizeof(double);
    *((int64_t *)ptr) = msg->traj[i].traj_id; ptr += sizeof(int64_t);
    *((double *)ptr) = msg->traj[i].yaw_dt; ptr += sizeof(double);

    *((size_t *)ptr) = msg->traj[i].knots.size(); ptr += sizeof(size_t);
    for (size_t j = 0; j < msg->traj[i].knots.size(); j++) {
      *((double *)ptr) = msg->traj[i].knots[j]; ptr += sizeof(double);
    }
    *((size_t *)ptr) = msg->traj[i].pos_pts.size(); ptr += sizeof(size_t);
    for (size_t j = 0; j < msg->traj[i].pos_pts.size(); j++) {
      *((double *)ptr) = msg->traj[i].pos_pts[j].x; ptr += sizeof(double);
      *((double *)ptr) = msg->traj[i].pos_pts[j].y; ptr += sizeof(double);
      *((double *)ptr) = msg->traj[i].pos_pts[j].z; ptr += sizeof(double);
    }
    *((size_t *)ptr) = msg->traj[i].yaw_pts.size(); ptr += sizeof(size_t);
    for (size_t j = 0; j < msg->traj[i].yaw_pts.size(); j++) {
      *((double *)ptr) = msg->traj[i].yaw_pts[j]; ptr += sizeof(double);
    }
  }
  return ptr - send_buf_;
}

int deserializeMultiBsplines(std::shared_ptr<traj_utils::msg::MultiBsplines> &msg) {
  char *ptr = recv_buf_;
  ptr += sizeof(MESSAGE_TYPE);
  msg->drone_id_from = *((int32_t *)ptr); ptr += sizeof(int32_t);
  msg->traj.resize(*((size_t *)ptr)); ptr += sizeof(size_t);
  for (size_t i = 0; i < msg->traj.size(); i++) {
    msg->traj[i].drone_id = *((int32_t *)ptr); ptr += sizeof(int32_t);
    msg->traj[i].order = *((int32_t *)ptr); ptr += sizeof(int32_t);
    double time_in_seconds = *((double *)ptr);
    msg->traj[i].start_time.sec = static_cast<int32_t>(time_in_seconds);
    msg->traj[i].start_time.nanosec = static_cast<uint32_t>((time_in_seconds - msg->traj[i].start_time.sec) * 1e9);
    ptr += sizeof(double);
    msg->traj[i].traj_id = *((int64_t *)ptr); ptr += sizeof(int64_t);
    msg->traj[i].yaw_dt = *((double *)ptr); ptr += sizeof(double);

    msg->traj[i].knots.resize(*((size_t *)ptr)); ptr += sizeof(size_t);
    for (size_t j = 0; j < msg->traj[i].knots.size(); j++) {
      msg->traj[i].knots[j] = *((double *)ptr); ptr += sizeof(double);
    }
    msg->traj[i].pos_pts.resize(*((size_t *)ptr)); ptr += sizeof(size_t);
    for (size_t j = 0; j < msg->traj[i].pos_pts.size(); j++) {
      msg->traj[i].pos_pts[j].x = *((double *)ptr); ptr += sizeof(double);
      msg->traj[i].pos_pts[j].y = *((double *)ptr); ptr += sizeof(double);
      msg->traj[i].pos_pts[j].z = *((double *)ptr); ptr += sizeof(double);
    }
    msg->traj[i].yaw_pts.resize(*((size_t *)ptr)); ptr += sizeof(size_t);
    for (size_t j = 0; j < msg->traj[i].yaw_pts.size(); j++) {
      msg->traj[i].yaw_pts[j] = *((double *)ptr); ptr += sizeof(double);
    }
  }
  return ptr - recv_buf_;
}

int serializeOdom(const std::shared_ptr<const nav_msgs::msg::Odometry> &msg) {
  char *ptr = udp_send_buf_;
  unsigned long total_len = sizeof(size_t) + msg->child_frame_id.length() * sizeof(char) +
                            sizeof(size_t) + msg->header.frame_id.length() * sizeof(char) +
                            sizeof(double) + 7 * sizeof(double) + 36 * sizeof(double) +
                            6 * sizeof(double) + 36 * sizeof(double);
  if (total_len + 1 > BUF_LEN) { return -1; }

  *((MESSAGE_TYPE *)ptr) = MESSAGE_TYPE::ODOM; 
  ptr += sizeof(MESSAGE_TYPE);
  size_t len = msg->child_frame_id.length();
  *((size_t *)ptr) = len; 
  ptr += sizeof(size_t);
  memcpy((void *)ptr, (void *)msg->child_frame_id.c_str(), len * sizeof(char)); 
  ptr += len * sizeof(char);
  len = msg->header.frame_id.length();
  *((size_t *)ptr) = len; ptr += sizeof(size_t);
  memcpy((void *)ptr, (void *)msg->header.frame_id.c_str(), len * sizeof(char)); ptr += len * sizeof(char);
  
  *((double *)ptr) = msg->header.stamp.sec + msg->header.stamp.nanosec / 1e9; ptr += sizeof(double);
  *((double *)ptr) = msg->pose.pose.position.x; ptr += sizeof(double);
  *((double *)ptr) = msg->pose.pose.position.y; ptr += sizeof(double);
  *((double *)ptr) = msg->pose.pose.position.z; ptr += sizeof(double);
  *((double *)ptr) = msg->pose.pose.orientation.w; ptr += sizeof(double);
  *((double *)ptr) = msg->pose.pose.orientation.x; ptr += sizeof(double);
  *((double *)ptr) = msg->pose.pose.orientation.y; ptr += sizeof(double);
  *((double *)ptr) = msg->pose.pose.orientation.z; ptr += sizeof(double);
  for (size_t j = 0; j < 36; j++) { *((double *)ptr) = msg->pose.covariance[j]; ptr += sizeof(double); }
  *((double *)ptr) = msg->twist.twist.linear.x; ptr += sizeof(double);
  *((double *)ptr) = msg->twist.twist.linear.y; ptr += sizeof(double);
  *((double *)ptr) = msg->twist.twist.linear.z; ptr += sizeof(double);
  *((double *)ptr) = msg->twist.twist.angular.x; ptr += sizeof(double);
  *((double *)ptr) = msg->twist.twist.angular.y; ptr += sizeof(double);
  *((double *)ptr) = msg->twist.twist.angular.z; ptr += sizeof(double);
  for (size_t j = 0; j < 36; j++) { *((double *)ptr) = msg->twist.covariance[j]; ptr += sizeof(double); }
  return ptr - udp_send_buf_;
}

int deserializeOdom(std::shared_ptr<nav_msgs::msg::Odometry> &msg) {
  char *ptr = udp_recv_buf_;
  ptr += sizeof(MESSAGE_TYPE);
  size_t len = *((size_t *)ptr); ptr += sizeof(size_t);
  msg->child_frame_id.assign((const char *)ptr, len); ptr += len * sizeof(char);
  len = *((size_t *)ptr); ptr += sizeof(size_t);
  msg->header.frame_id.assign((const char *)ptr, len); ptr += len * sizeof(char);
  
  double time_in_seconds = *((double *)ptr);
  msg->header.stamp.sec = static_cast<int32_t>(time_in_seconds);
  msg->header.stamp.nanosec = static_cast<uint32_t>((time_in_seconds - msg->header.stamp.sec) * 1e9);
  ptr += sizeof(double);

  msg->pose.pose.position.x = *((double *)ptr); ptr += sizeof(double);
  msg->pose.pose.position.y = *((double *)ptr); ptr += sizeof(double);
  msg->pose.pose.position.z = *((double *)ptr); ptr += sizeof(double);
  msg->pose.pose.orientation.w = *((double *)ptr); ptr += sizeof(double);
  msg->pose.pose.orientation.x = *((double *)ptr); ptr += sizeof(double);
  msg->pose.pose.orientation.y = *((double *)ptr); ptr += sizeof(double);
  msg->pose.pose.orientation.z = *((double *)ptr); ptr += sizeof(double);
  for (size_t j = 0; j < 36; j++) { msg->pose.covariance[j] = *((double *)ptr); ptr += sizeof(double); }
  msg->twist.twist.linear.x = *((double *)ptr); ptr += sizeof(double);
  msg->twist.twist.linear.y = *((double *)ptr); ptr += sizeof(double);
  msg->twist.twist.linear.z = *((double *)ptr); ptr += sizeof(double);
  msg->twist.twist.angular.x = *((double *)ptr); ptr += sizeof(double);
  msg->twist.twist.angular.y = *((double *)ptr); ptr += sizeof(double);
  msg->twist.twist.angular.z = *((double *)ptr); ptr += sizeof(double);
  for (size_t j = 0; j < 36; j++) { msg->twist.covariance[j] = *((double *)ptr); ptr += sizeof(double); }
  return ptr - udp_recv_buf_;
}

int serializeOneTraj(const std::shared_ptr<const traj_utils::msg::Bspline> &msg) {
  char *ptr = udp_send_buf_;
  *((MESSAGE_TYPE *)ptr) = MESSAGE_TYPE::ONE_TRAJ; ptr += sizeof(MESSAGE_TYPE);
  *((int32_t *)ptr) = msg->drone_id; ptr += sizeof(int32_t);
  *((int32_t *)ptr) = msg->order; ptr += sizeof(int32_t);
  *((double *)ptr) = msg->start_time.sec + msg->start_time.nanosec / 1e9; ptr += sizeof(double);
  *((int64_t *)ptr) = msg->traj_id; ptr += sizeof(int64_t);
  *((double *)ptr) = msg->yaw_dt; ptr += sizeof(double);

  *((size_t *)ptr) = msg->knots.size(); ptr += sizeof(size_t);
  for (size_t j = 0; j < msg->knots.size(); j++) { *((double *)ptr) = msg->knots[j]; ptr += sizeof(double); }
  *((size_t *)ptr) = msg->pos_pts.size(); ptr += sizeof(size_t);
  for (size_t j = 0; j < msg->pos_pts.size(); j++) {
    *((double *)ptr) = msg->pos_pts[j].x; ptr += sizeof(double);
    *((double *)ptr) = msg->pos_pts[j].y; ptr += sizeof(double);
    *((double *)ptr) = msg->pos_pts[j].z; ptr += sizeof(double);
  }
  *((size_t *)ptr) = msg->yaw_pts.size(); ptr += sizeof(size_t);
  for (size_t j = 0; j < msg->yaw_pts.size(); j++) { *((double *)ptr) = msg->yaw_pts[j]; ptr += sizeof(double); }
  return ptr - udp_send_buf_;
}

int deserializeOneTraj(std::shared_ptr<traj_utils::msg::Bspline> &msg) {
  char *ptr = udp_recv_buf_;
  ptr += sizeof(MESSAGE_TYPE);
  msg->drone_id = *((int32_t *)ptr); ptr += sizeof(int32_t);
  msg->order = *((int32_t *)ptr); ptr += sizeof(int32_t);
  double time_in_seconds = *((double *)ptr);
  msg->start_time.sec = static_cast<int32_t>(time_in_seconds);
  msg->start_time.nanosec = static_cast<uint32_t>((time_in_seconds - msg->start_time.sec) * 1e9);
  ptr += sizeof(double);
  msg->traj_id = *((int64_t *)ptr); ptr += sizeof(int64_t);
  msg->yaw_dt = *((double *)ptr); ptr += sizeof(double);

  msg->knots.resize(*((size_t *)ptr)); ptr += sizeof(size_t);
  for (size_t j = 0; j < msg->knots.size(); j++) { msg->knots[j] = *((double *)ptr); ptr += sizeof(double); }
  msg->pos_pts.resize(*((size_t *)ptr)); ptr += sizeof(size_t);
  for (size_t j = 0; j < msg->pos_pts.size(); j++) {
    msg->pos_pts[j].x = *((double *)ptr); ptr += sizeof(double);
    msg->pos_pts[j].y = *((double *)ptr); ptr += sizeof(double);
    msg->pos_pts[j].z = *((double *)ptr); ptr += sizeof(double);
  }
  msg->yaw_pts.resize(*((size_t *)ptr)); ptr += sizeof(size_t);
  for (size_t j = 0; j < msg->yaw_pts.size(); j++) { msg->yaw_pts[j] = *((double *)ptr); ptr += sizeof(double); }
  return ptr - udp_recv_buf_;
}

int serializeStop(const std::shared_ptr<const std_msgs::msg::Empty> &msg) {
  char *ptr = udp_send_buf_;
  *((MESSAGE_TYPE *)ptr) = MESSAGE_TYPE::STOP; ptr += sizeof(MESSAGE_TYPE);
  return ptr - udp_send_buf_;
}

int deserializeStop(std::shared_ptr<std_msgs::msg::Empty> &msg) {
  char *ptr = udp_recv_buf_;
  return ptr - udp_recv_buf_;
}
 
int serializeTaskPayload(const std::shared_ptr<const cbba_interfaces::msg::Task> &msg ) {
    char *ptr = udp_send_buf_;
    unsigned long total_len = sizeof(MESSAGE_TYPE) + 
                              5 * sizeof(int32_t) + 
                              3 * sizeof(double) + 
                              3 * sizeof(size_t) + 
                              msg->task_pre.size() * sizeof(int32_t) +
                              msg->task_after.size() * sizeof(int32_t) +
                              msg->pos.size() * sizeof(double);

  
    if (total_len > BUF_LEN) { return -1; }
 
    *((MESSAGE_TYPE *)ptr) = MESSAGE_TYPE::TASK; 
    ptr += sizeof(MESSAGE_TYPE);
 
    *((int32_t *)ptr) = msg->id;             ptr += sizeof(int32_t);
    *((int32_t *)ptr) = msg->area_type;      ptr += sizeof(int32_t);
    *((int32_t *)ptr) = msg->uav_type;       ptr += sizeof(int32_t);
    *((int32_t *)ptr) = msg->load_type;      ptr += sizeof(int32_t);
    *((int32_t *)ptr) = msg->temporal_type;  ptr += sizeof(int32_t);
 
    size_t len = msg->task_pre.size();
    *((size_t *)ptr) = len;                  ptr += sizeof(size_t);
    if (len > 0) {
 
        memcpy((void *)ptr, (void *)msg->task_pre.data(), len * sizeof(int32_t));
        ptr += len * sizeof(int32_t);
    }
 
    len = msg->task_after.size();
    *((size_t *)ptr) = len;                  ptr += sizeof(size_t);
    if (len > 0) {
        memcpy((void *)ptr, (void *)msg->task_after.data(), len * sizeof(int32_t));
        ptr += len * sizeof(int32_t);
    }
 
    len = msg->pos.size();
    *((size_t *)ptr) = len;                  ptr += sizeof(size_t);
    if (len > 0) {
        memcpy((void *)ptr, (void *)msg->pos.data(), len * sizeof(double));
        ptr += len * sizeof(double);
    }
 
    *((double *)ptr) = msg->reward;          ptr += sizeof(double);
    *((double *)ptr) = msg->duration;        ptr += sizeof(double);
    *((double *)ptr) = msg->start_deadline;  ptr += sizeof(double);
    return ptr - udp_send_buf_;
}

int deserializeTaskPayload(std::shared_ptr<cbba_interfaces::msg::Task> &msg ) {
  char *ptr = udp_recv_buf_;
   
  ptr += sizeof(MESSAGE_TYPE);
 
  msg->id = *((int32_t *)ptr); ptr += sizeof(int32_t);
  msg->area_type = *((int32_t *)ptr); ptr += sizeof(int32_t);
  msg->uav_type = *((int32_t *)ptr); ptr += sizeof(int32_t);
  msg->load_type = *((int32_t *)ptr); ptr += sizeof(int32_t);
  msg->temporal_type = *((int32_t *)ptr); ptr += sizeof(int32_t);
 
  msg->task_pre.resize(*((size_t *)ptr)); ptr += sizeof(size_t);
  for (size_t j = 0; j < msg->task_pre.size(); j++) { 
    msg->task_pre[j] = *((int32_t *)ptr); 
    ptr += sizeof(int32_t); 
  }
 
  msg->task_after.resize(*((size_t *)ptr)); ptr += sizeof(size_t);
  for (size_t j = 0; j < msg->task_after.size(); j++) { 
    msg->task_after[j] = *((int32_t *)ptr); 
    ptr += sizeof(int32_t); 
  }
 
  msg->pos.resize(*((size_t *)ptr)); ptr += sizeof(size_t);
  for (size_t j = 0; j < msg->pos.size(); j++) { 
    msg->pos[j] = *((double *)ptr); 
    ptr += sizeof(double); 
  }
 
  msg->reward = *((double *)ptr); ptr += sizeof(double);
  msg->duration = *((double *)ptr); ptr += sizeof(double);
  msg->start_deadline = *((double *)ptr); ptr += sizeof(double);
  return ptr - udp_recv_buf_;
}
 
int serializeCPPStatePayload(const std::shared_ptr<const cbba_interfaces::msg::CPPState> &msg) {
  char *ptr = udp_send_buf_;
  // 1. int32 和 float64 标量
  *((int32_t *)ptr) = msg->agent_id;  ptr += sizeof(int32_t);
  *((double *)ptr) = msg->weight;     ptr += sizeof(double);

  // 2. float64[] 动态数组 (seed_position)
  size_t len = msg->seed_position.size();
  *((size_t *)ptr) = len;              ptr += sizeof(size_t);
  if (len > 0) { 
    memcpy((void *)ptr, (void *)msg->seed_position.data(), len * sizeof(double)); 
    ptr += len * sizeof(double); 
  }

  // 3. bool 标量 (严格转换为 uint8_t 保证跨平台一致性)
  *((uint8_t *)ptr) = msg->is_satisfied ? 1 : 0; 
  ptr += sizeof(uint8_t);

  return ptr - udp_send_buf_;
}
 
int deserializeCPPStatePayload(std::shared_ptr<cbba_interfaces::msg::CPPState> &msg) {
  char *ptr = udp_recv_buf_;
  // 1. int32 和 float64 标量
  msg->agent_id = *((int32_t *)ptr);  ptr += sizeof(int32_t);
  msg->weight = *((double *)ptr);     ptr += sizeof(double);

  // 2. float64[] 动态数组 (seed_position)
  size_t len = *((size_t *)ptr);       ptr += sizeof(size_t);
  msg->seed_position.resize(len);
  for (size_t j = 0; j < len; j++) { 
    msg->seed_position[j] = *((double *)ptr); 
    ptr += sizeof(double); 
  }

  // 3. bool 标量 (从 uint8_t 还原)
  msg->is_satisfied = (*((uint8_t *)ptr) != 0); 
  ptr += sizeof(uint8_t);

  return ptr - udp_recv_buf_;
}
 
void serializeCBBATaskBidPayload(const cbba_interfaces::msg::CBBATaskBid &bid, char *&ptr) {
  // 1. 标量: task_id
  *((int32_t *)ptr) = bid.task_id; ptr += sizeof(int32_t);

  // 2. 动态数组: zj (int32[])
  size_t len = bid.zj.size();
  *((size_t *)ptr) = len; ptr += sizeof(size_t);
  if (len > 0) { memcpy((void *)ptr, (void *)bid.zj.data(), len * sizeof(int32_t)); ptr += len * sizeof(int32_t); }

  // 3. 动态数组: yj (float64[])
  len = bid.yj.size();
  *((size_t *)ptr) = len; ptr += sizeof(size_t);
  if (len > 0) { memcpy((void *)ptr, (void *)bid.yj.data(), len * sizeof(double)); ptr += len * sizeof(double); }

  // 4. 动态数组: dtj (float64[])
  len = bid.dtj.size();
  *((size_t *)ptr) = len; ptr += sizeof(size_t);
  if (len > 0) { memcpy((void *)ptr, (void *)bid.dtj.data(), len * sizeof(double)); ptr += len * sizeof(double); }
}

void deserializeCBBATaskBidPayload(cbba_interfaces::msg::CBBATaskBid &bid, char *&ptr) {
  bid.task_id = *((int32_t *)ptr); ptr += sizeof(int32_t);

  size_t len = *((size_t *)ptr); ptr += sizeof(size_t);
  bid.zj.resize(len);
  for (size_t j = 0; j < len; j++) { bid.zj[j] = *((int32_t *)ptr); ptr += sizeof(int32_t); }

  len = *((size_t *)ptr); ptr += sizeof(size_t);
  bid.yj.resize(len);
  for (size_t j = 0; j < len; j++) { bid.yj[j] = *((double *)ptr); ptr += sizeof(double); }

  len = *((size_t *)ptr); ptr += sizeof(size_t);
  bid.dtj.resize(len);
  for (size_t j = 0; j < len; j++) { bid.dtj[j] = *((double *)ptr); ptr += sizeof(double); }
}

void serializeCBBATimeStampPayload(const cbba_interfaces::msg::CBBATimeStamp &ts, char *&ptr) {
  *((int32_t *)ptr) = ts.agent_id; ptr += sizeof(int32_t);
  *((double *)ptr) = ts.timestamp; ptr += sizeof(double);
}

void deserializeCBBATimeStampPayload(cbba_interfaces::msg::CBBATimeStamp &ts, char *&ptr) {
  ts.agent_id = *((int32_t *)ptr); ptr += sizeof(int32_t);
  ts.timestamp = *((double *)ptr); ptr += sizeof(double);
}

int serializeCBBAAgentStatus(const std::shared_ptr<const cbba_interfaces::msg::CBBAState> &msg) {
  char *ptr = udp_send_buf_;

  // 1. 写入消息类型 (假设枚举名为 CBBA_AGENT_STATUS)
  *((MESSAGE_TYPE *)ptr) = MESSAGE_TYPE::CBBA_STATE; 
  ptr += sizeof(MESSAGE_TYPE);

  // 2. 写入自身标量
  *((int32_t *)ptr) = msg->agent_id; ptr += sizeof(int32_t);
  *((double *)ptr) = msg->timestamp; ptr += sizeof(double);
  
  // 3. 写入 bool (安全转换为 uint8_t)
  *((uint8_t *)ptr) = msg->is_converged ? 1 : 0; 
  ptr += sizeof(uint8_t);

  // 4. 处理嵌套的 task_bid_list 数组
  size_t bid_len = msg->task_bid_list.size();
  *((size_t *)ptr) = bid_len; ptr += sizeof(size_t);
  for (size_t i = 0; i < bid_len; ++i) {
    serializeCBBATaskBidPayload(msg->task_bid_list[i], ptr);
  }

  // 5. 处理嵌套的 uav_timestamp_list 数组
  size_t ts_len = msg->uav_timestamp_list.size();
  *((size_t *)ptr) = ts_len; ptr += sizeof(size_t);
  for (size_t i = 0; i < ts_len; ++i) {
    serializeCBBATimeStampPayload(msg->uav_timestamp_list[i], ptr);
  }

  return ptr - udp_send_buf_;
}

int deserializeCBBAAgentStatus(std::shared_ptr<cbba_interfaces::msg::CBBAState> &msg) {
  char *ptr = udp_recv_buf_;
  
  ptr += sizeof(MESSAGE_TYPE);
  
  msg->agent_id = *((int32_t *)ptr); ptr += sizeof(int32_t);
  msg->timestamp = *((double *)ptr); ptr += sizeof(double);
  
  msg->is_converged = (*((uint8_t *)ptr) != 0); 
  ptr += sizeof(uint8_t);

  // 3. 解析嵌套的 task_bid_list 数组
  size_t bid_len = *((size_t *)ptr); ptr += sizeof(size_t);
  msg->task_bid_list.resize(bid_len);
  for (size_t i = 0; i < bid_len; ++i) {
    deserializeCBBATaskBidPayload(msg->task_bid_list[i], ptr);
  }

  // 4. 解析嵌套的 uav_timestamp_list 数组
  size_t ts_len = *((size_t *)ptr); ptr += sizeof(size_t);
  msg->uav_timestamp_list.resize(ts_len);
  for (size_t i = 0; i < ts_len; ++i) {
    deserializeCBBATimeStampPayload(msg->uav_timestamp_list[i], ptr);
  }

  return ptr - udp_recv_buf_;
}

// ==========================================================
// ZMQ 发送逻辑 (取代原有的 send 和 sendto)
// ==========================================================

void multitraj_sub_cb(const std::shared_ptr<const traj_utils::msg::MultiBsplines> &msg) {
  int len = serializeMultiBsplines(msg);
  if (len > 0) {
    zmq::message_t z_msg(send_buf_, len);
    pub_sock_->send(z_msg, zmq::send_flags::none);
  }
}

void odom_sub_cb(const std::shared_ptr<const nav_msgs::msg::Odometry> &msg) {
  static rclcpp::Time t_last;
  rclcpp::Time t_now = rclcpp::Clock().now();
  if ((t_now - t_last).seconds() * odom_broadcast_freq_ < 1.0) {
    return;
  }
  t_last = t_now;

  auto mutable_msg = std::make_shared<nav_msgs::msg::Odometry>(*msg);
  mutable_msg->child_frame_id = "drone_" + std::to_string(drone_id_);

  int len = serializeOdom(mutable_msg);
  if (len > 0) {
    zmq::message_t z_msg(udp_send_buf_, len);
    pub_sock_->send(z_msg, zmq::send_flags::none);
  }
}

void emergency_stop_sub_cb(const std::shared_ptr<const std_msgs::msg::Empty> &msg) {
  int len = serializeStop(msg);
  if (len > 0) {
    zmq::message_t z_msg(udp_send_buf_, len);
    pub_sock_->send(z_msg, zmq::send_flags::none);
  }
}

void one_traj_sub_cb(const std::shared_ptr<const traj_utils::msg::Bspline> &msg) {
  int len = serializeOneTraj(msg);
  if (len > 0) {
    zmq::message_t z_msg(udp_send_buf_, len);
    pub_sock_->send(z_msg, zmq::send_flags::none);
  }
}

void task_sub_cb(const std::shared_ptr<const cbba_interfaces::msg::Task> &msg) {
  int len = serializeTaskPayload(msg);
  if (len > 0) {
    zmq::message_t z_msg(udp_send_buf_, len);
    pub_sock_->send(z_msg, zmq::send_flags::none);
  }
}
 
void CPPS_sub_cb(const std::shared_ptr<const cbba_interfaces::msg::CPPState> &msg) {
  int len = serializeCPPStatePayload(msg);
  if (len > 0) {
    zmq::message_t z_msg(udp_send_buf_, len);
    pub_sock_->send(z_msg, zmq::send_flags::none);
  }
}

void CBBA_sub_cb(const std::shared_ptr<const cbba_interfaces::msg::CBBAState> &msg) {
  int len = serializeCBBAAgentStatus(msg);
  if (len > 0) {
    zmq::message_t z_msg(udp_send_buf_, len);
    pub_sock_->send(z_msg, zmq::send_flags::none);
  }
}
// ==========================================================
// 统一的 ZMQ 接收线程 (取代原有的 TCP 和 UDP 接收线程)
// ==========================================================

void zmq_recv_thread() {
  while (rclcpp::ok()) {
    zmq::message_t recv_msg;
    // 阻塞接收
    auto res = sub_sock_->recv(recv_msg, zmq::recv_flags::none);
    if (!res) continue;

    // 解析消息头类型
    char *ptr = (char *)recv_msg.data();
    MESSAGE_TYPE type = *((MESSAGE_TYPE *)ptr);

    // 根据不同类型，拷贝进相应的全局 buffer 进行反序列化
    switch (type) {
      case MESSAGE_TYPE::MULTI_TRAJ: {
        memcpy(recv_buf_, recv_msg.data(), recv_msg.size());
        if (recv_msg.size() == deserializeMultiBsplines(bsplines_msg_)) {
          swarm_trajs_pub_->publish(*bsplines_msg_);
        }
        break;
      }
      case MESSAGE_TYPE::ODOM: {
        memcpy(udp_recv_buf_, recv_msg.data(), recv_msg.size());
        if (recv_msg.size() == deserializeOdom(odom_msg_)) {
          // 防止自身发出的里程计再被订阅
          if (odom_msg_->child_frame_id != "drone_" + std::to_string(drone_id_)) {
            other_odoms_pub_->publish(*odom_msg_);
          }
        }
        break;
      }
      case MESSAGE_TYPE::ONE_TRAJ: {
        memcpy(udp_recv_buf_, recv_msg.data(), recv_msg.size());
        if (recv_msg.size() == deserializeOneTraj(bspline_msg_)) {
          one_traj_pub_->publish(*bspline_msg_);
        }
        break;
      }
      case MESSAGE_TYPE::STOP: {
        memcpy(udp_recv_buf_, recv_msg.data(), recv_msg.size());
        if (recv_msg.size() == deserializeStop(stop_msg_)) {
          emergency_stop_pub_->publish(*stop_msg_);
        }
        break;
      }
      case MESSAGE_TYPE::TASK: {
        memcpy(udp_recv_buf_, recv_msg.data(), recv_msg.size());
        if (recv_msg.size() == deserializeTaskPayload(task_msg_)) {
          other_task_pub_->publish(*task_msg_);
        }
        break;
      }
      case MESSAGE_TYPE::CBBA_STATE: {
        memcpy(udp_recv_buf_, recv_msg.data(), recv_msg.size());
        if (recv_msg.size() == deserializeCBBAAgentStatus(CBBA_State_msg_)) {
          other_CBBA_pub_->publish(*CBBA_State_msg_);
        }
        break;
      }
      case MESSAGE_TYPE::CPPS_STATE: {
        memcpy(udp_recv_buf_, recv_msg.data(), recv_msg.size());
        if (recv_msg.size() == deserializeCPPStatePayload(CPPS_State_msg_)) {
          other_CPPS_pub_->publish(*CPPS_State_msg_);
        }
        break;
      }
      default:
        break;
    }
  }
}

int main(int argc, char *argv[]) {
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("rosmsg_zmq_bridge");

  // 注意：此处参数更改为 PGM 组播专用格式
  // epgm://网卡名;组播IP:端口
  node->declare_parameter("multicast_address", string("epgm://wlan0;239.192.1.1:8080"));
  node->declare_parameter("drone_id", -1);
  node->declare_parameter("odom_max_freq", 1000.0);
  node->declare_parameter("total_drones", 1);
  node->declare_parameter("group_ip", std::string("239.192.1.1"));
  node->declare_parameter("net_interface", std::string("wlan0"));
  node->declare_parameter("send_port", 6000);
 
  std::string group_ip, net_interface;
  int send_port, total_drones;
 
  node->get_parameter("multicast_address", multicast_address_);
  node->get_parameter("drone_id", drone_id_);
  node->get_parameter("odom_max_freq", odom_broadcast_freq_);
  node->get_parameter("total_drones", total_drones);
  node->get_parameter("group_ip", group_ip);
  node->get_parameter("net_interface", net_interface);
  node->get_parameter("send_port", send_port);
  

  if (drone_id_ == -1) {
    RCLCPP_ERROR(node->get_logger(), "Wrong drone_id!");
    exit(EXIT_FAILURE);
  }
  int base_port = send_port - drone_id_;  // 例如 drone_id=1, send_port=6001 → base_port=6000
  RCLCPP_INFO(node->get_logger(), "Base port = %d, total drones = %d", base_port, total_drones);

  bsplines_msg_.reset(new traj_utils::msg::MultiBsplines);
  odom_msg_.reset(new nav_msgs::msg::Odometry);
  stop_msg_.reset(new std_msgs::msg::Empty);
  bspline_msg_.reset(new traj_utils::msg::Bspline);
  task_msg_.reset(new cbba_interfaces::msg::Task);
  CPPS_State_msg_.reset(new cbba_interfaces::msg::CPPState);
  CBBA_State_msg_.reset(new cbba_interfaces::msg::CBBAState);
  
  // 初始化 ZMQ Sockets
  pub_sock_ = std::make_unique<zmq::socket_t>(zmq_ctx_, zmq::socket_type::pub);
  sub_sock_ = std::make_unique<zmq::socket_t>(zmq_ctx_, zmq::socket_type::sub);

  // 针对 PGM 必须设置的参数（例如发送率限制，ZMQ PGM 默认要求配置）
  int rate = 100000; // 限制为 100 Mbps，你可以根据硬件能力调整
  pub_sock_->set(zmq::sockopt::rate, rate);
  sub_sock_->set(zmq::sockopt::rate, rate);
  for (int i = 0; i < total_drones; ++i) {
    if (i == drone_id_) continue;  // 不连接自己的端口
    int other_port = base_port + i;
    std::string sub_addr = "epgm://" + net_interface + ";" + group_ip + ":" + std::to_string(other_port);
    try {
      sub_sock_->connect(sub_addr);
      RCLCPP_INFO(node->get_logger(), "SUB connected to %s", sub_addr.c_str());
    } catch (const zmq::error_t& e) {
      RCLCPP_ERROR(node->get_logger(), "SUB connect to %s failed: %s", sub_addr.c_str(), e.what());
      // 可以选择继续，跳过故障端口
    }
  }
 

  // ROS 话题订阅与发布配置
  string sub_traj_topic_name = string("/drone_") + std::to_string(drone_id_) + string("_planning/swarm_trajs");
  swarm_trajs_sub_ = node->create_subscription<traj_utils::msg::MultiBsplines>(
      sub_traj_topic_name.c_str(), 10, multitraj_sub_cb);

 
  string pub_traj_topic_name = string("/drone_") + std::to_string(drone_id_ - 1) + string("_planning/swarm_trajs");
  swarm_trajs_pub_ = node->create_publisher<traj_utils::msg::MultiBsplines>(pub_traj_topic_name.c_str(), 10);
  
  string pub_task_topic_name = string("/drone_") + std::to_string(drone_id_ - 1) + string("_planning/swarm_tasks");
  my_task_sub_ = node->create_subscription<cbba_interfaces::msg::Task>("my_task", 10, task_sub_cb);
  other_task_pub_= node->create_publisher<cbba_interfaces::msg::Task>(pub_task_topic_name.c_str(), 10);

  string pub_CPPS_topic_name = string("/drone_") + std::to_string(drone_id_ - 1) + string("_planning/swarm_CPPS");
  my_CPPS_sub_ = node->create_subscription<cbba_interfaces::msg::CPPState>("my_task", 10, CPPS_sub_cb);
  other_CPPS_pub_= node->create_publisher<cbba_interfaces::msg::CPPState>(pub_CPPS_topic_name.c_str(), 10);

  string pub_CBBA_topic_name = string("/drone_") + std::to_string(drone_id_ - 1) + string("_planning/swarm_CBBA");
  my_CBBA_sub_ = node->create_subscription<cbba_interfaces::msg::CBBAState>("my_task", 10, CBBA_sub_cb);
  other_CBBA_pub_= node->create_publisher<cbba_interfaces::msg::CBBAState>(pub_CBBA_topic_name.c_str(), 10);

  other_odoms_sub_ = node->create_subscription<nav_msgs::msg::Odometry>(
      "my_odom", 10, odom_sub_cb);
  other_odoms_pub_ = node->create_publisher<nav_msgs::msg::Odometry>(
      "/others_odom", 10);


  // emergency_stop_sub_ = node->create_subscription<std_msgs::msg::Empty>("emergency_stop_broadcast", 10, emergency_stop_sub_cb);
  // emergency_stop_pub_ = node->create_publisher<std_msgs::msg::Empty>("emergency_stop_recv", 10);

  one_traj_sub_ = node->create_subscription<traj_utils::msg::Bspline>(
      "/broadcast_bspline", 100, one_traj_sub_cb);
  one_traj_pub_ = node->create_publisher<traj_utils::msg::Bspline>(
      "/broadcast_bspline2", 100);


  // 启动统一的 ZMQ 接收子线程
  boost::thread zmq_thd(zmq_recv_thread);
  zmq_thd.detach();

  cout << "[rosmsg_zmq_bridge] start running with ZMQ PGM Multicast" << endl;

  rclcpp::spin(node);

  // 释放资源
  pub_sock_->close();
  sub_sock_->close();
  zmq_ctx_.close();
  rclcpp::shutdown();
  return 0;
}