// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from cbba_interfaces:msg/Task.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "cbba_interfaces/msg/detail/task__rosidl_typesupport_introspection_c.h"
#include "cbba_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "cbba_interfaces/msg/detail/task__functions.h"
#include "cbba_interfaces/msg/detail/task__struct.h"


// Include directives for member types
// Member `task_pre`
// Member `task_after`
// Member `pos`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  cbba_interfaces__msg__Task__init(message_memory);
}

void cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_fini_function(void * message_memory)
{
  cbba_interfaces__msg__Task__fini(message_memory);
}

size_t cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__size_function__Task__task_pre(
  const void * untyped_member)
{
  const rosidl_runtime_c__int32__Sequence * member =
    (const rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return member->size;
}

const void * cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_const_function__Task__task_pre(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__int32__Sequence * member =
    (const rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return &member->data[index];
}

void * cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_function__Task__task_pre(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__int32__Sequence * member =
    (rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return &member->data[index];
}

void cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__fetch_function__Task__task_pre(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const int32_t * item =
    ((const int32_t *)
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_const_function__Task__task_pre(untyped_member, index));
  int32_t * value =
    (int32_t *)(untyped_value);
  *value = *item;
}

void cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__assign_function__Task__task_pre(
  void * untyped_member, size_t index, const void * untyped_value)
{
  int32_t * item =
    ((int32_t *)
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_function__Task__task_pre(untyped_member, index));
  const int32_t * value =
    (const int32_t *)(untyped_value);
  *item = *value;
}

bool cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__resize_function__Task__task_pre(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__int32__Sequence * member =
    (rosidl_runtime_c__int32__Sequence *)(untyped_member);
  rosidl_runtime_c__int32__Sequence__fini(member);
  return rosidl_runtime_c__int32__Sequence__init(member, size);
}

size_t cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__size_function__Task__task_after(
  const void * untyped_member)
{
  const rosidl_runtime_c__int32__Sequence * member =
    (const rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return member->size;
}

const void * cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_const_function__Task__task_after(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__int32__Sequence * member =
    (const rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return &member->data[index];
}

void * cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_function__Task__task_after(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__int32__Sequence * member =
    (rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return &member->data[index];
}

void cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__fetch_function__Task__task_after(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const int32_t * item =
    ((const int32_t *)
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_const_function__Task__task_after(untyped_member, index));
  int32_t * value =
    (int32_t *)(untyped_value);
  *value = *item;
}

void cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__assign_function__Task__task_after(
  void * untyped_member, size_t index, const void * untyped_value)
{
  int32_t * item =
    ((int32_t *)
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_function__Task__task_after(untyped_member, index));
  const int32_t * value =
    (const int32_t *)(untyped_value);
  *item = *value;
}

bool cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__resize_function__Task__task_after(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__int32__Sequence * member =
    (rosidl_runtime_c__int32__Sequence *)(untyped_member);
  rosidl_runtime_c__int32__Sequence__fini(member);
  return rosidl_runtime_c__int32__Sequence__init(member, size);
}

size_t cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__size_function__Task__pos(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_const_function__Task__pos(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_function__Task__pos(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__fetch_function__Task__pos(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_const_function__Task__pos(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__assign_function__Task__pos(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_function__Task__pos(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__resize_function__Task__pos(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_message_member_array[11] = {
  {
    "id",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__Task, id),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "area_type",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__Task, area_type),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "uav_type",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__Task, uav_type),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "load_type",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__Task, load_type),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "temporal_type",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__Task, temporal_type),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "task_pre",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__Task, task_pre),  // bytes offset in struct
    NULL,  // default value
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__size_function__Task__task_pre,  // size() function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_const_function__Task__task_pre,  // get_const(index) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_function__Task__task_pre,  // get(index) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__fetch_function__Task__task_pre,  // fetch(index, &value) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__assign_function__Task__task_pre,  // assign(index, value) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__resize_function__Task__task_pre  // resize(index) function pointer
  },
  {
    "task_after",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__Task, task_after),  // bytes offset in struct
    NULL,  // default value
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__size_function__Task__task_after,  // size() function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_const_function__Task__task_after,  // get_const(index) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_function__Task__task_after,  // get(index) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__fetch_function__Task__task_after,  // fetch(index, &value) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__assign_function__Task__task_after,  // assign(index, value) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__resize_function__Task__task_after  // resize(index) function pointer
  },
  {
    "pos",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__Task, pos),  // bytes offset in struct
    NULL,  // default value
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__size_function__Task__pos,  // size() function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_const_function__Task__pos,  // get_const(index) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__get_function__Task__pos,  // get(index) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__fetch_function__Task__pos,  // fetch(index, &value) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__assign_function__Task__pos,  // assign(index, value) function pointer
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__resize_function__Task__pos  // resize(index) function pointer
  },
  {
    "reward",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__Task, reward),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "duration",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__Task, duration),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "start_deadline",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__Task, start_deadline),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_message_members = {
  "cbba_interfaces__msg",  // message namespace
  "Task",  // message name
  11,  // number of fields
  sizeof(cbba_interfaces__msg__Task),
  cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_message_member_array,  // message members
  cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_init_function,  // function to initialize message memory (memory has to be allocated)
  cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_message_type_support_handle = {
  0,
  &cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_cbba_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cbba_interfaces, msg, Task)() {
  if (!cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_message_type_support_handle.typesupport_identifier) {
    cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &cbba_interfaces__msg__Task__rosidl_typesupport_introspection_c__Task_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
