// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cbba_interfaces:msg/CPPState.idl
// generated code does not contain a copyright notice
#include "cbba_interfaces/msg/detail/cpp_state__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `seed_position`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

bool
cbba_interfaces__msg__CPPState__init(cbba_interfaces__msg__CPPState * msg)
{
  if (!msg) {
    return false;
  }
  // agent_id
  // weight
  // seed_position
  if (!rosidl_runtime_c__double__Sequence__init(&msg->seed_position, 0)) {
    cbba_interfaces__msg__CPPState__fini(msg);
    return false;
  }
  // is_satisfied
  return true;
}

void
cbba_interfaces__msg__CPPState__fini(cbba_interfaces__msg__CPPState * msg)
{
  if (!msg) {
    return;
  }
  // agent_id
  // weight
  // seed_position
  rosidl_runtime_c__double__Sequence__fini(&msg->seed_position);
  // is_satisfied
}

bool
cbba_interfaces__msg__CPPState__are_equal(const cbba_interfaces__msg__CPPState * lhs, const cbba_interfaces__msg__CPPState * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // agent_id
  if (lhs->agent_id != rhs->agent_id) {
    return false;
  }
  // weight
  if (lhs->weight != rhs->weight) {
    return false;
  }
  // seed_position
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->seed_position), &(rhs->seed_position)))
  {
    return false;
  }
  // is_satisfied
  if (lhs->is_satisfied != rhs->is_satisfied) {
    return false;
  }
  return true;
}

bool
cbba_interfaces__msg__CPPState__copy(
  const cbba_interfaces__msg__CPPState * input,
  cbba_interfaces__msg__CPPState * output)
{
  if (!input || !output) {
    return false;
  }
  // agent_id
  output->agent_id = input->agent_id;
  // weight
  output->weight = input->weight;
  // seed_position
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->seed_position), &(output->seed_position)))
  {
    return false;
  }
  // is_satisfied
  output->is_satisfied = input->is_satisfied;
  return true;
}

cbba_interfaces__msg__CPPState *
cbba_interfaces__msg__CPPState__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CPPState * msg = (cbba_interfaces__msg__CPPState *)allocator.allocate(sizeof(cbba_interfaces__msg__CPPState), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cbba_interfaces__msg__CPPState));
  bool success = cbba_interfaces__msg__CPPState__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cbba_interfaces__msg__CPPState__destroy(cbba_interfaces__msg__CPPState * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cbba_interfaces__msg__CPPState__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cbba_interfaces__msg__CPPState__Sequence__init(cbba_interfaces__msg__CPPState__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CPPState * data = NULL;

  if (size) {
    data = (cbba_interfaces__msg__CPPState *)allocator.zero_allocate(size, sizeof(cbba_interfaces__msg__CPPState), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cbba_interfaces__msg__CPPState__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cbba_interfaces__msg__CPPState__fini(&data[i - 1]);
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
cbba_interfaces__msg__CPPState__Sequence__fini(cbba_interfaces__msg__CPPState__Sequence * array)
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
      cbba_interfaces__msg__CPPState__fini(&array->data[i]);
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

cbba_interfaces__msg__CPPState__Sequence *
cbba_interfaces__msg__CPPState__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cbba_interfaces__msg__CPPState__Sequence * array = (cbba_interfaces__msg__CPPState__Sequence *)allocator.allocate(sizeof(cbba_interfaces__msg__CPPState__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cbba_interfaces__msg__CPPState__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cbba_interfaces__msg__CPPState__Sequence__destroy(cbba_interfaces__msg__CPPState__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cbba_interfaces__msg__CPPState__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cbba_interfaces__msg__CPPState__Sequence__are_equal(const cbba_interfaces__msg__CPPState__Sequence * lhs, const cbba_interfaces__msg__CPPState__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cbba_interfaces__msg__CPPState__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cbba_interfaces__msg__CPPState__Sequence__copy(
  const cbba_interfaces__msg__CPPState__Sequence * input,
  cbba_interfaces__msg__CPPState__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cbba_interfaces__msg__CPPState);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cbba_interfaces__msg__CPPState * data =
      (cbba_interfaces__msg__CPPState *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cbba_interfaces__msg__CPPState__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cbba_interfaces__msg__CPPState__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cbba_interfaces__msg__CPPState__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
