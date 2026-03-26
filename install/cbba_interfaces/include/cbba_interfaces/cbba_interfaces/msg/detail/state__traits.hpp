// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cbba_interfaces:msg/State.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__STATE__TRAITS_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__STATE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cbba_interfaces/msg/detail/state__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace cbba_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const State & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: uav_id
  {
    out << "uav_id: ";
    rosidl_generator_traits::value_to_yaml(msg.uav_id, out);
    out << ", ";
  }

  // member: curr_x
  {
    out << "curr_x: ";
    rosidl_generator_traits::value_to_yaml(msg.curr_x, out);
    out << ", ";
  }

  // member: curr_y
  {
    out << "curr_y: ";
    rosidl_generator_traits::value_to_yaml(msg.curr_y, out);
    out << ", ";
  }

  // member: curr_heading
  {
    out << "curr_heading: ";
    rosidl_generator_traits::value_to_yaml(msg.curr_heading, out);
    out << ", ";
  }

  // member: curr_v
  {
    out << "curr_v: ";
    rosidl_generator_traits::value_to_yaml(msg.curr_v, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const State & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: uav_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "uav_id: ";
    rosidl_generator_traits::value_to_yaml(msg.uav_id, out);
    out << "\n";
  }

  // member: curr_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "curr_x: ";
    rosidl_generator_traits::value_to_yaml(msg.curr_x, out);
    out << "\n";
  }

  // member: curr_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "curr_y: ";
    rosidl_generator_traits::value_to_yaml(msg.curr_y, out);
    out << "\n";
  }

  // member: curr_heading
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "curr_heading: ";
    rosidl_generator_traits::value_to_yaml(msg.curr_heading, out);
    out << "\n";
  }

  // member: curr_v
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "curr_v: ";
    rosidl_generator_traits::value_to_yaml(msg.curr_v, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const State & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace cbba_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use cbba_interfaces::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const cbba_interfaces::msg::State & msg,
  std::ostream & out, size_t indentation = 0)
{
  cbba_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cbba_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const cbba_interfaces::msg::State & msg)
{
  return cbba_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cbba_interfaces::msg::State>()
{
  return "cbba_interfaces::msg::State";
}

template<>
inline const char * name<cbba_interfaces::msg::State>()
{
  return "cbba_interfaces/msg/State";
}

template<>
struct has_fixed_size<cbba_interfaces::msg::State>
  : std::integral_constant<bool, has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<cbba_interfaces::msg::State>
  : std::integral_constant<bool, has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<cbba_interfaces::msg::State>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CBBA_INTERFACES__MSG__DETAIL__STATE__TRAITS_HPP_
