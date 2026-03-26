// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cbba_interfaces:msg/StateArray.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__STATE_ARRAY__STRUCT_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__STATE_ARRAY__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'states'
#include "cbba_interfaces/msg/detail/state__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__cbba_interfaces__msg__StateArray __attribute__((deprecated))
#else
# define DEPRECATED__cbba_interfaces__msg__StateArray __declspec(deprecated)
#endif

namespace cbba_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct StateArray_
{
  using Type = StateArray_<ContainerAllocator>;

  explicit StateArray_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_init;
  }

  explicit StateArray_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_init;
    (void)_alloc;
  }

  // field types and members
  using _states_type =
    std::vector<cbba_interfaces::msg::State_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cbba_interfaces::msg::State_<ContainerAllocator>>>;
  _states_type states;

  // setters for named parameter idiom
  Type & set__states(
    const std::vector<cbba_interfaces::msg::State_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cbba_interfaces::msg::State_<ContainerAllocator>>> & _arg)
  {
    this->states = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cbba_interfaces::msg::StateArray_<ContainerAllocator> *;
  using ConstRawPtr =
    const cbba_interfaces::msg::StateArray_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cbba_interfaces::msg::StateArray_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cbba_interfaces::msg::StateArray_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::StateArray_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::StateArray_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::StateArray_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::StateArray_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cbba_interfaces::msg::StateArray_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cbba_interfaces::msg::StateArray_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cbba_interfaces__msg__StateArray
    std::shared_ptr<cbba_interfaces::msg::StateArray_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cbba_interfaces__msg__StateArray
    std::shared_ptr<cbba_interfaces::msg::StateArray_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const StateArray_ & other) const
  {
    if (this->states != other.states) {
      return false;
    }
    return true;
  }
  bool operator!=(const StateArray_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct StateArray_

// alias to use template instance with default allocator
using StateArray =
  cbba_interfaces::msg::StateArray_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__STATE_ARRAY__STRUCT_HPP_
