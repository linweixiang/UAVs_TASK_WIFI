// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cbba_interfaces:msg/CBBAResult.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_RESULT__BUILDER_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_RESULT__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cbba_interfaces/msg/detail/cbba_result__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cbba_interfaces
{

namespace msg
{

namespace builder
{

class Init_CBBAResult_pi
{
public:
  explicit Init_CBBAResult_pi(::cbba_interfaces::msg::CBBAResult & msg)
  : msg_(msg)
  {}
  ::cbba_interfaces::msg::CBBAResult pi(::cbba_interfaces::msg::CBBAResult::_pi_type arg)
  {
    msg_.pi = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBAResult msg_;
};

class Init_CBBAResult_task_bid_list
{
public:
  explicit Init_CBBAResult_task_bid_list(::cbba_interfaces::msg::CBBAResult & msg)
  : msg_(msg)
  {}
  Init_CBBAResult_pi task_bid_list(::cbba_interfaces::msg::CBBAResult::_task_bid_list_type arg)
  {
    msg_.task_bid_list = std::move(arg);
    return Init_CBBAResult_pi(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBAResult msg_;
};

class Init_CBBAResult_is_converge
{
public:
  explicit Init_CBBAResult_is_converge(::cbba_interfaces::msg::CBBAResult & msg)
  : msg_(msg)
  {}
  Init_CBBAResult_task_bid_list is_converge(::cbba_interfaces::msg::CBBAResult::_is_converge_type arg)
  {
    msg_.is_converge = std::move(arg);
    return Init_CBBAResult_task_bid_list(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBAResult msg_;
};

class Init_CBBAResult_agent_id
{
public:
  Init_CBBAResult_agent_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_CBBAResult_is_converge agent_id(::cbba_interfaces::msg::CBBAResult::_agent_id_type arg)
  {
    msg_.agent_id = std::move(arg);
    return Init_CBBAResult_is_converge(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBAResult msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cbba_interfaces::msg::CBBAResult>()
{
  return cbba_interfaces::msg::builder::Init_CBBAResult_agent_id();
}

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_RESULT__BUILDER_HPP_
