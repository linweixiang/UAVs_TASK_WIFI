// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cbba_interfaces:msg/CBBAState.idl
// generated code does not contain a copyright notice
#include "cbba_interfaces/msg/detail/cbba_state__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `task_bid_list`
#include "cbba_interfaces/msg/detail/cbba_task_bid__functions.h"
// Member `uav_timestamp_list`
#include "cbba_interfaces/msg/detail/cbba_time_stamp__functions.h"

bool
cbba_interfaces__msg__CBBAState__init(cbba_interfaces__msg__CBBAState * msg)
{
  if (!msg) {
    return false;
  }
  // agent_id
  // timestamp
  // is_converged
  // task_bid_list
  if (!cbba_interfaces__msg__CBBATaskBid__Sequence__init(&msg->task_bid_list, 0)) {
    cbba_interfaces__msg__CBBAState__fini(msg);
    return false;
  }
  // uav_timestamp_list
  if (!cbba_interfaces__msg__CBBATimeStamp__Sequence__init(&msg->uav_timestamp_list, 0)) {
    cbba_interfaces__msg__CBBAState__fini(msg);
    return false;
  }
  return true;
}

void
cbba_interfaces__msg__CBBAState__fini(cbba_interfaces__msg__CBBAState * msg)
{
  if (!msg) {
    return;
  }
  // agent_id
  // timestamp
  // is_converged
  // task_bid_list
  cbba_interfaces__msg__CBBATaskBid__Sequence__fini(&msg->task_bid_list);
  // uav_timestamp_list
  cbba_interfaces__msg__CBBATimeStamp__Sequence__fini(&msg->uav_timestamp_list);
}

bool
cbba_interfaces__msg__CBBAState__are_equal(const cbba_interfaces__msg__CBBAState * lhs, const cbba_interfaces__msg__CBBAState * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // agent_id
  if (lhs->agent_id != rhs->agent_id) {
    return false;
  }
  // timestamp
  if (lhs->timestamp != rhs->timestamp) {
    return false;
  }
  // is_converged
  if (lhs->is_converged != rhs->is_converged) {
    return false;
  }
  // task_bid_list
  if (!cbba_interfaces__msg__CBBATaskBid__Sequence__are_equal(
      &(lhs->task_bid_list), &(rhs->task_bid_list)))
  {
    return false;
  }
  // uav_timestamp_list
  if (!cbba_interfaces__msg__CBBATimeStamp__Sequence__are_equal(
      &(lhs->uav_timestamp_list), &(rhs->uav_timestamp_list)))
  {
    return false;
  }
  return true;
}

bool
cbba_interfaces__msg__CBBAState__copy(
  const cbba_interfaces__msg__CBBAState * input,
  cbba_interfaces__msg__CBBAState * output)
{
  if (!input || !output) {
    return false;
  }
  // agent_id
  output->agent_id = input->agent_id;
  // timestamp
  output->timestamp = input->timestamp;
  // is_converged
  output->is_converged = input->is_converged;
  // task_bid_list
  if (!cbba_interfaces__msg__CBBATaskBid__Sequence__copy(
      &(input->task_bid_list), &(output->task_bid_list)))
  {
    return false;
  }
  // uav_timestamp_list
  if (!cbba_interfaces__msg__CBBATimeStamp__Sequence__copy(
      &(input->uav_timestamp_list), &(output->uav_timestamp_list)))
  {
    return false;
  }
  return true;
}

cbba_interfaces__msg__CBBAState *
cbba_interfaces__msg__CBBAState__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CBBAState * msg = (cbba_interfaces__msg__CBBAState *)allocator.allocate(sizeof(cbba_interfaces__msg__CBBAState), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cbba_interfaces__msg__CBBAState));
  bool success = cbba_interfaces__msg__CBBAState__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cbba_interfaces__msg__CBBAState__destroy(cbba_interfaces__msg__CBBAState * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cbba_interfaces__msg__CBBAState__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cbba_interfaces__msg__CBBAState__Sequence__init(cbba_interfaces__msg__CBBAState__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CBBAState * data = NULL;

  if (size) {
    data = (cbba_interfaces__msg__CBBAState *)allocator.zero_allocate(size, sizeof(cbba_interfaces__msg__CBBAState), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cbba_interfaces__msg__CBBAState__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cbba_interfaces__msg__CBBAState__fini(&data[i - 1]);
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
cbba_interfaces__msg__CBBAState__Sequence__fini(cbba_interfaces__msg__CBBAState__Sequence * array)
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
      cbba_interfaces__msg__CBBAState__fini(&array->data[i]);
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

cbba_interfaces__msg__CBBAState__Sequence *
cbba_interfaces__msg__CBBAState__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CBBAState__Sequence * array = (cbba_interfaces__msg__CBBAState__Sequence *)allocator.allocate(sizeof(cbba_interfaces__msg__CBBAState__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cbba_interfaces__msg__CBBAState__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cbba_interfaces__msg__CBBAState__Sequence__destroy(cbba_interfaces__msg__CBBAState__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cbba_interfaces__msg__CBBAState__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cbba_interfaces__msg__CBBAState__Sequence__are_equal(const cbba_interfaces__msg__CBBAState__Sequence * lhs, const cbba_interfaces__msg__CBBAState__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cbba_interfaces__msg__CBBAState__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cbba_interfaces__msg__CBBAState__Sequence__copy(
  const cbba_interfaces__msg__CBBAState__Sequence * input,
  cbba_interfaces__msg__CBBAState__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cbba_interfaces__msg__CBBAState);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cbba_interfaces__msg__CBBAState * data =
      (cbba_interfaces__msg__CBBAState *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cbba_interfaces__msg__CBBAState__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cbba_interfaces__msg__CBBAState__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cbba_interfaces__msg__CBBAState__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
