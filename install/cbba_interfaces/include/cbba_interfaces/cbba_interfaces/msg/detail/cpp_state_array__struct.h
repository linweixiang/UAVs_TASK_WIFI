// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/CPPStateArray.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CPP_STATE_ARRAY__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__CPP_STATE_ARRAY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'cpp_states'
#include "cbba_interfaces/msg/detail/cpp_state__struct.h"

/// Struct defined in msg/CPPStateArray in the package cbba_interfaces.
typedef struct cbba_interfaces__msg__CPPStateArray
{
  cbba_interfaces__msg__CPPState__Sequence cpp_states;
} cbba_interfaces__msg__CPPStateArray;

// Struct for a sequence of cbba_interfaces__msg__CPPStateArray.
typedef struct cbba_interfaces__msg__CPPStateArray__Sequence
{
  cbba_interfaces__msg__CPPStateArray * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__CPPStateArray__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__CPP_STATE_ARRAY__STRUCT_H_
