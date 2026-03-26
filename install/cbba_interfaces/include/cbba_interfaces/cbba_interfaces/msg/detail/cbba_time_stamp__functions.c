// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cbba_interfaces:msg/CBBATimeStamp.idl
// generated code does not contain a copyright notice
#include "cbba_interfaces/msg/detail/cbba_time_stamp__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
cbba_interfaces__msg__CBBATimeStamp__init(cbba_interfaces__msg__CBBATimeStamp * msg)
{
  if (!msg) {
    return false;
  }
  // agent_id
  // timestamp
  return true;
}

void
cbba_interfaces__msg__CBBATimeStamp__fini(cbba_interfaces__msg__CBBATimeStamp * msg)
{
  if (!msg) {
    return;
  }
  // agent_id
  // timestamp
}

bool
cbba_interfaces__msg__CBBATimeStamp__are_equal(const cbba_interfaces__msg__CBBATimeStamp * lhs, const cbba_interfaces__msg__CBBATimeStamp * rhs)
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
  return true;
}

bool
cbba_interfaces__msg__CBBATimeStamp__copy(
  const cbba_interfaces__msg__CBBATimeStamp * input,
  cbba_interfaces__msg__CBBATimeStamp * output)
{
  if (!input || !output) {
    return false;
  }
  // agent_id
  output->agent_id = input->agent_id;
  // timestamp
  output->timestamp = input->timestamp;
  return true;
}

cbba_interfaces__msg__CBBATimeStamp *
cbba_interfaces__msg__CBBATimeStamp__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CBBATimeStamp * msg = (cbba_interfaces__msg__CBBATimeStamp *)allocator.allocate(sizeof(cbba_interfaces__msg__CBBATimeStamp), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cbba_interfaces__msg__CBBATimeStamp));
  bool success = cbba_interfaces__msg__CBBATimeStamp__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cbba_interfaces__msg__CBBATimeStamp__destroy(cbba_interfaces__msg__CBBATimeStamp * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cbba_interfaces__msg__CBBATimeStamp__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cbba_interfaces__msg__CBBATimeStamp__Sequence__init(cbba_interfaces__msg__CBBATimeStamp__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CBBATimeStamp * data = NULL;

  if (size) {
    data = (cbba_interfaces__msg__CBBATimeStamp *)allocator.zero_allocate(size, sizeof(cbba_interfaces__msg__CBBATimeStamp), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cbba_interfaces__msg__CBBATimeStamp__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cbba_interfaces__msg__CBBATimeStamp__fini(&data[i - 1]);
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
cbba_interfaces__msg__CBBATimeStamp__Sequence__fini(cbba_interfaces__msg__CBBATimeStamp__Sequence * array)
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
      cbba_interfaces__msg__CBBATimeStamp__fini(&array->data[i]);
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

cbba_interfaces__msg__CBBATimeStamp__Sequence *
cbba_interfaces__msg__CBBATimeStamp__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CBBATimeStamp__Sequence * array = (cbba_interfaces__msg__CBBATimeStamp__Sequence *)allocator.allocate(sizeof(cbba_interfaces__msg__CBBATimeStamp__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cbba_interfaces__msg__CBBATimeStamp__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cbba_interfaces__msg__CBBATimeStamp__Sequence__destroy(cbba_interfaces__msg__CBBATimeStamp__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cbba_interfaces__msg__CBBATimeStamp__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cbba_interfaces__msg__CBBATimeStamp__Sequence__are_equal(const cbba_interfaces__msg__CBBATimeStamp__Sequence * lhs, const cbba_interfaces__msg__CBBATimeStamp__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cbba_interfaces__msg__CBBATimeStamp__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cbba_interfaces__msg__CBBATimeStamp__Sequence__copy(
  const cbba_interfaces__msg__CBBATimeStamp__Sequence * input,
  cbba_interfaces__msg__CBBATimeStamp__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cbba_interfaces__msg__CBBATimeStamp);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cbba_interfaces__msg__CBBATimeStamp * data =
      (cbba_interfaces__msg__CBBATimeStamp *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cbba_interfaces__msg__CBBATimeStamp__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cbba_interfaces__msg__CBBATimeStamp__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cbba_interfaces__msg__CBBATimeStamp__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
