// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cbba_interfaces:msg/Task.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__TASK__STRUCT_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__TASK__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__cbba_interfaces__msg__Task __attribute__((deprecated))
#else
# define DEPRECATED__cbba_interfaces__msg__Task __declspec(deprecated)
#endif

namespace cbba_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct Task_
{
  using Type = Task_<ContainerAllocator>;

  explicit Task_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->id = 0l;
      this->area_type = 0l;
      this->uav_type = 0l;
      this->load_type = 0l;
      this->temporal_type = 0l;
      this->reward = 0.0;
      this->duration = 0.0;
      this->start_deadline = 0.0;
    }
  }

  explicit Task_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->id = 0l;
      this->area_type = 0l;
      this->uav_type = 0l;
      this->load_type = 0l;
      this->temporal_type = 0l;
      this->reward = 0.0;
      this->duration = 0.0;
      this->start_deadline = 0.0;
    }
  }

  // field types and members
  using _id_type =
    int32_t;
  _id_type id;
  using _area_type_type =
    int32_t;
  _area_type_type area_type;
  using _uav_type_type =
    int32_t;
  _uav_type_type uav_type;
  using _load_type_type =
    int32_t;
  _load_type_type load_type;
  using _temporal_type_type =
    int32_t;
  _temporal_type_type temporal_type;
  using _task_pre_type =
    std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>>;
  _task_pre_type task_pre;
  using _task_after_type =
    std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>>;
  _task_after_type task_after;
  using _pos_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _pos_type pos;
  using _reward_type =
    double;
  _reward_type reward;
  using _duration_type =
    double;
  _duration_type duration;
  using _start_deadline_type =
    double;
  _start_deadline_type start_deadline;

  // setters for named parameter idiom
  Type & set__id(
    const int32_t & _arg)
  {
    this->id = _arg;
    return *this;
  }
  Type & set__area_type(
    const int32_t & _arg)
  {
    this->area_type = _arg;
    return *this;
  }
  Type & set__uav_type(
    const int32_t & _arg)
  {
    this->uav_type = _arg;
    return *this;
  }
  Type & set__load_type(
    const int32_t & _arg)
  {
    this->load_type = _arg;
    return *this;
  }
  Type & set__temporal_type(
    const int32_t & _arg)
  {
    this->temporal_type = _arg;
    return *this;
  }
  Type & set__task_pre(
    const std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>> & _arg)
  {
    this->task_pre = _arg;
    return *this;
  }
  Type & set__task_after(
    const std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>> & _arg)
  {
    this->task_after = _arg;
    return *this;
  }
  Type & set__pos(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->pos = _arg;
    return *this;
  }
  Type & set__reward(
    const double & _arg)
  {
    this->reward = _arg;
    return *this;
  }
  Type & set__duration(
    const double & _arg)
  {
    this->duration = _arg;
    return *this;
  }
  Type & set__start_deadline(
    const double & _arg)
  {
    this->start_deadline = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cbba_interfaces::msg::Task_<ContainerAllocator> *;
  using ConstRawPtr =
    const cbba_interfaces::msg::Task_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cbba_interfaces::msg::Task_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cbba_interfaces::msg::Task_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::Task_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::Task_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::Task_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::Task_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cbba_interfaces::msg::Task_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cbba_interfaces::msg::Task_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cbba_interfaces__msg__Task
    std::shared_ptr<cbba_interfaces::msg::Task_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cbba_interfaces__msg__Task
    std::shared_ptr<cbba_interfaces::msg::Task_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Task_ & other) const
  {
    if (this->id != other.id) {
      return false;
    }
    if (this->area_type != other.area_type) {
      return false;
    }
    if (this->uav_type != other.uav_type) {
      return false;
    }
    if (this->load_type != other.load_type) {
      return false;
    }
    if (this->temporal_type != other.temporal_type) {
      return false;
    }
    if (this->task_pre != other.task_pre) {
      return false;
    }
    if (this->task_after != other.task_after) {
      return false;
    }
    if (this->pos != other.pos) {
      return false;
    }
    if (this->reward != other.reward) {
      return false;
    }
    if (this->duration != other.duration) {
      return false;
    }
    if (this->start_deadline != other.start_deadline) {
      return false;
    }
    return true;
  }
  bool operator!=(const Task_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Task_

// alias to use template instance with default allocator
using Task =
  cbba_interfaces::msg::Task_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__TASK__STRUCT_HPP_
