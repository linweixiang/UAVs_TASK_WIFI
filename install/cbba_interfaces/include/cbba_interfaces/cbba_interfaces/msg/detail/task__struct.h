// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cbba_interfaces:msg/Task.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__TASK__STRUCT_H_
#define CBBA_INTERFACES__MSG__DETAIL__TASK__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'task_pre'
// Member 'task_after'
// Member 'pos'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/Task in the package cbba_interfaces.
typedef struct cbba_interfaces__msg__Task
{
  /// 任务ID
  int32_t id;
  /// 1：点任务，2：区域任务
  int32_t area_type;
  /// 分辨率要求约束（0：无要求，1：旋翼，2：固定翼），反映的是分辨率需求
  int32_t uav_type;
  /// 载荷需求约束，0：无要求，1:光学侦察，2：光学红外
  int32_t load_type;
  /// 优先级：1,2,3...
  int32_t temporal_type;
  /// 前置任务ID列表
  rosidl_runtime_c__int32__Sequence task_pre;
  /// 后置任务ID列表
  rosidl_runtime_c__int32__Sequence task_after;
  /// 位置 [x, y, z],区域任务则为[x1,y1,z1,x2,y2,z2.......],东北天坐标系
  rosidl_runtime_c__double__Sequence pos;
  /// 基础收益
  double reward;
  /// 点目标：任务持续时间   区域目标：回访时长
  double duration;
  /// 截止时间
  double start_deadline;
} cbba_interfaces__msg__Task;

// Struct for a sequence of cbba_interfaces__msg__Task.
typedef struct cbba_interfaces__msg__Task__Sequence
{
  cbba_interfaces__msg__Task * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cbba_interfaces__msg__Task__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__TASK__STRUCT_H_
