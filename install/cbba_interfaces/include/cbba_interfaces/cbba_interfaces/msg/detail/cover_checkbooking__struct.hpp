// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cbba_interfaces:msg/CoverCheckbooking.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__STRUCT_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__cbba_interfaces__msg__CoverCheckbooking __attribute__((deprecated))
#else
# define DEPRECATED__cbba_interfaces__msg__CoverCheckbooking __declspec(deprecated)
#endif

namespace cbba_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct CoverCheckbooking_
{
  using Type = CoverCheckbooking_<ContainerAllocator>;

  explicit CoverCheckbooking_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->seq_id = 0l;
      this->uav_id = 0l;
      this->timestamp = 0.0;
    }
  }

  explicit CoverCheckbooking_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->seq_id = 0l;
      this->uav_id = 0l;
      this->timestamp = 0.0;
    }
  }

  // field types and members
  using _seq_id_type =
    int32_t;
  _seq_id_type seq_id;
  using _uav_id_type =
    int32_t;
  _uav_id_type uav_id;
  using _timestamp_type =
    double;
  _timestamp_type timestamp;
  using _grid_indices_type =
    std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>>;
  _grid_indices_type grid_indices;

  // setters for named parameter idiom
  Type & set__seq_id(
    const int32_t & _arg)
  {
    this->seq_id = _arg;
    return *this;
  }
  Type & set__uav_id(
    const int32_t & _arg)
  {
    this->uav_id = _arg;
    return *this;
  }
  Type & set__timestamp(
    const double & _arg)
  {
    this->timestamp = _arg;
    return *this;
  }
  Type & set__grid_indices(
    const std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>> & _arg)
  {
    this->grid_indices = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator> *;
  using ConstRawPtr =
    const cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cbba_interfaces__msg__CoverCheckbooking
    std::shared_ptr<cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cbba_interfaces__msg__CoverCheckbooking
    std::shared_ptr<cbba_interfaces::msg::CoverCheckbooking_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const CoverCheckbooking_ & other) const
  {
    if (this->seq_id != other.seq_id) {
      return false;
    }
    if (this->uav_id != other.uav_id) {
      return false;
    }
    if (this->timestamp != other.timestamp) {
      return false;
    }
    if (this->grid_indices != other.grid_indices) {
      return false;
    }
    return true;
  }
  bool operator!=(const CoverCheckbooking_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct CoverCheckbooking_

// alias to use template instance with default allocator
using CoverCheckbooking =
  cbba_interfaces::msg::CoverCheckbooking_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__STRUCT_HPP_
