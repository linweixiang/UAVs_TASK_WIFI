// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/CBBAStateArray.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'cbba_states'
#include "cbba_interfaces/msg/detail/cbba_state__struct.h"

/// Struct defined in msg/CBBAStateArray in the package cbba_interfaces.
/**
  * 其他无人机的cbba出价信息
 */
typedef struct cbba_interfaces__msg__CBBAStateArray
{
  cbba_interfaces__msg__CBBAState__Sequence cbba_states;
} cbba_interfaces__msg__CBBAStateArray;

// Struct for a sequence of cbba_interfaces__msg__CBBAStateArray.
typedef struct cbba_interfaces__msg__CBBAStateArray__Sequence
{
  cbba_interfaces__msg__CBBAStateArray * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__CBBAStateArray__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE_ARRAY__STRUCT_H_
