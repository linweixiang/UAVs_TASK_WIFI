// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from cbba_interfaces:msg/CPPStateArray.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "cbba_interfaces/msg/detail/cpp_state_array__struct.hpp"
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

void CPPStateArray_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) cbba_interfaces::msg::CPPStateArray(_init);
}

void CPPStateArray_fini_function(void * message_memory)
{
  auto typed_message = static_cast<cbba_interfaces::msg::CPPStateArray *>(message_memory);
  typed_message->~CPPStateArray();
}

size_t size_function__CPPStateArray__cpp_states(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<cbba_interfaces::msg::CPPState> *>(untyped_member);
  return member->size();
}

const void * get_const_function__CPPStateArray__cpp_states(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<cbba_interfaces::msg::CPPState> *>(untyped_member);
  return &member[index];
}

void * get_function__CPPStateArray__cpp_states(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<cbba_interfaces::msg::CPPState> *>(untyped_member);
  return &member[index];
}

void fetch_function__CPPStateArray__cpp_states(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const cbba_interfaces::msg::CPPState *>(
    get_const_function__CPPStateArray__cpp_states(untyped_member, index));
  auto & value = *reinterpret_cast<cbba_interfaces::msg::CPPState *>(untyped_value);
  value = item;
}

void assign_function__CPPStateArray__cpp_states(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<cbba_interfaces::msg::CPPState *>(
    get_function__CPPStateArray__cpp_states(untyped_member, index));
  const auto & value = *reinterpret_cast<const cbba_interfaces::msg::CPPState *>(untyped_value);
  item = value;
}

void resize_function__CPPStateArray__cpp_states(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<cbba_interfaces::msg::CPPState> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember CPPStateArray_message_member_array[1] = {
  {
    "cpp_states",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<cbba_interfaces::msg::CPPState>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::CPPStateArray, cpp_states),  // bytes offset in struct
    nullptr,  // default value
    size_function__CPPStateArray__cpp_states,  // size() function pointer
    get_const_function__CPPStateArray__cpp_states,  // get_const(index) function pointer
    get_function__CPPStateArray__cpp_states,  // get(index) function pointer
    fetch_function__CPPStateArray__cpp_states,  // fetch(index, &value) function pointer
    assign_function__CPPStateArray__cpp_states,  // assign(index, value) function pointer
    resize_function__CPPStateArray__cpp_states  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers CPPStateArray_message_members = {
  "cbba_interfaces::msg",  // message namespace
  "CPPStateArray",  // message name
  1,  // number of fields
  sizeof(cbba_interfaces::msg::CPPStateArray),
  CPPStateArray_message_member_array,  // message members
  CPPStateArray_init_function,  // function to initialize message memory (memory has to be allocated)
  CPPStateArray_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t CPPStateArray_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &CPPStateArray_message_members,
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
get_message_type_support_handle<cbba_interfaces::msg::CPPStateArray>()
{
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::CPPStateArray_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, cbba_interfaces, msg, CPPStateArray)() {
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::CPPStateArray_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
