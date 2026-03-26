// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cbba_interfaces:msg/CBBATaskBid.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__TRAITS_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cbba_interfaces/msg/detail/cbba_task_bid__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace cbba_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const CBBATaskBid & msg,
  std::ostream & out)
{
  out << "{";
  // member: task_id
  {
    out << "task_id: ";
    rosidl_generator_traits::value_to_yaml(msg.task_id, out);
    out << ", ";
  }

  // member: zj
  {
    if (msg.zj.size() == 0) {
      out << "zj: []";
    } else {
      out << "zj: [";
      size_t pending_items = msg.zj.size();
      for (auto item : msg.zj) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: yj
  {
    if (msg.yj.size() == 0) {
      out << "yj: []";
    } else {
      out << "yj: [";
      size_t pending_items = msg.yj.size();
      for (auto item : msg.yj) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: dtj
  {
    if (msg.dtj.size() == 0) {
      out << "dtj: []";
    } else {
      out << "dtj: [";
      size_t pending_items = msg.dtj.size();
      for (auto item : msg.dtj) {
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
  const CBBATaskBid & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: task_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "task_id: ";
    rosidl_generator_traits::value_to_yaml(msg.task_id, out);
    out << "\n";
  }

  // member: zj
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.zj.size() == 0) {
      out << "zj: []\n";
    } else {
      out << "zj:\n";
      for (auto item : msg.zj) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: yj
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.yj.size() == 0) {
      out << "yj: []\n";
    } else {
      out << "yj:\n";
      for (auto item : msg.yj) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: dtj
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.dtj.size() == 0) {
      out << "dtj: []\n";
    } else {
      out << "dtj:\n";
      for (auto item : msg.dtj) {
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

inline std::string to_yaml(const CBBATaskBid & msg, bool use_flow_style = false)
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
  const cbba_interfaces::msg::CBBATaskBid & msg,
  std::ostream & out, size_t indentation = 0)
{
  cbba_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cbba_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const cbba_interfaces::msg::CBBATaskBid & msg)
{
  return cbba_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cbba_interfaces::msg::CBBATaskBid>()
{
  return "cbba_interfaces::msg::CBBATaskBid";
}

template<>
inline const char * name<cbba_interfaces::msg::CBBATaskBid>()
{
  return "cbba_interfaces/msg/CBBATaskBid";
}

template<>
struct has_fixed_size<cbba_interfaces::msg::CBBATaskBid>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cbba_interfaces::msg::CBBATaskBid>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cbba_interfaces::msg::CBBATaskBid>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__TRAITS_HPP_
