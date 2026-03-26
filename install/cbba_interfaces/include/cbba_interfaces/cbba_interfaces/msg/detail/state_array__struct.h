// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/StateArray.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__STATE_ARRAY__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__STATE_ARRAY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'states'
#include "cbba_interfaces/msg/detail/state__struct.h"

/// Struct defined in msg/StateArray in the package cbba_interfaces.
/**
  * 无人机的状态信息
 */
typedef struct cbba_interfaces__msg__StateArray
{
  cbba_interfaces__msg__State__Sequence states;
} cbba_interfaces__msg__StateArray;

// Struct for a sequence of cbba_interfaces__msg__StateArray.
typedef struct cbba_interfaces__msg__StateArray__Sequence
{
  cbba_interfaces__msg__StateArray * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__StateArray__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__STATE_ARRAY__STRUCT_H_
