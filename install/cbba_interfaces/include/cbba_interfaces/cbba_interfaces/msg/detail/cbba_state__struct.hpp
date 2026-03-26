// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cbba_interfaces:msg/CBBAState.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__STRUCT_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'task_bid_list'
#include "cbba_interfaces/msg/detail/cbba_task_bid__struct.hpp"
// Member 'uav_timestamp_list'
#include "cbba_interfaces/msg/detail/cbba_time_stamp__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__cbba_interfaces__msg__CBBAState __attribute__((deprecated))
#else
# define DEPRECATED__cbba_interfaces__msg__CBBAState __declspec(deprecated)
#endif

namespace cbba_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct CBBAState_
{
  using Type = CBBAState_<ContainerAllocator>;

  explicit CBBAState_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->agent_id = 0l;
      this->timestamp = 0.0;
      this->is_converged = false;
    }
  }

  explicit CBBAState_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->agent_id = 0l;
      this->timestamp = 0.0;
      this->is_converged = false;
    }
  }

  // field types and members
  using _agent_id_type =
    int32_t;
  _agent_id_type agent_id;
  using _timestamp_type =
    double;
  _timestamp_type timestamp;
  using _is_converged_type =
    bool;
  _is_converged_type is_converged;
  using _task_bid_list_type =
    std::vector<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator>>>;
  _task_bid_list_type task_bid_list;
  using _uav_timestamp_list_type =
    std::vector<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator>>>;
  _uav_timestamp_list_type uav_timestamp_list;

  // setters for named parameter idiom
  Type & set__agent_id(
    const int32_t & _arg)
  {
    this->agent_id = _arg;
    return *this;
  }
  Type & set__timestamp(
    const double & _arg)
  {
    this->timestamp = _arg;
    return *this;
  }
  Type & set__is_converged(
    const bool & _arg)
  {
    this->is_converged = _arg;
    return *this;
  }
  Type & set__task_bid_list(
    const std::vector<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator>>> & _arg)
  {
    this->task_bid_list = _arg;
    return *this;
  }
  Type & set__uav_timestamp_list(
    const std::vector<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator>>> & _arg)
  {
    this->uav_timestamp_list = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cbba_interfaces::msg::CBBAState_<ContainerAllocator> *;
  using ConstRawPtr =
    const cbba_interfaces::msg::CBBAState_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CBBAState_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CBBAState_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CBBAState_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CBBAState_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CBBAState_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CBBAState_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CBBAState_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CBBAState_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cbba_interfaces__msg__CBBAState
    std::shared_ptr<cbba_interfaces::msg::CBBAState_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cbba_interfaces__msg__CBBAState
    std::shared_ptr<cbba_interfaces::msg::CBBAState_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const CBBAState_ & other) const
  {
    if (this->agent_id != other.agent_id) {
      return false;
    }
    if (this->timestamp != other.timestamp) {
      return false;
    }
    if (this->is_converged != other.is_converged) {
      return false;
    }
    if (this->task_bid_list != other.task_bid_list) {
      return false;
    }
    if (this->uav_timestamp_list != other.uav_timestamp_list) {
      return false;
    }
    return true;
  }
  bool operator!=(const CBBAState_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct CBBAState_

// alias to use template instance with default allocator
using CBBAState =
  cbba_interfaces::msg::CBBAState_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__STRUCT_HPP_
