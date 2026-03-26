// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/CBBAResult.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_RESULT__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_RESULT__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'task_bid_list'
#include "cbba_interfaces/msg/detail/cbba_task_bid__struct.h"
// Member 'pi'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/CBBAResult in the package cbba_interfaces.
/**
  * 发送者的身份信息
 */
typedef struct cbba_interfaces__msg__CBBAResult
{
  /// 无人机ID
  int32_t agent_id;
  /// 算法是否收敛
  bool is_converge;
  /// 任务分配结果
  cbba_interfaces__msg__CBBATaskBid__Sequence task_bid_list;
  /// 按执行顺序排序的任务执行队列
  rosidl_runtime_c__int32__Sequence pi;
} cbba_interfaces__msg__CBBAResult;

// Struct for a sequence of cbba_interfaces__msg__CBBAResult.
typedef struct cbba_interfaces__msg__CBBAResult__Sequence
{
  cbba_interfaces__msg__CBBAResult * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__CBBAResult__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_RESULT__STRUCT_H_
