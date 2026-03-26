// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cbba_interfaces:msg/CBBAStateArray.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__STRUCT_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'cbba_states'
#include "cbba_interfaces/msg/detail/cbba_state__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__cbba_interfaces__msg__CBBAStateArray __attribute__((deprecated))
#else
# define DEPRECATED__cbba_interfaces__msg__CBBAStateArray __declspec(deprecated)
#endif

namespace cbba_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct CBBAStateArray_
{
  using Type = CBBAStateArray_<ContainerAllocator>;

  explicit CBBAStateArray_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_init;
  }

  explicit CBBAStateArray_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_init;
    (void)_alloc;
  }

  // field types and members
  using _cbba_states_type =
    std::vector<cbba_interfaces::msg::CBBAState_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cbba_interfaces::msg::CBBAState_<ContainerAllocator>>>;
  _cbba_states_type cbba_states;

  // setters for named parameter idiom
  Type & set__cbba_states(
    const std::vector<cbba_interfaces::msg::CBBAState_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cbba_interfaces::msg::CBBAState_<ContainerAllocator>>> & _arg)
  {
    this->cbba_states = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator> *;
  using ConstRawPtr =
    const cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cbba_interfaces__msg__CBBAStateArray
    std::shared_ptr<cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cbba_interfaces__msg__CBBAStateArray
    std::shared_ptr<cbba_interfaces::msg::CBBAStateArray_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const CBBAStateArray_ & other) const
  {
    if (this->cbba_states != other.cbba_states) {
      return false;
    }
    return true;
  }
  bool operator!=(const CBBAStateArray_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct CBBAStateArray_

// alias to use template instance with default allocator
using CBBAStateArray =
  cbba_interfaces::msg::CBBAStateArray_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__STRUCT_HPP_
