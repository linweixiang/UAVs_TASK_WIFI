// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cbba_interfaces:msg/CoverCheckbooking.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__TRAITS_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cbba_interfaces/msg/detail/cover_checkbooking__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace cbba_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const CoverCheckbooking & msg,
  std::ostream & out)
{
  out << "{";
  // member: seq_id
  {
    out << "seq_id: ";
    rosidl_generator_traits::value_to_yaml(msg.seq_id, out);
    out << ", ";
  }

  // member: uav_id
  {
    out << "uav_id: ";
    rosidl_generator_traits::value_to_yaml(msg.uav_id, out);
    out << ", ";
  }

  // member: timestamp
  {
    out << "timestamp: ";
    rosidl_generator_traits::value_to_yaml(msg.timestamp, out);
    out << ", ";
  }

  // member: grid_indices
  {
    if (msg.grid_indices.size() == 0) {
      out << "grid_indices: []";
    } else {
      out << "grid_indices: [";
      size_t pending_items = msg.grid_indices.size();
      for (auto item : msg.grid_indices) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const CoverCheckbooking & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: seq_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "seq_id: ";
    rosidl_generator_traits::value_to_yaml(msg.seq_id, out);
    out << "\n";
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

  // member: timestamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "timestamp: ";
    rosidl_generator_traits::value_to_yaml(msg.timestamp, out);
    out << "\n";
  }

  // member: grid_indices
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.grid_indices.size() == 0) {
      out << "grid_indices: []\n";
    } else {
      out << "grid_indices:\n";
      for (auto item : msg.grid_indices) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const CoverCheckbooking & msg, bool use_flow_style = false)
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
  const cbba_interfaces::msg::CoverCheckbooking & msg,
  std::ostream & out, size_t indentation = 0)
{
  cbba_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cbba_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const cbba_interfaces::msg::CoverCheckbooking & msg)
{
  return cbba_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cbba_interfaces::msg::CoverCheckbooking>()
{
  return "cbba_interfaces::msg::CoverCheckbooking";
}

template<>
inline const char * name<cbba_interfaces::msg::CoverCheckbooking>()
{
  return "cbba_interfaces/msg/CoverCheckbooking";
}

template<>
struct has_fixed_size<cbba_interfaces::msg::CoverCheckbooking>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cbba_interfaces::msg::CoverCheckbooking>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cbba_interfaces::msg::CoverCheckbooking>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__TRAITS_HPP_
