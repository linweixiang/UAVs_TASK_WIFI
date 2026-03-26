// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cbba_interfaces:msg/State.idl
// generated code does not contain a copyright notice
#include "cbba_interfaces/msg/detail/state__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"

bool
cbba_interfaces__msg__State__init(cbba_interfaces__msg__State * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    cbba_interfaces__msg__State__fini(msg);
    return false;
  }
  // uav_id
  // curr_x
  // curr_y
  // curr_heading
  // curr_v
  return true;
}

void
cbba_interfaces__msg__State__fini(cbba_interfaces__msg__State * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // uav_id
  // curr_x
  // curr_y
  // curr_heading
  // curr_v
}

bool
cbba_interfaces__msg__State__are_equal(const cbba_interfaces__msg__State * lhs, const cbba_interfaces__msg__State * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // uav_id
  if (lhs->uav_id != rhs->uav_id) {
    return false;
  }
  // curr_x
  if (lhs->curr_x != rhs->curr_x) {
    return false;
  }
  // curr_y
  if (lhs->curr_y != rhs->curr_y) {
    return false;
  }
  // curr_heading
  if (lhs->curr_heading != rhs->curr_heading) {
    return false;
  }
  // curr_v
  if (lhs->curr_v != rhs->curr_v) {
    return false;
  }
  return true;
}

bool
cbba_interfaces__msg__State__copy(
  const cbba_interfaces__msg__State * input,
  cbba_interfaces__msg__State * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // uav_id
  output->uav_id = input->uav_id;
  // curr_x
  output->curr_x = input->curr_x;
  // curr_y
  output->curr_y = input->curr_y;
  // curr_heading
  output->curr_heading = input->curr_heading;
  // curr_v
  output->curr_v = input->curr_v;
  return true;
}

cbba_interfaces__msg__State *
cbba_interfaces__msg__State__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__State * msg = (cbba_interfaces__msg__State *)allocator.allocate(sizeof(cbba_interfaces__msg__State), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cbba_interfaces__msg__State));
  bool success = cbba_interfaces__msg__State__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cbba_interfaces__msg__State__destroy(cbba_interfaces__msg__State * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cbba_interfaces__msg__State__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cbba_interfaces__msg__State__Sequence__init(cbba_interfaces__msg__State__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__State * data = NULL;

  if (size) {
    data = (cbba_interfaces__msg__State *)allocator.zero_allocate(size, sizeof(cbba_interfaces__msg__State), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cbba_interfaces__msg__State__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cbba_interfaces__msg__State__fini(&data[i - 1]);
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
cbba_interfaces__msg__State__Sequence__fini(cbba_interfaces__msg__State__Sequence * array)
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
      cbba_interfaces__msg__State__fini(&array->data[i]);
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

cbba_interfaces__msg__State__Sequence *
cbba_interfaces__msg__State__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__State__Sequence * array = (cbba_interfaces__msg__State__Sequence *)allocator.allocate(sizeof(cbba_interfaces__msg__State__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cbba_interfaces__msg__State__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cbba_interfaces__msg__State__Sequence__destroy(cbba_interfaces__msg__State__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cbba_interfaces__msg__State__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cbba_interfaces__msg__State__Sequence__are_equal(const cbba_interfaces__msg__State__Sequence * lhs, const cbba_interfaces__msg__State__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cbba_interfaces__msg__State__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cbba_interfaces__msg__State__Sequence__copy(
  const cbba_interfaces__msg__State__Sequence * input,
  cbba_interfaces__msg__State__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cbba_interfaces__msg__State);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cbba_interfaces__msg__State * data =
      (cbba_interfaces__msg__State *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cbba_interfaces__msg__State__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cbba_interfaces__msg__State__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cbba_interfaces__msg__State__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
