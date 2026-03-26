// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from cbba_interfaces:msg/TaskArray.idl
// generated code does not contain a copyright notice

#ifndef CBBA_INTERFACES__MSG__DETAIL__TASK_ARRAY__FUNCTIONS_H_
#define CBBA_INTERFACES__MSG__DETAIL__TASK_ARRAY__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "cbba_interfaces/msg/rosidl_generator_c__visibility_control.h"

#include "cbba_interfaces/msg/detail/task_array__struct.h"

/// Initialize msg/TaskArray message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * cbba_interfaces__msg__TaskArray
 * )) before or use
 * cbba_interfaces__msg__TaskArray__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
bool
cbba_interfaces__msg__TaskArray__init(cbba_interfaces__msg__TaskArray * msg);

/// Finalize msg/TaskArray message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
void
cbba_interfaces__msg__TaskArray__fini(cbba_interfaces__msg__TaskArray * msg);

/// Create msg/TaskArray message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * cbba_interfaces__msg__TaskArray__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
cbba_interfaces__msg__TaskArray *
cbba_interfaces__msg__TaskArray__create();

/// Destroy msg/TaskArray message.
/**
 * It calls
 * cbba_interfaces__msg__TaskArray__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
void
cbba_interfaces__msg__TaskArray__destroy(cbba_interfaces__msg__TaskArray * msg);

/// Check for msg/TaskArray message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
bool
cbba_interfaces__msg__TaskArray__are_equal(const cbba_interfaces__msg__TaskArray * lhs, const cbba_interfaces__msg__TaskArray * rhs);

/// Copy a msg/TaskArray message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
bool
cbba_interfaces__msg__TaskArray__copy(
  const cbba_interfaces__msg__TaskArray * input,
  cbba_interfaces__msg__TaskArray * output);

/// Initialize array of msg/TaskArray messages.
/**
 * It allocates the memory for the number of elements and calls
 * cbba_interfaces__msg__TaskArray__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
bool
cbba_interfaces__msg__TaskArray__Sequence__init(cbba_interfaces__msg__TaskArray__Sequence * array, size_t size);

/// Finalize array of msg/TaskArray messages.
/**
 * It calls
 * cbba_interfaces__msg__TaskArray__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
void
cbba_interfaces__msg__TaskArray__Sequence__fini(cbba_interfaces__msg__TaskArray__Sequence * array);

/// Create array of msg/TaskArray messages.
/**
 * It allocates the memory for the array and calls
 * cbba_interfaces__msg__TaskArray__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
cbba_interfaces__msg__TaskArray__Sequence *
cbba_interfaces__msg__TaskArray__Sequence__create(size_t size);

/// Destroy array of msg/TaskArray messages.
/**
 * It calls
 * cbba_interfaces__msg__TaskArray__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
void
cbba_interfaces__msg__TaskArray__Sequence__destroy(cbba_interfaces__msg__TaskArray__Sequence * array);

/// Check for msg/TaskArray message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
bool
cbba_interfaces__msg__TaskArray__Sequence__are_equal(const cbba_interfaces__msg__TaskArray__Sequence * lhs, const cbba_interfaces__msg__TaskArray__Sequence * rhs);

/// Copy an array of msg/TaskArray messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_cbba_interfaces
bool
cbba_interfaces__msg__TaskArray__Sequence__copy(
  const cbba_interfaces__msg__TaskArray__Sequence * input,
  cbba_interfaces__msg__TaskArray__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // CBBA_INTERFACES__MSG__DETAIL__TASK_ARRAY__FUNCTIONS_H_
