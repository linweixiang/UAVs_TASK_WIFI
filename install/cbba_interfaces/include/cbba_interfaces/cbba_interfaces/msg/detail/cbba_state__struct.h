// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/CBBAState.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__STRUCT_H_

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
// Member 'uav_timestamp_list'
#include "cbba_interfaces/msg/detail/cbba_time_stamp__struct.h"

/// Struct defined in msg/CBBAState in the package cbba_interfaces.
/**
  * 发送者的身份信息
 */
typedef struct cbba_interfaces__msg__CBBAState
{
  /// 无人机ID
  int32_t agent_id;
  /// 发送时的本地时钟 (用于判断消息新鲜度)
  double timestamp;
  /// 当前结果是否收敛
  bool is_converged;
  cbba_interfaces__msg__CBBATaskBid__Sequence task_bid_list;
  cbba_interfaces__msg__CBBATimeStamp__Sequence uav_timestamp_list;
} cbba_interfaces__msg__CBBAState;

// Struct for a sequence of cbba_interfaces__msg__CBBAState.
typedef struct cbba_interfaces__msg__CBBAState__Sequence
{
  cbba_interfaces__msg__CBBAState * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__CBBAState__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__CBBA_STATE__STRUCT_H_
