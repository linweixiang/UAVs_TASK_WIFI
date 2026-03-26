// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cbba_interfaces:msg/CBBAResult.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_RESULT__TRAITS_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_RESULT__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cbba_interfaces/msg/detail/cbba_result__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'task_bid_list'
#include "cbba_interfaces/msg/detail/cbba_task_bid__traits.hpp"

namespace cbba_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const CBBAResult & msg,
  std::ostream & out)
{
  out << "{";
  // member: agent_id
  {
    out << "agent_id: ";
    rosidl_generator_traits::value_to_yaml(msg.agent_id, out);
    out << ", ";
  }

  // member: is_converge
  {
    out << "is_converge: ";
    rosidl_generator_traits::value_to_yaml(msg.is_converge, out);
    out << ", ";
  }

  // member: task_bid_list
  {
    if (msg.task_bid_list.size() == 0) {
      out << "task_bid_list: []";
    } else {
      out << "task_bid_list: [";
      size_t pending_items = msg.task_bid_list.size();
      for (auto item : msg.task_bid_list) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: pi
  {
    if (msg.pi.size() == 0) {
      out << "pi: []";
    } else {
      out << "pi: [";
      size_t pending_items = msg.pi.size();
      for (auto item : msg.pi) {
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
  const CBBAResult & msg,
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

  // member: is_converge
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "is_converge: ";
    rosidl_generator_traits::value_to_yaml(msg.is_converge, out);
    out << "\n";
  }

  // member: task_bid_list
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.task_bid_list.size() == 0) {
      out << "task_bid_list: []\n";
    } else {
      out << "task_bid_list:\n";
      for (auto item : msg.task_bid_list) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: pi
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.pi.size() == 0) {
      out << "pi: []\n";
    } else {
      out << "pi:\n";
      for (auto item : msg.pi) {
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

inline std::string to_yaml(const CBBAResult & msg, bool use_flow_style = false)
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
  const cbba_interfaces::msg::CBBAResult & msg,
  std::ostream & out, size_t indentation = 0)
{
  cbba_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cbba_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const cbba_interfaces::msg::CBBAResult & msg)
{
  return cbba_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cbba_interfaces::msg::CBBAResult>()
{
  return "cbba_interfaces::msg::CBBAResult";
}

template<>
inline const char * name<cbba_interfaces::msg::CBBAResult>()
{
  return "cbba_interfaces/msg/CBBAResult";
}

template<>
struct has_fixed_size<cbba_interfaces::msg::CBBAResult>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cbba_interfaces::msg::CBBAResult>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cbba_interfaces::msg::CBBAResult>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_RESULT__TRAITS_HPP_
