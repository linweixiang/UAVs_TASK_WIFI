// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cbba_interfaces:msg/CBBATaskBid.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__STRUCT_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__cbba_interfaces__msg__CBBATaskBid __attribute__((deprecated))
#else
# define DEPRECATED__cbba_interfaces__msg__CBBATaskBid __declspec(deprecated)
#endif

namespace cbba_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct CBBATaskBid_
{
  using Type = CBBATaskBid_<ContainerAllocator>;

  explicit CBBATaskBid_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->task_id = 0l;
    }
  }

  explicit CBBATaskBid_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->task_id = 0l;
    }
  }

  // field types and members
  using _task_id_type =
    int32_t;
  _task_id_type task_id;
  using _zj_type =
    std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>>;
  _zj_type zj;
  using _yj_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _yj_type yj;
  using _dtj_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _dtj_type dtj;

  // setters for named parameter idiom
  Type & set__task_id(
    const int32_t & _arg)
  {
    this->task_id = _arg;
    return *this;
  }
  Type & set__zj(
    const std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>> & _arg)
  {
    this->zj = _arg;
    return *this;
  }
  Type & set__yj(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->yj = _arg;
    return *this;
  }
  Type & set__dtj(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->dtj = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator> *;
  using ConstRawPtr =
    const cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cbba_interfaces__msg__CBBATaskBid
    std::shared_ptr<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cbba_interfaces__msg__CBBATaskBid
    std::shared_ptr<cbba_interfaces::msg::CBBATaskBid_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const CBBATaskBid_ & other) const
  {
    if (this->task_id != other.task_id) {
      return false;
    }
    if (this->zj != other.zj) {
      return false;
    }
    if (this->yj != other.yj) {
      return false;
    }
    if (this->dtj != other.dtj) {
      return false;
    }
    return true;
  }
  bool operator!=(const CBBATaskBid_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct CBBATaskBid_

// alias to use template instance with default allocator
using CBBATaskBid =
  cbba_interfaces::msg::CBBATaskBid_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__STRUCT_HPP_
