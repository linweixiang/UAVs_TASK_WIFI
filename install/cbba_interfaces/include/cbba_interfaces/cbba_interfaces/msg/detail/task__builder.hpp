// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cbba_interfaces:msg/Task.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__TASK__BUILDER_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__TASK__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cbba_interfaces/msg/detail/task__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cbba_interfaces
{

namespace msg
{

namespace builder
{

class Init_Task_start_deadline
{
public:
  explicit Init_Task_start_deadline(::cbba_interfaces::msg::Task & msg)
  : msg_(msg)
  {}
  ::cbba_interfaces::msg::Task start_deadline(::cbba_interfaces::msg::Task::_start_deadline_type arg)
  {
    msg_.start_deadline = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cbba_interfaces::msg::Task msg_;
};

class Init_Task_duration
{
public:
  explicit Init_Task_duration(::cbba_interfaces::msg::Task & msg)
  : msg_(msg)
  {}
  Init_Task_start_deadline duration(::cbba_interfaces::msg::Task::_duration_type arg)
  {
    msg_.duration = std::move(arg);
    return Init_Task_start_deadline(msg_);
  }

private:
  ::cbba_interfaces::msg::Task msg_;
};

class Init_Task_reward
{
public:
  explicit Init_Task_reward(::cbba_interfaces::msg::Task & msg)
  : msg_(msg)
  {}
  Init_Task_duration reward(::cbba_interfaces::msg::Task::_reward_type arg)
  {
    msg_.reward = std::move(arg);
    return Init_Task_duration(msg_);
  }

private:
  ::cbba_interfaces::msg::Task msg_;
};

class Init_Task_pos
{
public:
  explicit Init_Task_pos(::cbba_interfaces::msg::Task & msg)
  : msg_(msg)
  {}
  Init_Task_reward pos(::cbba_interfaces::msg::Task::_pos_type arg)
  {
    msg_.pos = std::move(arg);
    return Init_Task_reward(msg_);
  }

private:
  ::cbba_interfaces::msg::Task msg_;
};

class Init_Task_task_after
{
public:
  explicit Init_Task_task_after(::cbba_interfaces::msg::Task & msg)
  : msg_(msg)
  {}
  Init_Task_pos task_after(::cbba_interfaces::msg::Task::_task_after_type arg)
  {
    msg_.task_after = std::move(arg);
    return Init_Task_pos(msg_);
  }

private:
  ::cbba_interfaces::msg::Task msg_;
};

class Init_Task_task_pre
{
public:
  explicit Init_Task_task_pre(::cbba_interfaces::msg::Task & msg)
  : msg_(msg)
  {}
  Init_Task_task_after task_pre(::cbba_interfaces::msg::Task::_task_pre_type arg)
  {
    msg_.task_pre = std::move(arg);
    return Init_Task_task_after(msg_);
  }

private:
  ::cbba_interfaces::msg::Task msg_;
};

class Init_Task_temporal_type
{
public:
  explicit Init_Task_temporal_type(::cbba_interfaces::msg::Task & msg)
  : msg_(msg)
  {}
  Init_Task_task_pre temporal_type(::cbba_interfaces::msg::Task::_temporal_type_type arg)
  {
    msg_.temporal_type = std::move(arg);
    return Init_Task_task_pre(msg_);
  }

private:
  ::cbba_interfaces::msg::Task msg_;
};

class Init_Task_load_type
{
public:
  explicit Init_Task_load_type(::cbba_interfaces::msg::Task & msg)
  : msg_(msg)
  {}
  Init_Task_temporal_type load_type(::cbba_interfaces::msg::Task::_load_type_type arg)
  {
    msg_.load_type = std::move(arg);
    return Init_Task_temporal_type(msg_);
  }

private:
  ::cbba_interfaces::msg::Task msg_;
};

class Init_Task_uav_type
{
public:
  explicit Init_Task_uav_type(::cbba_interfaces::msg::Task & msg)
  : msg_(msg)
  {}
  Init_Task_load_type uav_type(::cbba_interfaces::msg::Task::_uav_type_type arg)
  {
    msg_.uav_type = std::move(arg);
    return Init_Task_load_type(msg_);
  }

private:
  ::cbba_interfaces::msg::Task msg_;
};

class Init_Task_area_type
{
public:
  explicit Init_Task_area_type(::cbba_interfaces::msg::Task & msg)
  : msg_(msg)
  {}
  Init_Task_uav_type area_type(::cbba_interfaces::msg::Task::_area_type_type arg)
  {
    msg_.area_type = std::move(arg);
    return Init_Task_uav_type(msg_);
  }

private:
  ::cbba_interfaces::msg::Task msg_;
};

class Init_Task_id
{
public:
  Init_Task_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Task_area_type id(::cbba_interfaces::msg::Task::_id_type arg)
  {
    msg_.id = std::move(arg);
    return Init_Task_area_type(msg_);
  }

private:
  ::cbba_interfaces::msg::Task msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cbba_interfaces::msg::Task>()
{
  return cbba_interfaces::msg::builder::Init_Task_id();
}

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__TASK__BUILDER_HPP_
