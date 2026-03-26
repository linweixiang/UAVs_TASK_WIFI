// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cbba_interfaces:msg/CBBAStateArray.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__TRAITS_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cbba_interfaces/msg/detail/cbba_state_array__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'cbba_states'
#include "cbba_interfaces/msg/detail/cbba_state__traits.hpp"

namespace cbba_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const CBBAStateArray & msg,
  std::ostream & out)
{
  out << "{";
  // member: cbba_states
  {
    if (msg.cbba_states.size() == 0) {
      out << "cbba_states: []";
    } else {
      out << "cbba_states: [";
      size_t pending_items = msg.cbba_states.size();
      for (auto item : msg.cbba_states) {
        to_flow_style_yaml(item, out);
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
  const CBBAStateArray & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: cbba_states
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.cbba_states.size() == 0) {
      out << "cbba_states: []\n";
    } else {
      out << "cbba_states:\n";
      for (auto item : msg.cbba_states) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const CBBAStateArray & msg, bool use_flow_style = false)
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
  const cbba_interfaces::msg::CBBAStateArray & msg,
  std::ostream & out, size_t indentation = 0)
{
  cbba_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cbba_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const cbba_interfaces::msg::CBBAStateArray & msg)
{
  return cbba_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cbba_interfaces::msg::CBBAStateArray>()
{
  return "cbba_interfaces::msg::CBBAStateArray";
}

template<>
inline const char * name<cbba_interfaces::msg::CBBAStateArray>()
{
  return "cbba_interfaces/msg/CBBAStateArray";
}

template<>
struct has_fixed_size<cbba_interfaces::msg::CBBAStateArray>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cbba_interfaces::msg::CBBAStateArray>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cbba_interfaces::msg::CBBAStateArray>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__TRAITS_HPP_
