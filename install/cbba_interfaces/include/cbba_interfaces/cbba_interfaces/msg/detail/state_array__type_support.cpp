// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from cbba_interfaces:msg/StateArray.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "cbba_interfaces/msg/detail/state_array__struct.hpp"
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

void StateArray_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) cbba_interfaces::msg::StateArray(_init);
}

void StateArray_fini_function(void * message_memory)
{
  auto typed_message = static_cast<cbba_interfaces::msg::StateArray *>(message_memory);
  typed_message->~StateArray();
}

size_t size_function__StateArray__states(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<cbba_interfaces::msg::State> *>(untyped_member);
  return member->size();
}

const void * get_const_function__StateArray__states(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<cbba_interfaces::msg::State> *>(untyped_member);
  return &member[index];
}

void * get_function__StateArray__states(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<cbba_interfaces::msg::State> *>(untyped_member);
  return &member[index];
}

void fetch_function__StateArray__states(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const cbba_interfaces::msg::State *>(
    get_const_function__StateArray__states(untyped_member, index));
  auto & value = *reinterpret_cast<cbba_interfaces::msg::State *>(untyped_value);
  value = item;
}

void assign_function__StateArray__states(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<cbba_interfaces::msg::State *>(
    get_function__StateArray__states(untyped_member, index));
  const auto & value = *reinterpret_cast<const cbba_interfaces::msg::State *>(untyped_value);
  item = value;
}

void resize_function__StateArray__states(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<cbba_interfaces::msg::State> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember StateArray_message_member_array[1] = {
  {
    "states",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<cbba_interfaces::msg::State>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::StateArray, states),  // bytes offset in struct
    nullptr,  // default value
    size_function__StateArray__states,  // size() function pointer
    get_const_function__StateArray__states,  // get_const(index) function pointer
    get_function__StateArray__states,  // get(index) function pointer
    fetch_function__StateArray__states,  // fetch(index, &value) function pointer
    assign_function__StateArray__states,  // assign(index, value) function pointer
    resize_function__StateArray__states  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers StateArray_message_members = {
  "cbba_interfaces::msg",  // message namespace
  "StateArray",  // message name
  1,  // number of fields
  sizeof(cbba_interfaces::msg::StateArray),
  StateArray_message_member_array,  // message members
  StateArray_init_function,  // function to initialize message memory (memory has to be allocated)
  StateArray_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t StateArray_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &StateArray_message_members,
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
get_message_type_support_handle<cbba_interfaces::msg::StateArray>()
{
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::StateArray_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, cbba_interfaces, msg, StateArray)() {
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::StateArray_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
