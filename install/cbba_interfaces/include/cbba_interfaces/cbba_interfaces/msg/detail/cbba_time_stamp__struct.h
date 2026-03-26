// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/CBBATimeStamp.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_TIME_STAMP__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_TIME_STAMP__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/CBBATimeStamp in the package cbba_interfaces.
typedef struct cbba_interfaces__msg__CBBATimeStamp
{
  /// 无人机ID
  int32_t agent_id;
  /// 发送时的本地时钟 (用于判断消息新鲜度)
  double timestamp;
} cbba_interfaces__msg__CBBATimeStamp;

// Struct for a sequence of cbba_interfaces__msg__CBBATimeStamp.
typedef struct cbba_interfaces__msg__CBBATimeStamp__Sequence
{
  cbba_interfaces__msg__CBBATimeStamp * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__CBBATimeStamp__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_TIME_STAMP__STRUCT_H_
