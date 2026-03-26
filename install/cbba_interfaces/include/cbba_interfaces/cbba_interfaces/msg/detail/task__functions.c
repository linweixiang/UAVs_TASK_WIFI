// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cbba_interfaces:msg/Task.idl
// generated code does not contain a copyright notice
#include "cbba_interfaces/msg/detail/task__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `task_pre`
// Member `task_after`
// Member `pos`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

bool
cbba_interfaces__msg__Task__init(cbba_interfaces__msg__Task * msg)
{
  if (!msg) {
    return false;
  }
  // id
  // area_type
  // uav_type
  // load_type
  // temporal_type
  // task_pre
  if (!rosidl_runtime_c__int32__Sequence__init(&msg->task_pre, 0)) {
    cbba_interfaces__msg__Task__fini(msg);
    return false;
  }
  // task_after
  if (!rosidl_runtime_c__int32__Sequence__init(&msg->task_after, 0)) {
    cbba_interfaces__msg__Task__fini(msg);
    return false;
  }
  // pos
  if (!rosidl_runtime_c__double__Sequence__init(&msg->pos, 0)) {
    cbba_interfaces__msg__Task__fini(msg);
    return false;
  }
  // reward
  // duration
  // start_deadline
  return true;
}

void
cbba_interfaces__msg__Task__fini(cbba_interfaces__msg__Task * msg)
{
  if (!msg) {
    return;
  }
  // id
  // area_type
  // uav_type
  // load_type
  // temporal_type
  // task_pre
  rosidl_runtime_c__int32__Sequence__fini(&msg->task_pre);
  // task_after
  rosidl_runtime_c__int32__Sequence__fini(&msg->task_after);
  // pos
  rosidl_runtime_c__double__Sequence__fini(&msg->pos);
  // reward
  // duration
  // start_deadline
}

bool
cbba_interfaces__msg__Task__are_equal(const cbba_interfaces__msg__Task * lhs, const cbba_interfaces__msg__Task * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // id
  if (lhs->id != rhs->id) {
    return false;
  }
  // area_type
  if (lhs->area_type != rhs->area_type) {
    return false;
  }
  // uav_type
  if (lhs->uav_type != rhs->uav_type) {
    return false;
  }
  // load_type
  if (lhs->load_type != rhs->load_type) {
    return false;
  }
  // temporal_type
  if (lhs->temporal_type != rhs->temporal_type) {
    return false;
  }
  // task_pre
  if (!rosidl_runtime_c__int32__Sequence__are_equal(
      &(lhs->task_pre), &(rhs->task_pre)))
  {
    return false;
  }
  // task_after
  if (!rosidl_runtime_c__int32__Sequence__are_equal(
      &(lhs->task_after), &(rhs->task_after)))
  {
    return false;
  }
  // pos
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->pos), &(rhs->pos)))
  {
    return false;
  }
  // reward
  if (lhs->reward != rhs->reward) {
    return false;
  }
  // duration
  if (lhs->duration != rhs->duration) {
    return false;
  }
  // start_deadline
  if (lhs->start_deadline != rhs->start_deadline) {
    return false;
  }
  return true;
}

bool
cbba_interfaces__msg__Task__copy(
  const cbba_interfaces__msg__Task * input,
  cbba_interfaces__msg__Task * output)
{
  if (!input || !output) {
    return false;
  }
  // id
  output->id = input->id;
  // area_type
  output->area_type = input->area_type;
  // uav_type
  output->uav_type = input->uav_type;
  // load_type
  output->load_type = input->load_type;
  // temporal_type
  output->temporal_type = input->temporal_type;
  // task_pre
  if (!rosidl_runtime_c__int32__Sequence__copy(
      &(input->task_pre), &(output->task_pre)))
  {
    return false;
  }
  // task_after
  if (!rosidl_runtime_c__int32__Sequence__copy(
      &(input->task_after), &(output->task_after)))
  {
    return false;
  }
  // pos
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->pos), &(output->pos)))
  {
    return false;
  }
  // reward
  output->reward = input->reward;
  // duration
  output->duration = input->duration;
  // start_deadline
  output->start_deadline = input->start_deadline;
  return true;
}

cbba_interfaces__msg__Task *
cbba_interfaces__msg__Task__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__Task * msg = (cbba_interfaces__msg__Task *)allocator.allocate(sizeof(cbba_interfaces__msg__Task), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cbba_interfaces__msg__Task));
  bool success = cbba_interfaces__msg__Task__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cbba_interfaces__msg__Task__destroy(cbba_interfaces__msg__Task * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cbba_interfaces__msg__Task__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cbba_interfaces__msg__Task__Sequence__init(cbba_interfaces__msg__Task__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__Task * data = NULL;

  if (size) {
    data = (cbba_interfaces__msg__Task *)allocator.zero_allocate(size, sizeof(cbba_interfaces__msg__Task), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cbba_interfaces__msg__Task__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cbba_interfaces__msg__Task__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
cbba_interfaces__msg__Task__Sequence__fini(cbba_interfaces__msg__Task__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      cbba_interfaces__msg__Task__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

cbba_interfaces__msg__Task__Sequence *
cbba_interfaces__msg__Task__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__Task__Sequence * array = (cbba_interfaces__msg__Task__Sequence *)allocator.allocate(sizeof(cbba_interfaces__msg__Task__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cbba_interfaces__msg__Task__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cbba_interfaces__msg__Task__Sequence__destroy(cbba_interfaces__msg__Task__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cbba_interfaces__msg__Task__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cbba_interfaces__msg__Task__Sequence__are_equal(const cbba_interfaces__msg__Task__Sequence * lhs, const cbba_interfaces__msg__Task__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cbba_interfaces__msg__Task__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cbba_interfaces__msg__Task__Sequence__copy(
  const cbba_interfaces__msg__Task__Sequence * input,
  cbba_interfaces__msg__Task__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cbba_interfaces__msg__Task);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cbba_interfaces__msg__Task * data =
      (cbba_interfaces__msg__Task *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cbba_interfaces__msg__Task__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cbba_interfaces__msg__Task__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cbba_interfaces__msg__Task__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
