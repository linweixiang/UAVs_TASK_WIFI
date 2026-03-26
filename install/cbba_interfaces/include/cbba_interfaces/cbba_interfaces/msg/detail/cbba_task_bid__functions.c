// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cbba_interfaces:msg/CBBATaskBid.idl
// generated code does not contain a copyright notice
#include "cbba_interfaces/msg/detail/cbba_task_bid__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `zj`
// Member `yj`
// Member `dtj`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

bool
cbba_interfaces__msg__CBBATaskBid__init(cbba_interfaces__msg__CBBATaskBid * msg)
{
  if (!msg) {
    return false;
  }
  // task_id
  // zj
  if (!rosidl_runtime_c__int32__Sequence__init(&msg->zj, 0)) {
    cbba_interfaces__msg__CBBATaskBid__fini(msg);
    return false;
  }
  // yj
  if (!rosidl_runtime_c__double__Sequence__init(&msg->yj, 0)) {
    cbba_interfaces__msg__CBBATaskBid__fini(msg);
    return false;
  }
  // dtj
  if (!rosidl_runtime_c__double__Sequence__init(&msg->dtj, 0)) {
    cbba_interfaces__msg__CBBATaskBid__fini(msg);
    return false;
  }
  return true;
}

void
cbba_interfaces__msg__CBBATaskBid__fini(cbba_interfaces__msg__CBBATaskBid * msg)
{
  if (!msg) {
    return;
  }
  // task_id
  // zj
  rosidl_runtime_c__int32__Sequence__fini(&msg->zj);
  // yj
  rosidl_runtime_c__double__Sequence__fini(&msg->yj);
  // dtj
  rosidl_runtime_c__double__Sequence__fini(&msg->dtj);
}

bool
cbba_interfaces__msg__CBBATaskBid__are_equal(const cbba_interfaces__msg__CBBATaskBid * lhs, const cbba_interfaces__msg__CBBATaskBid * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // task_id
  if (lhs->task_id != rhs->task_id) {
    return false;
  }
  // zj
  if (!rosidl_runtime_c__int32__Sequence__are_equal(
      &(lhs->zj), &(rhs->zj)))
  {
    return false;
  }
  // yj
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->yj), &(rhs->yj)))
  {
    return false;
  }
  // dtj
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->dtj), &(rhs->dtj)))
  {
    return false;
  }
  return true;
}

bool
cbba_interfaces__msg__CBBATaskBid__copy(
  const cbba_interfaces__msg__CBBATaskBid * input,
  cbba_interfaces__msg__CBBATaskBid * output)
{
  if (!input || !output) {
    return false;
  }
  // task_id
  output->task_id = input->task_id;
  // zj
  if (!rosidl_runtime_c__int32__Sequence__copy(
      &(input->zj), &(output->zj)))
  {
    return false;
  }
  // yj
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->yj), &(output->yj)))
  {
    return false;
  }
  // dtj
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->dtj), &(output->dtj)))
  {
    return false;
  }
  return true;
}

cbba_interfaces__msg__CBBATaskBid *
cbba_interfaces__msg__CBBATaskBid__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CBBATaskBid * msg = (cbba_interfaces__msg__CBBATaskBid *)allocator.allocate(sizeof(cbba_interfaces__msg__CBBATaskBid), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cbba_interfaces__msg__CBBATaskBid));
  bool success = cbba_interfaces__msg__CBBATaskBid__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cbba_interfaces__msg__CBBATaskBid__destroy(cbba_interfaces__msg__CBBATaskBid * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cbba_interfaces__msg__CBBATaskBid__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cbba_interfaces__msg__CBBATaskBid__Sequence__init(cbba_interfaces__msg__CBBATaskBid__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CBBATaskBid * data = NULL;

  if (size) {
    data = (cbba_interfaces__msg__CBBATaskBid *)allocator.zero_allocate(size, sizeof(cbba_interfaces__msg__CBBATaskBid), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cbba_interfaces__msg__CBBATaskBid__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cbba_interfaces__msg__CBBATaskBid__fini(&data[i - 1]);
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
cbba_interfaces__msg__CBBATaskBid__Sequence__fini(cbba_interfaces__msg__CBBATaskBid__Sequence * array)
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
      cbba_interfaces__msg__CBBATaskBid__fini(&array->data[i]);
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

cbba_interfaces__msg__CBBATaskBid__Sequence *
cbba_interfaces__msg__CBBATaskBid__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CBBATaskBid__Sequence * array = (cbba_interfaces__msg__CBBATaskBid__Sequence *)allocator.allocate(sizeof(cbba_interfaces__msg__CBBATaskBid__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cbba_interfaces__msg__CBBATaskBid__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cbba_interfaces__msg__CBBATaskBid__Sequence__destroy(cbba_interfaces__msg__CBBATaskBid__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cbba_interfaces__msg__CBBATaskBid__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cbba_interfaces__msg__CBBATaskBid__Sequence__are_equal(const cbba_interfaces__msg__CBBATaskBid__Sequence * lhs, const cbba_interfaces__msg__CBBATaskBid__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cbba_interfaces__msg__CBBATaskBid__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cbba_interfaces__msg__CBBATaskBid__Sequence__copy(
  const cbba_interfaces__msg__CBBATaskBid__Sequence * input,
  cbba_interfaces__msg__CBBATaskBid__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cbba_interfaces__msg__CBBATaskBid);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cbba_interfaces__msg__CBBATaskBid * data =
      (cbba_interfaces__msg__CBBATaskBid *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cbba_interfaces__msg__CBBATaskBid__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cbba_interfaces__msg__CBBATaskBid__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cbba_interfaces__msg__CBBATaskBid__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
