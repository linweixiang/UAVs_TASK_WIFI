// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cbba_interfaces:msg/State.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__STATE__BUILDER_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__STATE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cbba_interfaces/msg/detail/state__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cbba_interfaces
{

namespace msg
{

namespace builder
{

class Init_State_curr_v
{
public:
  explicit Init_State_curr_v(::cbba_interfaces::msg::State & msg)
  : msg_(msg)
  {}
  ::cbba_interfaces::msg::State curr_v(::cbba_interfaces::msg::State::_curr_v_type arg)
  {
    msg_.curr_v = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cbba_interfaces::msg::State msg_;
};

class Init_State_curr_heading
{
public:
  explicit Init_State_curr_heading(::cbba_interfaces::msg::State & msg)
  : msg_(msg)
  {}
  Init_State_curr_v curr_heading(::cbba_interfaces::msg::State::_curr_heading_type arg)
  {
    msg_.curr_heading = std::move(arg);
    return Init_State_curr_v(msg_);
  }

private:
  ::cbba_interfaces::msg::State msg_;
};

class Init_State_curr_y
{
public:
  explicit Init_State_curr_y(::cbba_interfaces::msg::State & msg)
  : msg_(msg)
  {}
  Init_State_curr_heading curr_y(::cbba_interfaces::msg::State::_curr_y_type arg)
  {
    msg_.curr_y = std::move(arg);
    return Init_State_curr_heading(msg_);
  }

private:
  ::cbba_interfaces::msg::State msg_;
};

class Init_State_curr_x
{
public:
  explicit Init_State_curr_x(::cbba_interfaces::msg::State & msg)
  : msg_(msg)
  {}
  Init_State_curr_y curr_x(::cbba_interfaces::msg::State::_curr_x_type arg)
  {
    msg_.curr_x = std::move(arg);
    return Init_State_curr_y(msg_);
  }

private:
  ::cbba_interfaces::msg::State msg_;
};

class Init_State_uav_id
{
public:
  explicit Init_State_uav_id(::cbba_interfaces::msg::State & msg)
  : msg_(msg)
  {}
  Init_State_curr_x uav_id(::cbba_interfaces::msg::State::_uav_id_type arg)
  {
    msg_.uav_id = std::move(arg);
    return Init_State_curr_x(msg_);
  }

private:
  ::cbba_interfaces::msg::State msg_;
};

class Init_State_header
{
public:
  Init_State_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_State_uav_id header(::cbba_interfaces::msg::State::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_State_uav_id(msg_);
  }

private:
  ::cbba_interfaces::msg::State msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cbba_interfaces::msg::State>()
{
  return cbba_interfaces::msg::builder::Init_State_header();
}

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__STATE__BUILDER_HPP_
