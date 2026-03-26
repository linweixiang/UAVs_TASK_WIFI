// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/CBBATaskBid.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'zj'
// Member 'yj'
// Member 'dtj'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/CBBATaskBid in the package cbba_interfaces.
typedef struct cbba_interfaces__msg__CBBATaskBid
{
  /// 任务id
  int32_t task_id;
  /// 任务获胜者id
  rosidl_runtime_c__int32__Sequence zj;
  /// 获胜者出价，和zj一一对应
  rosidl_runtime_c__double__Sequence yj;
  /// 获胜者的任务执行时间
  rosidl_runtime_c__double__Sequence dtj;
} cbba_interfaces__msg__CBBATaskBid;

// Struct for a sequence of cbba_interfaces__msg__CBBATaskBid.
typedef struct cbba_interfaces__msg__CBBATaskBid__Sequence
{
  cbba_interfaces__msg__CBBATaskBid * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__CBBATaskBid__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_TASK_BID__STRUCT_H_
