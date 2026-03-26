// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cbba_interfaces:msg/CBBAStateArray.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__BUILDER_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cbba_interfaces/msg/detail/cbba_state_array__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cbba_interfaces
{

namespace msg
{

namespace builder
{

class Init_CBBAStateArray_cbba_states
{
public:
  Init_CBBAStateArray_cbba_states()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::cbba_interfaces::msg::CBBAStateArray cbba_states(::cbba_interfaces::msg::CBBAStateArray::_cbba_states_type arg)
  {
    msg_.cbba_states = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cbba_interfaces::msg::CBBAStateArray msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cbba_interfaces::msg::CBBAStateArray>()
{
  return cbba_interfaces::msg::builder::Init_CBBAStateArray_cbba_states();
}

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__BUILDER_HPP_
