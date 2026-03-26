// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cbba_interfaces:msg/CBBAState.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__TRAITS_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cbba_interfaces/msg/detail/cbba_state__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'task_bid_list'
#include "cbba_interfaces/msg/detail/cbba_task_bid__traits.hpp"
// Member 'uav_timestamp_list'
#include "cbba_interfaces/msg/detail/cbba_time_stamp__traits.hpp"

namespace cbba_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const CBBAState & msg,
  std::ostream & out)
{
  out << "{";
  // member: agent_id
  {
    out << "agent_id: ";
    rosidl_generator_traits::value_to_yaml(msg.agent_id, out);
    out << ", ";
  }

  // member: timestamp
  {
    out << "timestamp: ";
    rosidl_generator_traits::value_to_yaml(msg.timestamp, out);
    out << ", ";
  }

  // member: is_converged
  {
    out << "is_converged: ";
    rosidl_generator_traits::value_to_yaml(msg.is_converged, out);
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

  // member: uav_timestamp_list
  {
    if (msg.uav_timestamp_list.size() == 0) {
      out << "uav_timestamp_list: []";
    } else {
      out << "uav_timestamp_list: [";
      size_t pending_items = msg.uav_timestamp_list.size();
      for (auto item : msg.uav_timestamp_list) {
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
  const CBBAState & msg,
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

  // member: timestamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "timestamp: ";
    rosidl_generator_traits::value_to_yaml(msg.timestamp, out);
    out << "\n";
  }

  // member: is_converged
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "is_converged: ";
    rosidl_generator_traits::value_to_yaml(msg.is_converged, out);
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

  // member: uav_timestamp_list
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.uav_timestamp_list.size() == 0) {
      out << "uav_timestamp_list: []\n";
    } else {
      out << "uav_timestamp_list:\n";
      for (auto item : msg.uav_timestamp_list) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const CBBAState & msg, bool use_flow_style = false)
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
  const cbba_interfaces::msg::CBBAState & msg,
  std::ostream & out, size_t indentation = 0)
{
  cbba_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cbba_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const cbba_interfaces::msg::CBBAState & msg)
{
  return cbba_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cbba_interfaces::msg::CBBAState>()
{
  return "cbba_interfaces::msg::CBBAState";
}

template<>
inline const char * name<cbba_interfaces::msg::CBBAState>()
{
  return "cbba_interfaces/msg/CBBAState";
}

template<>
struct has_fixed_size<cbba_interfaces::msg::CBBAState>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cbba_interfaces::msg::CBBAState>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cbba_interfaces::msg::CBBAState>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__TRAITS_HPP_
