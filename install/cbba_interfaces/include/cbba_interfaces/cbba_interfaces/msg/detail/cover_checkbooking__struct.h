// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/CoverCheckbooking.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'grid_indices'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/CoverCheckbooking in the package cbba_interfaces.
typedef struct cbba_interfaces__msg__CoverCheckbooking
{
  /// which step of checkbooking
  int32_t seq_id;
  int32_t uav_id;
  double timestamp;
  rosidl_runtime_c__int32__Sequence grid_indices;
} cbba_interfaces__msg__CoverCheckbooking;

// Struct for a sequence of cbba_interfaces__msg__CoverCheckbooking.
typedef struct cbba_interfaces__msg__CoverCheckbooking__Sequence
{
  cbba_interfaces__msg__CoverCheckbooking * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__CoverCheckbooking__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__COVER_CHECKBOOKING__STRUCT_H_
