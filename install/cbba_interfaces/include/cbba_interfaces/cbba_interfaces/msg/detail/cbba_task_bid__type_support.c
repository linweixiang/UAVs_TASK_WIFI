// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from cbba_interfaces:msg/CBBATaskBid.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "cbba_interfaces/msg/detail/cbba_task_bid__rosidl_typesupport_introspection_c.h"
#include "cbba_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "cbba_interfaces/msg/detail/cbba_task_bid__functions.h"
#include "cbba_interfaces/msg/detail/cbba_task_bid__struct.h"


// Include directives for member types
// Member `zj`
// Member `yj`
// Member `dtj`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  cbba_interfaces__msg__CBBATaskBid__init(message_memory);
}

void cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_fini_function(void * message_memory)
{
  cbba_interfaces__msg__CBBATaskBid__fini(message_memory);
}

size_t cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__size_function__CBBATaskBid__zj(
  const void * untyped_member)
{
  const rosidl_runtime_c__int32__Sequence * member =
    (const rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return member->size;
}

const void * cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_const_function__CBBATaskBid__zj(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__int32__Sequence * member =
    (const rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return &member->data[index];
}

void * cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_function__CBBATaskBid__zj(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__int32__Sequence * member =
    (rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return &member->data[index];
}

void cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__fetch_function__CBBATaskBid__zj(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const int32_t * item =
    ((const int32_t *)
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_const_function__CBBATaskBid__zj(untyped_member, index));
  int32_t * value =
    (int32_t *)(untyped_value);
  *value = *item;
}

void cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__assign_function__CBBATaskBid__zj(
  void * untyped_member, size_t index, const void * untyped_value)
{
  int32_t * item =
    ((int32_t *)
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_function__CBBATaskBid__zj(untyped_member, index));
  const int32_t * value =
    (const int32_t *)(untyped_value);
  *item = *value;
}

bool cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__resize_function__CBBATaskBid__zj(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__int32__Sequence * member =
    (rosidl_runtime_c__int32__Sequence *)(untyped_member);
  rosidl_runtime_c__int32__Sequence__fini(member);
  return rosidl_runtime_c__int32__Sequence__init(member, size);
}

size_t cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__size_function__CBBATaskBid__yj(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_const_function__CBBATaskBid__yj(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_function__CBBATaskBid__yj(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__fetch_function__CBBATaskBid__yj(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_const_function__CBBATaskBid__yj(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__assign_function__CBBATaskBid__yj(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_function__CBBATaskBid__yj(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__resize_function__CBBATaskBid__yj(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__size_function__CBBATaskBid__dtj(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_const_function__CBBATaskBid__dtj(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_function__CBBATaskBid__dtj(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__fetch_function__CBBATaskBid__dtj(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_const_function__CBBATaskBid__dtj(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__assign_function__CBBATaskBid__dtj(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_function__CBBATaskBid__dtj(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__resize_function__CBBATaskBid__dtj(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_message_member_array[4] = {
  {
    "task_id",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__CBBATaskBid, task_id),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "zj",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__CBBATaskBid, zj),  // bytes offset in struct
    NULL,  // default value
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__size_function__CBBATaskBid__zj,  // size() function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_const_function__CBBATaskBid__zj,  // get_const(index) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_function__CBBATaskBid__zj,  // get(index) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__fetch_function__CBBATaskBid__zj,  // fetch(index, &value) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__assign_function__CBBATaskBid__zj,  // assign(index, value) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__resize_function__CBBATaskBid__zj  // resize(index) function pointer
  },
  {
    "yj",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__CBBATaskBid, yj),  // bytes offset in struct
    NULL,  // default value
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__size_function__CBBATaskBid__yj,  // size() function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_const_function__CBBATaskBid__yj,  // get_const(index) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_function__CBBATaskBid__yj,  // get(index) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__fetch_function__CBBATaskBid__yj,  // fetch(index, &value) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__assign_function__CBBATaskBid__yj,  // assign(index, value) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__resize_function__CBBATaskBid__yj  // resize(index) function pointer
  },
  {
    "dtj",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__CBBATaskBid, dtj),  // bytes offset in struct
    NULL,  // default value
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__size_function__CBBATaskBid__dtj,  // size() function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_const_function__CBBATaskBid__dtj,  // get_const(index) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__get_function__CBBATaskBid__dtj,  // get(index) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__fetch_function__CBBATaskBid__dtj,  // fetch(index, &value) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__assign_function__CBBATaskBid__dtj,  // assign(index, value) function pointer
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__resize_function__CBBATaskBid__dtj  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_message_members = {
  "cbba_interfaces__msg",  // message namespace
  "CBBATaskBid",  // message name
  4,  // number of fields
  sizeof(cbba_interfaces__msg__CBBATaskBid),
  cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_message_member_array,  // message members
  cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_init_function,  // function to initialize message memory (memory has to be allocated)
  cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_message_type_support_handle = {
  0,
  &cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_cbba_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cbba_interfaces, msg, CBBATaskBid)() {
  if (!cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_message_type_support_handle.typesupport_identifier) {
    cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &cbba_interfaces__msg__CBBATaskBid__rosidl_typesupport_introspection_c__CBBATaskBid_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
