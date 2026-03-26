// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cbba_interfaces:msg/CBBATaskBid.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__BUILDER_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cbba_interfaces/msg/detail/cbba_task_bid__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cbba_interfaces
{

namespace msg
{

namespace builder
{

class Init_CBBATaskBid_dtj
{
public:
  explicit Init_CBBATaskBid_dtj(::cbba_interfaces::msg::CBBATaskBid & msg)
  : msg_(msg)
  {}
  ::cbba_interfaces::msg::CBBATaskBid dtj(::cbba_interfaces::msg::CBBATaskBid::_dtj_type arg)
  {
    msg_.dtj = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBATaskBid msg_;
};

class Init_CBBATaskBid_yj
{
public:
  explicit Init_CBBATaskBid_yj(::cbba_interfaces::msg::CBBATaskBid & msg)
  : msg_(msg)
  {}
  Init_CBBATaskBid_dtj yj(::cbba_interfaces::msg::CBBATaskBid::_yj_type arg)
  {
    msg_.yj = std::move(arg);
    return Init_CBBATaskBid_dtj(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBATaskBid msg_;
};

class Init_CBBATaskBid_zj
{
public:
  explicit Init_CBBATaskBid_zj(::cbba_interfaces::msg::CBBATaskBid & msg)
  : msg_(msg)
  {}
  Init_CBBATaskBid_yj zj(::cbba_interfaces::msg::CBBATaskBid::_zj_type arg)
  {
    msg_.zj = std::move(arg);
    return Init_CBBATaskBid_yj(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBATaskBid msg_;
};

class Init_CBBATaskBid_task_id
{
public:
  Init_CBBATaskBid_task_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_CBBATaskBid_zj task_id(::cbba_interfaces::msg::CBBATaskBid::_task_id_type arg)
  {
    msg_.task_id = std::move(arg);
    return Init_CBBATaskBid_zj(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBATaskBid msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cbba_interfaces::msg::CBBATaskBid>()
{
  return cbba_interfaces::msg::builder::Init_CBBATaskBid_task_id();
}

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__BUILDER_HPP_
