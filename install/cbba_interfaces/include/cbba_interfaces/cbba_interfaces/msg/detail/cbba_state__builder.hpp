// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cbba_interfaces:msg/CBBAState.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__BUILDER_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cbba_interfaces/msg/detail/cbba_state__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cbba_interfaces
{

namespace msg
{

namespace builder
{

class Init_CBBAState_uav_timestamp_list
{
public:
  explicit Init_CBBAState_uav_timestamp_list(::cbba_interfaces::msg::CBBAState & msg)
  : msg_(msg)
  {}
  ::cbba_interfaces::msg::CBBAState uav_timestamp_list(::cbba_interfaces::msg::CBBAState::_uav_timestamp_list_type arg)
  {
    msg_.uav_timestamp_list = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBAState msg_;
};

class Init_CBBAState_task_bid_list
{
public:
  explicit Init_CBBAState_task_bid_list(::cbba_interfaces::msg::CBBAState & msg)
  : msg_(msg)
  {}
  Init_CBBAState_uav_timestamp_list task_bid_list(::cbba_interfaces::msg::CBBAState::_task_bid_list_type arg)
  {
    msg_.task_bid_list = std::move(arg);
    return Init_CBBAState_uav_timestamp_list(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBAState msg_;
};

class Init_CBBAState_is_converged
{
public:
  explicit Init_CBBAState_is_converged(::cbba_interfaces::msg::CBBAState & msg)
  : msg_(msg)
  {}
  Init_CBBAState_task_bid_list is_converged(::cbba_interfaces::msg::CBBAState::_is_converged_type arg)
  {
    msg_.is_converged = std::move(arg);
    return Init_CBBAState_task_bid_list(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBAState msg_;
};

class Init_CBBAState_timestamp
{
public:
  explicit Init_CBBAState_timestamp(::cbba_interfaces::msg::CBBAState & msg)
  : msg_(msg)
  {}
  Init_CBBAState_is_converged timestamp(::cbba_interfaces::msg::CBBAState::_timestamp_type arg)
  {
    msg_.timestamp = std::move(arg);
    return Init_CBBAState_is_converged(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBAState msg_;
};

class Init_CBBAState_agent_id
{
public:
  Init_CBBAState_agent_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_CBBAState_timestamp agent_id(::cbba_interfaces::msg::CBBAState::_agent_id_type arg)
  {
    msg_.agent_id = std::move(arg);
    return Init_CBBAState_timestamp(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBAState msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cbba_interfaces::msg::CBBAState>()
{
  return cbba_interfaces::msg::builder::Init_CBBAState_agent_id();
}

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__BUILDER_HPP_
