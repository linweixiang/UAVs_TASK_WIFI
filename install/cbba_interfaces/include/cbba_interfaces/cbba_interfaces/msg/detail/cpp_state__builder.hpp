// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cbba_interfaces:msg/CPPState.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__BUILDER_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cbba_interfaces/msg/detail/cpp_state__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cbba_interfaces
{

namespace msg
{

namespace builder
{

class Init_CPPState_is_satisfied
{
public:
  explicit Init_CPPState_is_satisfied(::cbba_interfaces::msg::CPPState & msg)
  : msg_(msg)
  {}
  ::cbba_interfaces::msg::CPPState is_satisfied(::cbba_interfaces::msg::CPPState::_is_satisfied_type arg)
  {
    msg_.is_satisfied = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cbba_interfaces::msg::CPPState msg_;
};

class Init_CPPState_seed_position
{
public:
  explicit Init_CPPState_seed_position(::cbba_interfaces::msg::CPPState & msg)
  : msg_(msg)
  {}
  Init_CPPState_is_satisfied seed_position(::cbba_interfaces::msg::CPPState::_seed_position_type arg)
  {
    msg_.seed_position = std::move(arg);
    return Init_CPPState_is_satisfied(msg_);
  }

private:
  ::cbba_interfaces::msg::CPPState msg_;
};

class Init_CPPState_weight
{
public:
  explicit Init_CPPState_weight(::cbba_interfaces::msg::CPPState & msg)
  : msg_(msg)
  {}
  Init_CPPState_seed_position weight(::cbba_interfaces::msg::CPPState::_weight_type arg)
  {
    msg_.weight = std::move(arg);
    return Init_CPPState_seed_position(msg_);
  }

private:
  ::cbba_interfaces::msg::CPPState msg_;
};

class Init_CPPState_agent_id
{
public:
  Init_CPPState_agent_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_CPPState_weight agent_id(::cbba_interfaces::msg::CPPState::_agent_id_type arg)
  {
    msg_.agent_id = std::move(arg);
    return Init_CPPState_weight(msg_);
  }

private:
  ::cbba_interfaces::msg::CPPState msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cbba_interfaces::msg::CPPState>()
{
  return cbba_interfaces::msg::builder::Init_CPPState_agent_id();
}

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__BUILDER_HPP_
