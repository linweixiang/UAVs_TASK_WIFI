// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from cbba_interfaces:msg/CBBAResult.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "cbba_interfaces/msg/detail/cbba_result__struct.hpp"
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

void CBBAResult_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) cbba_interfaces::msg::CBBAResult(_init);
}

void CBBAResult_fini_function(void * message_memory)
{
  auto typed_message = static_cast<cbba_interfaces::msg::CBBAResult *>(message_memory);
  typed_message->~CBBAResult();
}

size_t size_function__CBBAResult__task_bid_list(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<cbba_interfaces::msg::CBBATaskBid> *>(untyped_member);
  return member->size();
}

const void * get_const_function__CBBAResult__task_bid_list(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<cbba_interfaces::msg::CBBATaskBid> *>(untyped_member);
  return &member[index];
}

void * get_function__CBBAResult__task_bid_list(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<cbba_interfaces::msg::CBBATaskBid> *>(untyped_member);
  return &member[index];
}

void fetch_function__CBBAResult__task_bid_list(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const cbba_interfaces::msg::CBBATaskBid *>(
    get_const_function__CBBAResult__task_bid_list(untyped_member, index));
  auto & value = *reinterpret_cast<cbba_interfaces::msg::CBBATaskBid *>(untyped_value);
  value = item;
}

void assign_function__CBBAResult__task_bid_list(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<cbba_interfaces::msg::CBBATaskBid *>(
    get_function__CBBAResult__task_bid_list(untyped_member, index));
  const auto & value = *reinterpret_cast<const cbba_interfaces::msg::CBBATaskBid *>(untyped_value);
  item = value;
}

void resize_function__CBBAResult__task_bid_list(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<cbba_interfaces::msg::CBBATaskBid> *>(untyped_member);
  member->resize(size);
}

size_t size_function__CBBAResult__pi(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return member->size();
}

const void * get_const_function__CBBAResult__pi(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void * get_function__CBBAResult__pi(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void fetch_function__CBBAResult__pi(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const int32_t *>(
    get_const_function__CBBAResult__pi(untyped_member, index));
  auto & value = *reinterpret_cast<int32_t *>(untyped_value);
  value = item;
}

void assign_function__CBBAResult__pi(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<int32_t *>(
    get_function__CBBAResult__pi(untyped_member, index));
  const auto & value = *reinterpret_cast<const int32_t *>(untyped_value);
  item = value;
}

void resize_function__CBBAResult__pi(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember CBBAResult_message_member_array[4] = {
  {
    "agent_id",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CBBAResult, agent_id),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "is_converge",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CBBAResult, is_converge),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "task_bid_list",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<cbba_interfaces::msg::CBBATaskBid>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CBBAResult, task_bid_list),  // bytes offset in struct
    nullptr,  // default value
    size_function__CBBAResult__task_bid_list,  // size() function pointer
    get_const_function__CBBAResult__task_bid_list,  // get_const(index) function pointer
    get_function__CBBAResult__task_bid_list,  // get(index) function pointer
    fetch_function__CBBAResult__task_bid_list,  // fetch(index, &value) function pointer
    assign_function__CBBAResult__task_bid_list,  // assign(index, value) function pointer
    resize_function__CBBAResult__task_bid_list  // resize(index) function pointer
  },
  {
    "pi",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CBBAResult, pi),  // bytes offset in struct
    nullptr,  // default value
    size_function__CBBAResult__pi,  // size() function pointer
    get_const_function__CBBAResult__pi,  // get_const(index) function pointer
    get_function__CBBAResult__pi,  // get(index) function pointer
    fetch_function__CBBAResult__pi,  // fetch(index, &value) function pointer
    assign_function__CBBAResult__pi,  // assign(index, value) function pointer
    resize_function__CBBAResult__pi  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers CBBAResult_message_members = {
  "cbba_interfaces::msg",  // message namespace
  "CBBAResult",  // message name
  4,  // number of fields
  sizeof(cbba_interfaces::msg::CBBAResult),
  CBBAResult_message_member_array,  // message members
  CBBAResult_init_function,  // function to initialize message memory (memory has to be allocated)
  CBBAResult_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t CBBAResult_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &CBBAResult_message_members,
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
get_message_type_support_handle<cbba_interfaces::msg::CBBAResult>()
{
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::CBBAResult_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, cbba_interfaces, msg, CBBAResult)() {
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::CBBAResult_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
