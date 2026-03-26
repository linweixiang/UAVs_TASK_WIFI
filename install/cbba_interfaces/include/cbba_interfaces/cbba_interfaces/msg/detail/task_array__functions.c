// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cbba_interfaces:msg/TaskArray.idl
// generated code does not contain a copyright notice
#include "cbba_interfaces/msg/detail/task_array__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `tasks`
#include "cbba_interfaces/msg/detail/task__functions.h"

bool
cbba_interfaces__msg__TaskArray__init(cbba_interfaces__msg__TaskArray * msg)
{
  if (!msg) {
    return false;
  }
  // tasks
  if (!cbba_interfaces__msg__Task__Sequence__init(&msg->tasks, 0)) {
    cbba_interfaces__msg__TaskArray__fini(msg);
    return false;
  }
  return true;
}

void
cbba_interfaces__msg__TaskArray__fini(cbba_interfaces__msg__TaskArray * msg)
{
  if (!msg) {
    return;
  }
  // tasks
  cbba_interfaces__msg__Task__Sequence__fini(&msg->tasks);
}

bool
cbba_interfaces__msg__TaskArray__are_equal(const cbba_interfaces__msg__TaskArray * lhs, const cbba_interfaces__msg__TaskArray * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // tasks
  if (!cbba_interfaces__msg__Task__Sequence__are_equal(
      &(lhs->tasks), &(rhs->tasks)))
  {
    return false;
  }
  return true;
}

bool
cbba_interfaces__msg__TaskArray__copy(
  const cbba_interfaces__msg__TaskArray * input,
  cbba_interfaces__msg__TaskArray * output)
{
  if (!input || !output) {
    return false;
  }
  // tasks
  if (!cbba_interfaces__msg__Task__Sequence__copy(
      &(input->tasks), &(output->tasks)))
  {
    return false;
  }
  return true;
}

cbba_interfaces__msg__TaskArray *
cbba_interfaces__msg__TaskArray__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__TaskArray * msg = (cbba_interfaces__msg__TaskArray *)allocator.allocate(sizeof(cbba_interfaces__msg__TaskArray), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cbba_interfaces__msg__TaskArray));
  bool success = cbba_interfaces__msg__TaskArray__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cbba_interfaces__msg__TaskArray__destroy(cbba_interfaces__msg__TaskArray * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cbba_interfaces__msg__TaskArray__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cbba_interfaces__msg__TaskArray__Sequence__init(cbba_interfaces__msg__TaskArray__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__TaskArray * data = NULL;

  if (size) {
    data = (cbba_interfaces__msg__TaskArray *)allocator.zero_allocate(size, sizeof(cbba_interfaces__msg__TaskArray), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cbba_interfaces__msg__TaskArray__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cbba_interfaces__msg__TaskArray__fini(&data[i - 1]);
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
cbba_interfaces__msg__TaskArray__Sequence__fini(cbba_interfaces__msg__TaskArray__Sequence * array)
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
      cbba_interfaces__msg__TaskArray__fini(&array->data[i]);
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

cbba_interfaces__msg__TaskArray__Sequence *
cbba_interfaces__msg__TaskArray__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__TaskArray__Sequence * array = (cbba_interfaces__msg__TaskArray__Sequence *)allocator.allocate(sizeof(cbba_interfaces__msg__TaskArray__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cbba_interfaces__msg__TaskArray__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cbba_interfaces__msg__TaskArray__Sequence__destroy(cbba_interfaces__msg__TaskArray__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cbba_interfaces__msg__TaskArray__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cbba_interfaces__msg__TaskArray__Sequence__are_equal(const cbba_interfaces__msg__TaskArray__Sequence * lhs, const cbba_interfaces__msg__TaskArray__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cbba_interfaces__msg__TaskArray__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cbba_interfaces__msg__TaskArray__Sequence__copy(
  const cbba_interfaces__msg__TaskArray__Sequence * input,
  cbba_interfaces__msg__TaskArray__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cbba_interfaces__msg__TaskArray);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cbba_interfaces__msg__TaskArray * data =
      (cbba_interfaces__msg__TaskArray *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cbba_interfaces__msg__TaskArray__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cbba_interfaces__msg__TaskArray__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cbba_interfaces__msg__TaskArray__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
