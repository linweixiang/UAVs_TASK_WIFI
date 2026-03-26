// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cbba_interfaces:msg/CBBATimeStamp.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_TIME_STAMP__BUILDER_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_TIME_STAMP__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cbba_interfaces/msg/detail/cbba_time_stamp__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cbba_interfaces
{

namespace msg
{

namespace builder
{

class Init_CBBATimeStamp_timestamp
{
public:
  explicit Init_CBBATimeStamp_timestamp(::cbba_interfaces::msg::CBBATimeStamp & msg)
  : msg_(msg)
  {}
  ::cbba_interfaces::msg::CBBATimeStamp timestamp(::cbba_interfaces::msg::CBBATimeStamp::_timestamp_type arg)
  {
    msg_.timestamp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBATimeStamp msg_;
};

class Init_CBBATimeStamp_agent_id
{
public:
  Init_CBBATimeStamp_agent_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_CBBATimeStamp_timestamp agent_id(::cbba_interfaces::msg::CBBATimeStamp::_agent_id_type arg)
  {
    msg_.agent_id = std::move(arg);
    return Init_CBBATimeStamp_timestamp(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBATimeStamp msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cbba_interfaces::msg::CBBATimeStamp>()
{
  return cbba_interfaces::msg::builder::Init_CBBATimeStamp_agent_id();
}

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_TIME_STAMP__BUILDER_HPP_
