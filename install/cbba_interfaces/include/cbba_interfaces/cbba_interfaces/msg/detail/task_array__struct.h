// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/TaskArray.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__TASK_ARRAY__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__TASK_ARRAY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'tasks'
#include "cbba_interfaces/msg/detail/task__struct.h"

/// Struct defined in msg/TaskArray in the package cbba_interfaces.
/**
  *  cbba_interfaces/msg/TaskArray.msg
  * 任务列表信息
 */
typedef struct cbba_interfaces__msg__TaskArray
{
  cbba_interfaces__msg__Task__Sequence tasks;
} cbba_interfaces__msg__TaskArray;

// Struct for a sequence of cbba_interfaces__msg__TaskArray.
typedef struct cbba_interfaces__msg__TaskArray__Sequence
{
  cbba_interfaces__msg__TaskArray * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__TaskArray__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__TASK_ARRAY__STRUCT_H_
