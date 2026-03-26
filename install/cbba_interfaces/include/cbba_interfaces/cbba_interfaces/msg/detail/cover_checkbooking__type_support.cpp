// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from cbba_interfaces:msg/CoverCheckbooking.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "cbba_interfaces/msg/detail/cover_checkbooking__struct.hpp"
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

void CoverCheckbooking_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) cbba_interfaces::msg::CoverCheckbooking(_init);
}

void CoverCheckbooking_fini_function(void * message_memory)
{
  auto typed_message = static_cast<cbba_interfaces::msg::CoverCheckbooking *>(message_memory);
  typed_message->~CoverCheckbooking();
}

size_t size_function__CoverCheckbooking__grid_indices(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return member->size();
}

const void * get_const_function__CoverCheckbooking__grid_indices(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void * get_function__CoverCheckbooking__grid_indices(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  return &member[index];
}

void fetch_function__CoverCheckbooking__grid_indices(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const int32_t *>(
    get_const_function__CoverCheckbooking__grid_indices(untyped_member, index));
  auto & value = *reinterpret_cast<int32_t *>(untyped_value);
  value = item;
}

void assign_function__CoverCheckbooking__grid_indices(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<int32_t *>(
    get_function__CoverCheckbooking__grid_indices(untyped_member, index));
  const auto & value = *reinterpret_cast<const int32_t *>(untyped_value);
  item = value;
}

void resize_function__CoverCheckbooking__grid_indices(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<int32_t> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember CoverCheckbooking_message_member_array[4] = {
  {
    "seq_id",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CoverCheckbooking, seq_id),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "uav_id",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CoverCheckbooking, uav_id),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "timestamp",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CoverCheckbooking, timestamp),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "grid_indices",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CoverCheckbooking, grid_indices),  // bytes offset in struct
    nullptr,  // default value
    size_function__CoverCheckbooking__grid_indices,  // size() function pointer
    get_const_function__CoverCheckbooking__grid_indices,  // get_const(index) function pointer
    get_function__CoverCheckbooking__grid_indices,  // get(index) function pointer
    fetch_function__CoverCheckbooking__grid_indices,  // fetch(index, &value) function pointer
    assign_function__CoverCheckbooking__grid_indices,  // assign(index, value) function pointer
    resize_function__CoverCheckbooking__grid_indices  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers CoverCheckbooking_message_members = {
  "cbba_interfaces::msg",  // message namespace
  "CoverCheckbooking",  // message name
  4,  // number of fields
  sizeof(cbba_interfaces::msg::CoverCheckbooking),
  CoverCheckbooking_message_member_array,  // message members
  CoverCheckbooking_init_function,  // function to initialize message memory (memory has to be allocated)
  CoverCheckbooking_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t CoverCheckbooking_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &CoverCheckbooking_message_members,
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
get_message_type_support_handle<cbba_interfaces::msg::CoverCheckbooking>()
{
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::CoverCheckbooking_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, cbba_interfaces, msg, CoverCheckbooking)() {
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::CoverCheckbooking_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
