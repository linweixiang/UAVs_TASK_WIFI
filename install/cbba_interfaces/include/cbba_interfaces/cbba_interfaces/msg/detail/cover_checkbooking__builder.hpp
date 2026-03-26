// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cbba_interfaces:msg/CoverCheckbooking.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__BUILDER_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cbba_interfaces/msg/detail/cover_checkbooking__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cbba_interfaces
{

namespace msg
{

namespace builder
{

class Init_CoverCheckbooking_grid_indices
{
public:
  explicit Init_CoverCheckbooking_grid_indices(::cbba_interfaces::msg::CoverCheckbooking & msg)
  : msg_(msg)
  {}
  ::cbba_interfaces::msg::CoverCheckbooking grid_indices(::cbba_interfaces::msg::CoverCheckbooking::_grid_indices_type arg)
  {
    msg_.grid_indices = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cbba_interfaces::msg::CoverCheckbooking msg_;
};

class Init_CoverCheckbooking_timestamp
{
public:
  explicit Init_CoverCheckbooking_timestamp(::cbba_interfaces::msg::CoverCheckbooking & msg)
  : msg_(msg)
  {}
  Init_CoverCheckbooking_grid_indices timestamp(::cbba_interfaces::msg::CoverCheckbooking::_timestamp_type arg)
  {
    msg_.timestamp = std::move(arg);
    return Init_CoverCheckbooking_grid_indices(msg_);
  }

private:
  ::cbba_interfaces::msg::CoverCheckbooking msg_;
};

class Init_CoverCheckbooking_uav_id
{
public:
  explicit Init_CoverCheckbooking_uav_id(::cbba_interfaces::msg::CoverCheckbooking & msg)
  : msg_(msg)
  {}
  Init_CoverCheckbooking_timestamp uav_id(::cbba_interfaces::msg::CoverCheckbooking::_uav_id_type arg)
  {
    msg_.uav_id = std::move(arg);
    return Init_CoverCheckbooking_timestamp(msg_);
  }

private:
  ::cbba_interfaces::msg::CoverCheckbooking msg_;
};

class Init_CoverCheckbooking_seq_id
{
public:
  Init_CoverCheckbooking_seq_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_CoverCheckbooking_uav_id seq_id(::cbba_interfaces::msg::CoverCheckbooking::_seq_id_type arg)
  {
    msg_.seq_id = std::move(arg);
    return Init_CoverCheckbooking_uav_id(msg_);
  }

private:
  ::cbba_interfaces::msg::CoverCheckbooking msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cbba_interfaces::msg::CoverCheckbooking>()
{
  return cbba_interfaces::msg::builder::Init_CoverCheckbooking_seq_id();
}

}  // namespace cbba_interfaces

#endif  // CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__BUILDER_HPP_
