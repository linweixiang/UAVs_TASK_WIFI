// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from cbba_interfaces:msg/CBBATaskBid.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "cbba_interfaces/msg/detail/cbba_task_bid__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace cbba_interfaces
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void CBBATaskBid_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) cbba_interfaces::msg::CBBATaskBid(_init);
}

void CBBATaskBid_fini_function(void * message_memory)
{
  auto typed_message = static_cast<cbba_interfaces::msg::CBBATaskBid *>(message_memory);
  typed_message->~CBBATaskBid();
}

size_t size_function__CBBATaskBid__zj(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return member->size();
}

const void * get_const_function__CBBATaskBid__zj(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void * get_function__CBBATaskBid__zj(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void fetch_function__CBBATaskBid__zj(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const int32_t *>(
    get_const_function__CBBATaskBid__zj(untyped_member, index));
  auto & value = *reinterpret_cast<int32_t *>(untyped_value);
  value = item;
}

void assign_function__CBBATaskBid__zj(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<int32_t *>(
    get_function__CBBATaskBid__zj(untyped_member, index));
  const auto & value = *reinterpret_cast<const int32_t *>(untyped_value);
  item = value;
}

void resize_function__CBBATaskBid__zj(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  member->resize(size);
}

size_t size_function__CBBATaskBid__yj(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__CBBATaskBid__yj(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__CBBATaskBid__yj(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__CBBATaskBid__yj(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__CBBATaskBid__yj(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__CBBATaskBid__yj(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__CBBATaskBid__yj(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__CBBATaskBid__yj(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

size_t size_function__CBBATaskBid__dtj(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__CBBATaskBid__dtj(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__CBBATaskBid__dtj(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__CBBATaskBid__dtj(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__CBBATaskBid__dtj(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__CBBATaskBid__dtj(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__CBBATaskBid__dtj(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__CBBATaskBid__dtj(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember CBBATaskBid_message_member_array[4] = {
  {
    "task_id",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CBBATaskBid, task_id),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "zj",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CBBATaskBid, zj),  // bytes offset in struct
    nullptr,  // default value
    size_function__CBBATaskBid__zj,  // size() function pointer
    get_const_function__CBBATaskBid__zj,  // get_const(index) function pointer
    get_function__CBBATaskBid__zj,  // get(index) function pointer
    fetch_function__CBBATaskBid__zj,  // fetch(index, &value) function pointer
    assign_function__CBBATaskBid__zj,  // assign(index, value) function pointer
    resize_function__CBBATaskBid__zj  // resize(index) function pointer
  },
  {
    "yj",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CBBATaskBid, yj),  // bytes offset in struct
    nullptr,  // default value
    size_function__CBBATaskBid__yj,  // size() function pointer
    get_const_function__CBBATaskBid__yj,  // get_const(index) function pointer
    get_function__CBBATaskBid__yj,  // get(index) function pointer
    fetch_function__CBBATaskBid__yj,  // fetch(index, &value) function pointer
    assign_function__CBBATaskBid__yj,  // assign(index, value) function pointer
    resize_function__CBBATaskBid__yj  // resize(index) function pointer
  },
  {
    "dtj",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CBBATaskBid, dtj),  // bytes offset in struct
    nullptr,  // default value
    size_function__CBBATaskBid__dtj,  // size() function pointer
    get_const_function__CBBATaskBid__dtj,  // get_const(index) function pointer
    get_function__CBBATaskBid__dtj,  // get(index) function pointer
    fetch_function__CBBATaskBid__dtj,  // fetch(index, &value) function pointer
    assign_function__CBBATaskBid__dtj,  // assign(index, value) function pointer
    resize_function__CBBATaskBid__dtj  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers CBBATaskBid_message_members = {
  "cbba_interfaces::msg",  // message namespace
  "CBBATaskBid",  // message name
  4,  // number of fields
  sizeof(cbba_interfaces::msg::CBBATaskBid),
  CBBATaskBid_message_member_array,  // message members
  CBBATaskBid_init_function,  // function to initialize message memory (memory has to be allocated)
  CBBATaskBid_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t CBBATaskBid_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &CBBATaskBid_message_members,
  get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace cbba_interfaces


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<cbba_interfaces::msg::CBBATaskBid>()
{
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::CBBATaskBid_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, cbba_interfaces, msg, CBBATaskBid)() {
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::CBBATaskBid_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
