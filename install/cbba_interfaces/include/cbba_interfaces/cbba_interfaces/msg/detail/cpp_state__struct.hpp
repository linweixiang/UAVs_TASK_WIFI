// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cbba_interfaces:msg/CPPState.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__STRUCT_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__cbba_interfaces__msg__CPPState __attribute__((deprecated))
#else
# define DEPRECATED__cbba_interfaces__msg__CPPState __declspec(deprecated)
#endif

namespace cbba_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct CPPState_
{
  using Type = CPPState_<ContainerAllocator>;

  explicit CPPState_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->agent_id = 0l;
      this->weight = 0.0;
      this->is_satisfied = false;
    }
  }

  explicit CPPState_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->agent_id = 0l;
      this->weight = 0.0;
      this->is_satisfied = false;
    }
  }

  // field types and members
  using _agent_id_type =
    int32_t;
  _agent_id_type agent_id;
  using _weight_type =
    double;
  _weight_type weight;
  using _seed_position_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _seed_position_type seed_position;
  using _is_satisfied_type =
    bool;
  _is_satisfied_type is_satisfied;

  // setters for named parameter idiom
  Type & set__agent_id(
    const int32_t & _arg)
  {
    this->agent_id = _arg;
    return *this;
  }
  Type & set__weight(
    const double & _arg)
  {
    this->weight = _arg;
    return *this;
  }
  Type & set__seed_position(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->seed_position = _arg;
    return *this;
  }
  Type & set__is_satisfied(
    const bool & _arg)
  {
    this->is_satisfied = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cbba_interfaces::msg::CPPState_<ContainerAllocator> *;
  using ConstRawPtr =
    const cbba_interfaces::msg::CPPState_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CPPState_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CPPState_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CPPState_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CPPState_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CPPState_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CPPState_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CPPState_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CPPState_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cbba_interfaces__msg__CPPState
    std::shared_ptr<cbba_interfaces::msg::CPPState_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cbba_interfaces__msg__CPPState
    std::shared_ptr<cbba_interfaces::msg::CPPState_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const CPPState_ & other) const
  {
    if (this->agent_id != other.agent_id) {
      return false;
    }
    if (this->weight != other.weight) {
      return false;
    }
    if (this->seed_position != other.seed_position) {
      return false;
    }
    if (this->is_satisfied != other.is_satisfied) {
      return false;
    }
    return true;
  }
  bool operator!=(const CPPState_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct CPPState_

// alias to use template instance with default allocator
using CPPState =
  cbba_interfaces::msg::CPPState_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__STRUCT_HPP_
