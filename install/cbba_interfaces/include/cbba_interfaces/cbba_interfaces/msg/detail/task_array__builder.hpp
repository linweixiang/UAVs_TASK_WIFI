// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cbba_interfaces:msg/TaskArray.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__TASK_ARRAY__BUILDER_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__TASK_ARRAY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cbba_interfaces/msg/detail/task_array__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cbba_interfaces
{

namespace msg
{

namespace builder
{

class Init_TaskArray_tasks
{
public:
  Init_TaskArray_tasks()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::cbba_interfaces::msg::TaskArray tasks(::cbba_interfaces::msg::TaskArray::_tasks_type arg)
  {
    msg_.tasks = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cbba_interfaces::msg::TaskArray msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cbba_interfaces::msg::TaskArray>()
{
  return cbba_interfaces::msg::builder::Init_TaskArray_tasks();
}

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__TASK_ARRAY__BUILDER_HPP_
