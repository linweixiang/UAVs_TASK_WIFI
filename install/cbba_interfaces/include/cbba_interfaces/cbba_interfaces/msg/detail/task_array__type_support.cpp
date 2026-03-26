// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from cbba_interfaces:msg/TaskArray.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "cbba_interfaces/msg/detail/task_array__struct.hpp"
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

void TaskArray_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) cbba_interfaces::msg::TaskArray(_init);
}

void TaskArray_fini_function(void * message_memory)
{
  auto typed_message = static_cast<cbba_interfaces::msg::TaskArray *>(message_memory);
  typed_message->~TaskArray();
}

size_t size_function__TaskArray__tasks(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<cbba_interfaces::msg::Task> *>(untyped_member);
  return member->size();
}

const void * get_const_function__TaskArray__tasks(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<cbba_interfaces::msg::Task> *>(untyped_member);
  return &member[index];
}

void * get_function__TaskArray__tasks(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<cbba_interfaces::msg::Task> *>(untyped_member);
  return &member[index];
}

void fetch_function__TaskArray__tasks(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const cbba_interfaces::msg::Task *>(
    get_const_function__TaskArray__tasks(untyped_member, index));
  auto & value = *reinterpret_cast<cbba_interfaces::msg::Task *>(untyped_value);
  value = item;
}

void assign_function__TaskArray__tasks(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<cbba_interfaces::msg::Task *>(
    get_function__TaskArray__tasks(untyped_member, index));
  const auto & value = *reinterpret_cast<const cbba_interfaces::msg::Task *>(untyped_value);
  item = value;
}

void resize_function__TaskArray__tasks(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<cbba_interfaces::msg::Task> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember TaskArray_message_member_array[1] = {
  {
    "tasks",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<cbba_interfaces::msg::Task>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces::msg::TaskArray, tasks),  // bytes offset in struct
    nullptr,  // default value
    size_function__TaskArray__tasks,  // size() function pointer
    get_const_function__TaskArray__tasks,  // get_const(index) function pointer
    get_function__TaskArray__tasks,  // get(index) function pointer
    fetch_function__TaskArray__tasks,  // fetch(index, &value) function pointer
    assign_function__TaskArray__tasks,  // assign(index, value) function pointer
    resize_function__TaskArray__tasks  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers TaskArray_message_members = {
  "cbba_interfaces::msg",  // message namespace
  "TaskArray",  // message name
  1,  // number of fields
  sizeof(cbba_interfaces::msg::TaskArray),
  TaskArray_message_member_array,  // message members
  TaskArray_init_function,  // function to initialize message memory (memory has to be allocated)
  TaskArray_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t TaskArray_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &TaskArray_message_members,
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
get_message_type_support_handle<cbba_interfaces::msg::TaskArray>()
{
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::TaskArray_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, cbba_interfaces, msg, TaskArray)() {
  return &::cbba_interfaces::msg::rosidl_typesupport_introspection_cpp::TaskArray_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
