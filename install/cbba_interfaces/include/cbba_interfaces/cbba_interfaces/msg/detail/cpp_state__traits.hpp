// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cbba_interfaces:msg/CPPState.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__TRAITS_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cbba_interfaces/msg/detail/cpp_state__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace cbba_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const CPPState & msg,
  std::ostream & out)
{
  out << "{";
  // member: agent_id
  {
    out << "agent_id: ";
    rosidl_generator_traits::value_to_yaml(msg.agent_id, out);
    out << ", ";
  }

  // member: weight
  {
    out << "weight: ";
    rosidl_generator_traits::value_to_yaml(msg.weight, out);
    out << ", ";
  }

  // member: seed_position
  {
    if (msg.seed_position.size() == 0) {
      out << "seed_position: []";
    } else {
      out << "seed_position: [";
      size_t pending_items = msg.seed_position.size();
      for (auto item : msg.seed_position) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: is_satisfied
  {
    out << "is_satisfied: ";
    rosidl_generator_traits::value_to_yaml(msg.is_satisfied, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const CPPState & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: agent_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "agent_id: ";
    rosidl_generator_traits::value_to_yaml(msg.agent_id, out);
    out << "\n";
  }

  // member: weight
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "weight: ";
    rosidl_generator_traits::value_to_yaml(msg.weight, out);
    out << "\n";
  }

  // member: seed_position
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.seed_position.size() == 0) {
      out << "seed_position: []\n";
    } else {
      out << "seed_position:\n";
      for (auto item : msg.seed_position) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: is_satisfied
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "is_satisfied: ";
    rosidl_generator_traits::value_to_yaml(msg.is_satisfied, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const CPPState & msg, bool use_flow_style = false)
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
  const cbba_interfaces::msg::CPPState & msg,
  std::ostream & out, size_t indentation = 0)
{
  cbba_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cbba_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const cbba_interfaces::msg::CPPState & msg)
{
  return cbba_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cbba_interfaces::msg::CPPState>()
{
  return "cbba_interfaces::msg::CPPState";
}

template<>
inline const char * name<cbba_interfaces::msg::CPPState>()
{
  return "cbba_interfaces/msg/CPPState";
}

template<>
struct has_fixed_size<cbba_interfaces::msg::CPPState>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cbba_interfaces::msg::CPPState>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cbba_interfaces::msg::CPPState>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__TRAITS_HPP_
