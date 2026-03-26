// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cbba_interfaces:msg/Task.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__TASK__TRAITS_HPP_
#define CBBA_INTERFACES__MSG__DETAIL__TASK__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cbba_interfaces/msg/detail/task__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace cbba_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const Task & msg,
  std::ostream & out)
{
  out << "{";
  // member: id
  {
    out << "id: ";
    rosidl_generator_traits::value_to_yaml(msg.id, out);
    out << ", ";
  }

  // member: area_type
  {
    out << "area_type: ";
    rosidl_generator_traits::value_to_yaml(msg.area_type, out);
    out << ", ";
  }

  // member: uav_type
  {
    out << "uav_type: ";
    rosidl_generator_traits::value_to_yaml(msg.uav_type, out);
    out << ", ";
  }

  // member: load_type
  {
    out << "load_type: ";
    rosidl_generator_traits::value_to_yaml(msg.load_type, out);
    out << ", ";
  }

  // member: temporal_type
  {
    out << "temporal_type: ";
    rosidl_generator_traits::value_to_yaml(msg.temporal_type, out);
    out << ", ";
  }

  // member: task_pre
  {
    if (msg.task_pre.size() == 0) {
      out << "task_pre: []";
    } else {
      out << "task_pre: [";
      size_t pending_items = msg.task_pre.size();
      for (auto item : msg.task_pre) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: task_after
  {
    if (msg.task_after.size() == 0) {
      out << "task_after: []";
    } else {
      out << "task_after: [";
      size_t pending_items = msg.task_after.size();
      for (auto item : msg.task_after) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: pos
  {
    if (msg.pos.size() == 0) {
      out << "pos: []";
    } else {
      out << "pos: [";
      size_t pending_items = msg.pos.size();
      for (auto item : msg.pos) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: reward
  {
    out << "reward: ";
    rosidl_generator_traits::value_to_yaml(msg.reward, out);
    out << ", ";
  }

  // member: duration
  {
    out << "duration: ";
    rosidl_generator_traits::value_to_yaml(msg.duration, out);
    out << ", ";
  }

  // member: start_deadline
  {
    out << "start_deadline: ";
    rosidl_generator_traits::value_to_yaml(msg.start_deadline, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Task & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "id: ";
    rosidl_generator_traits::value_to_yaml(msg.id, out);
    out << "\n";
  }

  // member: area_type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "area_type: ";
    rosidl_generator_traits::value_to_yaml(msg.area_type, out);
    out << "\n";
  }

  // member: uav_type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "uav_type: ";
    rosidl_generator_traits::value_to_yaml(msg.uav_type, out);
    out << "\n";
  }

  // member: load_type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "load_type: ";
    rosidl_generator_traits::value_to_yaml(msg.load_type, out);
    out << "\n";
  }

  // member: temporal_type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "temporal_type: ";
    rosidl_generator_traits::value_to_yaml(msg.temporal_type, out);
    out << "\n";
  }

  // member: task_pre
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.task_pre.size() == 0) {
      out << "task_pre: []\n";
    } else {
      out << "task_pre:\n";
      for (auto item : msg.task_pre) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: task_after
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.task_after.size() == 0) {
      out << "task_after: []\n";
    } else {
      out << "task_after:\n";
      for (auto item : msg.task_after) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: pos
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.pos.size() == 0) {
      out << "pos: []\n";
    } else {
      out << "pos:\n";
      for (auto item : msg.pos) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: reward
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "reward: ";
    rosidl_generator_traits::value_to_yaml(msg.reward, out);
    out << "\n";
  }

  // member: duration
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "duration: ";
    rosidl_generator_traits::value_to_yaml(msg.duration, out);
    out << "\n";
  }

  // member: start_deadline
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "start_deadline: ";
    rosidl_generator_traits::value_to_yaml(msg.start_deadline, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Task & msg, bool use_flow_style = false)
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
  const cbba_interfaces::msg::Task & msg,
  std::ostream & out, size_t indentation = 0)
{
  cbba_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cbba_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const cbba_interfaces::msg::Task & msg)
{
  return cbba_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cbba_interfaces::msg::Task>()
{
  return "cbba_interfaces::msg::Task";
}

template<>
inline const char * name<cbba_interfaces::msg::Task>()
{
  return "cbba_interfaces/msg/Task";
}

template<>
struct has_fixed_size<cbba_interfaces::msg::Task>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cbba_interfaces::msg::Task>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cbba_interfaces::msg::Task>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CBBA_INTERFACES__MSG__DETAIL__TASK__TRAITS_HPP_
