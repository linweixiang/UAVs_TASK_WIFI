// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cbba_interfaces:msg/CBBATimeStamp.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_TIME_STAMP__STRUCT_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_TIME_STAMP__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__cbba_interfaces__msg__CBBATimeStamp __attribute__((deprecated))
#else
# define DEPRECATED__cbba_interfaces__msg__CBBATimeStamp __declspec(deprecated)
#endif

namespace cbba_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct CBBATimeStamp_
{
  using Type = CBBATimeStamp_<ContainerAllocator>;

  explicit CBBATimeStamp_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->agent_id = 0l;
      this->timestamp = 0.0;
    }
  }

  explicit CBBATimeStamp_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->agent_id = 0l;
      this->timestamp = 0.0;
    }
  }

  // field types and members
  using _agent_id_type =
    int32_t;
  _agent_id_type agent_id;
  using _timestamp_type =
    double;
  _timestamp_type timestamp;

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

  // constant declarations

  // pointer types
  using RawPtr =
    cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator> *;
  using ConstRawPtr =
    const cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cbba_interfaces__msg__CBBATimeStamp
    std::shared_ptr<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cbba_interfaces__msg__CBBATimeStamp
    std::shared_ptr<cbba_interfaces::msg::CBBATimeStamp_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const CBBATimeStamp_ & other) const
  {
    if (this->agent_id != other.agent_id) {
      return false;
    }
    if (this->timestamp != other.timestamp) {
      return false;
    }
    return true;
  }
  bool operator!=(const CBBATimeStamp_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct CBBATimeStamp_

// alias to use template instance with default allocator
using CBBATimeStamp =
  cbba_interfaces::msg::CBBATimeStamp_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_TIME_STAMP__STRUCT_HPP_
