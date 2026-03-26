// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from cbba_interfaces:msg/CBBAState.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "cbba_interfaces/msg/detail/cbba_state__rosidl_typesupport_introspection_c.h"
#include "cbba_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "cbba_interfaces/msg/detail/cbba_state__functions.h"
#include "cbba_interfaces/msg/detail/cbba_state__struct.h"


// Include directives for member types
// Member `task_bid_list`
#include "cbba_interfaces/msg/cbba_task_bid.h"
// Member `task_bid_list`
#include "cbba_interfaces/msg/detail/cbba_task_bid__rosidl_typesupport_introspection_c.h"
// Member `uav_timestamp_list`
#include "cbba_interfaces/msg/cbba_time_stamp.h"
// Member `uav_timestamp_list`
#include "cbba_interfaces/msg/detail/cbba_time_stamp__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  cbba_interfaces__msg__CBBAState__init(message_memory);
}

void cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_fini_function(void * message_memory)
{
  cbba_interfaces__msg__CBBAState__fini(message_memory);
}

size_t cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__size_function__CBBAState__task_bid_list(
  const void * untyped_member)
{
  const cbba_interfaces__msg__CBBATaskBid__Sequence * member =
    (const cbba_interfaces__msg__CBBATaskBid__Sequence *)(untyped_member);
  return member->size;
}

const void * cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_const_function__CBBAState__task_bid_list(
  const void * untyped_member, size_t index)
{
  const cbba_interfaces__msg__CBBATaskBid__Sequence * member =
    (const cbba_interfaces__msg__CBBATaskBid__Sequence *)(untyped_member);
  return &member->data[index];
}

void * cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_function__CBBAState__task_bid_list(
  void * untyped_member, size_t index)
{
  cbba_interfaces__msg__CBBATaskBid__Sequence * member =
    (cbba_interfaces__msg__CBBATaskBid__Sequence *)(untyped_member);
  return &member->data[index];
}

void cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__fetch_function__CBBAState__task_bid_list(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const cbba_interfaces__msg__CBBATaskBid * item =
    ((const cbba_interfaces__msg__CBBATaskBid *)
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_const_function__CBBAState__task_bid_list(untyped_member, index));
  cbba_interfaces__msg__CBBATaskBid * value =
    (cbba_interfaces__msg__CBBATaskBid *)(untyped_value);
  *value = *item;
}

void cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__assign_function__CBBAState__task_bid_list(
  void * untyped_member, size_t index, const void * untyped_value)
{
  cbba_interfaces__msg__CBBATaskBid * item =
    ((cbba_interfaces__msg__CBBATaskBid *)
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_function__CBBAState__task_bid_list(untyped_member, index));
  const cbba_interfaces__msg__CBBATaskBid * value =
    (const cbba_interfaces__msg__CBBATaskBid *)(untyped_value);
  *item = *value;
}

bool cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__resize_function__CBBAState__task_bid_list(
  void * untyped_member, size_t size)
{
  cbba_interfaces__msg__CBBATaskBid__Sequence * member =
    (cbba_interfaces__msg__CBBATaskBid__Sequence *)(untyped_member);
  cbba_interfaces__msg__CBBATaskBid__Sequence__fini(member);
  return cbba_interfaces__msg__CBBATaskBid__Sequence__init(member, size);
}

size_t cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__size_function__CBBAState__uav_timestamp_list(
  const void * untyped_member)
{
  const cbba_interfaces__msg__CBBATimeStamp__Sequence * member =
    (const cbba_interfaces__msg__CBBATimeStamp__Sequence *)(untyped_member);
  return member->size;
}

const void * cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_const_function__CBBAState__uav_timestamp_list(
  const void * untyped_member, size_t index)
{
  const cbba_interfaces__msg__CBBATimeStamp__Sequence * member =
    (const cbba_interfaces__msg__CBBATimeStamp__Sequence *)(untyped_member);
  return &member->data[index];
}

void * cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_function__CBBAState__uav_timestamp_list(
  void * untyped_member, size_t index)
{
  cbba_interfaces__msg__CBBATimeStamp__Sequence * member =
    (cbba_interfaces__msg__CBBATimeStamp__Sequence *)(untyped_member);
  return &member->data[index];
}

void cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__fetch_function__CBBAState__uav_timestamp_list(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const cbba_interfaces__msg__CBBATimeStamp * item =
    ((const cbba_interfaces__msg__CBBATimeStamp *)
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_const_function__CBBAState__uav_timestamp_list(untyped_member, index));
  cbba_interfaces__msg__CBBATimeStamp * value =
    (cbba_interfaces__msg__CBBATimeStamp *)(untyped_value);
  *value = *item;
}

void cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__assign_function__CBBAState__uav_timestamp_list(
  void * untyped_member, size_t index, const void * untyped_value)
{
  cbba_interfaces__msg__CBBATimeStamp * item =
    ((cbba_interfaces__msg__CBBATimeStamp *)
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_function__CBBAState__uav_timestamp_list(untyped_member, index));
  const cbba_interfaces__msg__CBBATimeStamp * value =
    (const cbba_interfaces__msg__CBBATimeStamp *)(untyped_value);
  *item = *value;
}

bool cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__resize_function__CBBAState__uav_timestamp_list(
  void * untyped_member, size_t size)
{
  cbba_interfaces__msg__CBBATimeStamp__Sequence * member =
    (cbba_interfaces__msg__CBBATimeStamp__Sequence *)(untyped_member);
  cbba_interfaces__msg__CBBATimeStamp__Sequence__fini(member);
  return cbba_interfaces__msg__CBBATimeStamp__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_message_member_array[5] = {
  {
    "agent_id",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__CBBAState, agent_id),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "timestamp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__CBBAState, timestamp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "is_converged",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__CBBAState, is_converged),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "task_bid_list",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__CBBAState, task_bid_list),  // bytes offset in struct
    NULL,  // default value
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__size_function__CBBAState__task_bid_list,  // size() function pointer
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_const_function__CBBAState__task_bid_list,  // get_const(index) function pointer
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_function__CBBAState__task_bid_list,  // get(index) function pointer
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__fetch_function__CBBAState__task_bid_list,  // fetch(index, &value) function pointer
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__assign_function__CBBAState__task_bid_list,  // assign(index, value) function pointer
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__resize_function__CBBAState__task_bid_list  // resize(index) function pointer
  },
  {
    "uav_timestamp_list",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__CBBAState, uav_timestamp_list),  // bytes offset in struct
    NULL,  // default value
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__size_function__CBBAState__uav_timestamp_list,  // size() function pointer
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_const_function__CBBAState__uav_timestamp_list,  // get_const(index) function pointer
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__get_function__CBBAState__uav_timestamp_list,  // get(index) function pointer
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__fetch_function__CBBAState__uav_timestamp_list,  // fetch(index, &value) function pointer
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__assign_function__CBBAState__uav_timestamp_list,  // assign(index, value) function pointer
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__resize_function__CBBAState__uav_timestamp_list  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_message_members = {
  "cbba_interfaces__msg",  // message namespace
  "CBBAState",  // message name
  5,  // number of fields
  sizeof(cbba_interfaces__msg__CBBAState),
  cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_message_member_array,  // message members
  cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_init_function,  // function to initialize message memory (memory has to be allocated)
  cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_message_type_support_handle = {
  0,
  &cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_cbba_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cbba_interfaces, msg, CBBAState)() {
  cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_message_member_array[3].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cbba_interfaces, msg, CBBATaskBid)();
  cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_message_member_array[4].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cbba_interfaces, msg, CBBATimeStamp)();
  if (!cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_message_type_support_handle.typesupport_identifier) {
    cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &cbba_interfaces__msg__CBBAState__rosidl_typesupport_introspection_c__CBBAState_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
