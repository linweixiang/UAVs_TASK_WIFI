// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from cbba_interfaces:msg/CBBAStateArray.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "cbba_interfaces/msg/detail/cbba_state_array__rosidl_typesupport_introspection_c.h"
#include "cbba_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "cbba_interfaces/msg/detail/cbba_state_array__functions.h"
#include "cbba_interfaces/msg/detail/cbba_state_array__struct.h"


// Include directives for member types
// Member `cbba_states`
#include "cbba_interfaces/msg/cbba_state.h"
// Member `cbba_states`
#include "cbba_interfaces/msg/detail/cbba_state__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  cbba_interfaces__msg__CBBAStateArray__init(message_memory);
}

void cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_fini_function(void * message_memory)
{
  cbba_interfaces__msg__CBBAStateArray__fini(message_memory);
}

size_t cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__size_function__CBBAStateArray__cbba_states(
  const void * untyped_member)
{
  const cbba_interfaces__msg__CBBAState__Sequence * member =
    (const cbba_interfaces__msg__CBBAState__Sequence *)(untyped_member);
  return member->size;
}

const void * cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__get_const_function__CBBAStateArray__cbba_states(
  const void * untyped_member, size_t index)
{
  const cbba_interfaces__msg__CBBAState__Sequence * member =
    (const cbba_interfaces__msg__CBBAState__Sequence *)(untyped_member);
  return &member->data[index];
}

void * cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__get_function__CBBAStateArray__cbba_states(
  void * untyped_member, size_t index)
{
  cbba_interfaces__msg__CBBAState__Sequence * member =
    (cbba_interfaces__msg__CBBAState__Sequence *)(untyped_member);
  return &member->data[index];
}

void cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__fetch_function__CBBAStateArray__cbba_states(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const cbba_interfaces__msg__CBBAState * item =
    ((const cbba_interfaces__msg__CBBAState *)
    cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__get_const_function__CBBAStateArray__cbba_states(untyped_member, index));
  cbba_interfaces__msg__CBBAState * value =
    (cbba_interfaces__msg__CBBAState *)(untyped_value);
  *value = *item;
}

void cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__assign_function__CBBAStateArray__cbba_states(
  void * untyped_member, size_t index, const void * untyped_value)
{
  cbba_interfaces__msg__CBBAState * item =
    ((cbba_interfaces__msg__CBBAState *)
    cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__get_function__CBBAStateArray__cbba_states(untyped_member, index));
  const cbba_interfaces__msg__CBBAState * value =
    (const cbba_interfaces__msg__CBBAState *)(untyped_value);
  *item = *value;
}

bool cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__resize_function__CBBAStateArray__cbba_states(
  void * untyped_member, size_t size)
{
  cbba_interfaces__msg__CBBAState__Sequence * member =
    (cbba_interfaces__msg__CBBAState__Sequence *)(untyped_member);
  cbba_interfaces__msg__CBBAState__Sequence__fini(member);
  return cbba_interfaces__msg__CBBAState__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_message_member_array[1] = {
  {
    "cbba_states",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cbba_interfaces__msg__CBBAStateArray, cbba_states),  // bytes offset in struct
    NULL,  // default value
    cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__size_function__CBBAStateArray__cbba_states,  // size() function pointer
    cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__get_const_function__CBBAStateArray__cbba_states,  // get_const(index) function pointer
    cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__get_function__CBBAStateArray__cbba_states,  // get(index) function pointer
    cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__fetch_function__CBBAStateArray__cbba_states,  // fetch(index, &value) function pointer
    cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__assign_function__CBBAStateArray__cbba_states,  // assign(index, value) function pointer
    cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__resize_function__CBBAStateArray__cbba_states  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_message_members = {
  "cbba_interfaces__msg",  // message namespace
  "CBBAStateArray",  // message name
  1,  // number of fields
  sizeof(cbba_interfaces__msg__CBBAStateArray),
  cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_message_member_array,  // message members
  cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_init_function,  // function to initialize message memory (memory has to be allocated)
  cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_message_type_support_handle = {
  0,
  &cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_cbba_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cbba_interfaces, msg, CBBAStateArray)() {
  cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cbba_interfaces, msg, CBBAState)();
  if (!cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_message_type_support_handle.typesupport_identifier) {
    cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &cbba_interfaces__msg__CBBAStateArray__rosidl_typesupport_introspection_c__CBBAStateArray_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
