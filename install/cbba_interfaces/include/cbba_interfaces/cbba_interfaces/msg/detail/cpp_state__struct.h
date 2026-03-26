// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/CPPState.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'seed_position'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/CPPState in the package cbba_interfaces.
typedef struct cbba_interfaces__msg__CPPState
{
  int32_t agent_id;
  double weight;
  rosidl_runtime_c__double__Sequence seed_position;
  bool is_satisfied;
} cbba_interfaces__msg__CPPState;

// Struct for a sequence of cbba_interfaces__msg__CPPState.
typedef struct cbba_interfaces__msg__CPPState__Sequence
{
  cbba_interfaces__msg__CPPState * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__CPPState__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__CPP_STATE__STRUCT_H_
