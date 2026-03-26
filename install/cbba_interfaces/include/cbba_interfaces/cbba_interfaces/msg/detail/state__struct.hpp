// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cbba_interfaces:msg/State.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__STATE__STRUCT_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__STATE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__cbba_interfaces__msg__State __attribute__((deprecated))
#else
# define DEPRECATED__cbba_interfaces__msg__State __declspec(deprecated)
#endif

namespace cbba_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct State_
{
  using Type = State_<ContainerAllocator>;

  explicit State_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->uav_id = 0l;
      this->curr_x = 0.0;
      this->curr_y = 0.0;
      this->curr_heading = 0.0;
      this->curr_v = 0.0;
    }
  }

  explicit State_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->uav_id = 0l;
      this->curr_x = 0.0;
      this->curr_y = 0.0;
      this->curr_heading = 0.0;
      this->curr_v = 0.0;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _uav_id_type =
    int32_t;
  _uav_id_type uav_id;
  using _curr_x_type =
    double;
  _curr_x_type curr_x;
  using _curr_y_type =
    double;
  _curr_y_type curr_y;
  using _curr_heading_type =
    double;
  _curr_heading_type curr_heading;
  using _curr_v_type =
    double;
  _curr_v_type curr_v;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__uav_id(
    const int32_t & _arg)
  {
    this->uav_id = _arg;
    return *this;
  }
  Type & set__curr_x(
    const double & _arg)
  {
    this->curr_x = _arg;
    return *this;
  }
  Type & set__curr_y(
    const double & _arg)
  {
    this->curr_y = _arg;
    return *this;
  }
  Type & set__curr_heading(
    const double & _arg)
  {
    this->curr_heading = _arg;
    return *this;
  }
  Type & set__curr_v(
    const double & _arg)
  {
    this->curr_v = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cbba_interfaces::msg::State_<ContainerAllocator> *;
  using ConstRawPtr =
    const cbba_interfaces::msg::State_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cbba_interfaces::msg::State_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cbba_interfaces::msg::State_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::State_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::State_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::State_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::State_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cbba_interfaces::msg::State_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cbba_interfaces::msg::State_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cbba_interfaces__msg__State
    std::shared_ptr<cbba_interfaces::msg::State_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cbba_interfaces__msg__State
    std::shared_ptr<cbba_interfaces::msg::State_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const State_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->uav_id != other.uav_id) {
      return false;
    }
    if (this->curr_x != other.curr_x) {
      return false;
    }
    if (this->curr_y != other.curr_y) {
      return false;
    }
    if (this->curr_heading != other.curr_heading) {
      return false;
    }
    if (this->curr_v != other.curr_v) {
      return false;
    }
    return true;
  }
  bool operator!=(const State_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct State_

// alias to use template instance with default allocator
using State =
  cbba_interfaces::msg::State_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__STATE__STRUCT_HPP_
