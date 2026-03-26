// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/State.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__STATE__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__STATE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"

/// Struct defined in msg/State in the package cbba_interfaces.
typedef struct cbba_interfaces__msg__State
{
  /// include timestamp,tf
  std_msgs__msg__Header header;
  int32_t uav_id;
  /// uav state
  double curr_x;
  double curr_y;
  double curr_heading;
  double curr_v;
} cbba_interfaces__msg__State;

// Struct for a sequence of cbba_interfaces__msg__State.
typedef struct cbba_interfaces__msg__State__Sequence
{
  cbba_interfaces__msg__State * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__State__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__STATE__STRUCT_H_
