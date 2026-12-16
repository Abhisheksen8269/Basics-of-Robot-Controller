// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from course_interfaces:action/MoveDistance.idl
// generated code does not contain a copyright notice

#ifndef COURSE_INTERFACES__ACTION__DETAIL__MOVE_DISTANCE__FUNCTIONS_H_
#define COURSE_INTERFACES__ACTION__DETAIL__MOVE_DISTANCE__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "course_interfaces/msg/rosidl_generator_c__visibility_control.h"

#include "course_interfaces/action/detail/move_distance__struct.h"

/// Initialize action/MoveDistance message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * course_interfaces__action__MoveDistance_Goal
 * )) before or use
 * course_interfaces__action__MoveDistance_Goal__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Goal__init(course_interfaces__action__MoveDistance_Goal * msg);

/// Finalize action/MoveDistance message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Goal__fini(course_interfaces__action__MoveDistance_Goal * msg);

/// Create action/MoveDistance message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * course_interfaces__action__MoveDistance_Goal__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_Goal *
course_interfaces__action__MoveDistance_Goal__create();

/// Destroy action/MoveDistance message.
/**
 * It calls
 * course_interfaces__action__MoveDistance_Goal__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Goal__destroy(course_interfaces__action__MoveDistance_Goal * msg);

/// Check for action/MoveDistance message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Goal__are_equal(const course_interfaces__action__MoveDistance_Goal * lhs, const course_interfaces__action__MoveDistance_Goal * rhs);

/// Copy a action/MoveDistance message.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Goal__copy(
  const course_interfaces__action__MoveDistance_Goal * input,
  course_interfaces__action__MoveDistance_Goal * output);

/// Initialize array of action/MoveDistance messages.
/**
 * It allocates the memory for the number of elements and calls
 * course_interfaces__action__MoveDistance_Goal__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Goal__Sequence__init(course_interfaces__action__MoveDistance_Goal__Sequence * array, size_t size);

/// Finalize array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_Goal__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Goal__Sequence__fini(course_interfaces__action__MoveDistance_Goal__Sequence * array);

/// Create array of action/MoveDistance messages.
/**
 * It allocates the memory for the array and calls
 * course_interfaces__action__MoveDistance_Goal__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_Goal__Sequence *
course_interfaces__action__MoveDistance_Goal__Sequence__create(size_t size);

/// Destroy array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_Goal__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Goal__Sequence__destroy(course_interfaces__action__MoveDistance_Goal__Sequence * array);

/// Check for action/MoveDistance message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Goal__Sequence__are_equal(const course_interfaces__action__MoveDistance_Goal__Sequence * lhs, const course_interfaces__action__MoveDistance_Goal__Sequence * rhs);

/// Copy an array of action/MoveDistance messages.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Goal__Sequence__copy(
  const course_interfaces__action__MoveDistance_Goal__Sequence * input,
  course_interfaces__action__MoveDistance_Goal__Sequence * output);

/// Initialize action/MoveDistance message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * course_interfaces__action__MoveDistance_Result
 * )) before or use
 * course_interfaces__action__MoveDistance_Result__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Result__init(course_interfaces__action__MoveDistance_Result * msg);

/// Finalize action/MoveDistance message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Result__fini(course_interfaces__action__MoveDistance_Result * msg);

/// Create action/MoveDistance message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * course_interfaces__action__MoveDistance_Result__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_Result *
course_interfaces__action__MoveDistance_Result__create();

/// Destroy action/MoveDistance message.
/**
 * It calls
 * course_interfaces__action__MoveDistance_Result__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Result__destroy(course_interfaces__action__MoveDistance_Result * msg);

/// Check for action/MoveDistance message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Result__are_equal(const course_interfaces__action__MoveDistance_Result * lhs, const course_interfaces__action__MoveDistance_Result * rhs);

/// Copy a action/MoveDistance message.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Result__copy(
  const course_interfaces__action__MoveDistance_Result * input,
  course_interfaces__action__MoveDistance_Result * output);

/// Initialize array of action/MoveDistance messages.
/**
 * It allocates the memory for the number of elements and calls
 * course_interfaces__action__MoveDistance_Result__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Result__Sequence__init(course_interfaces__action__MoveDistance_Result__Sequence * array, size_t size);

/// Finalize array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_Result__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Result__Sequence__fini(course_interfaces__action__MoveDistance_Result__Sequence * array);

/// Create array of action/MoveDistance messages.
/**
 * It allocates the memory for the array and calls
 * course_interfaces__action__MoveDistance_Result__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_Result__Sequence *
course_interfaces__action__MoveDistance_Result__Sequence__create(size_t size);

/// Destroy array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_Result__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Result__Sequence__destroy(course_interfaces__action__MoveDistance_Result__Sequence * array);

/// Check for action/MoveDistance message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Result__Sequence__are_equal(const course_interfaces__action__MoveDistance_Result__Sequence * lhs, const course_interfaces__action__MoveDistance_Result__Sequence * rhs);

/// Copy an array of action/MoveDistance messages.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Result__Sequence__copy(
  const course_interfaces__action__MoveDistance_Result__Sequence * input,
  course_interfaces__action__MoveDistance_Result__Sequence * output);

/// Initialize action/MoveDistance message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * course_interfaces__action__MoveDistance_Feedback
 * )) before or use
 * course_interfaces__action__MoveDistance_Feedback__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Feedback__init(course_interfaces__action__MoveDistance_Feedback * msg);

/// Finalize action/MoveDistance message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Feedback__fini(course_interfaces__action__MoveDistance_Feedback * msg);

/// Create action/MoveDistance message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * course_interfaces__action__MoveDistance_Feedback__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_Feedback *
course_interfaces__action__MoveDistance_Feedback__create();

/// Destroy action/MoveDistance message.
/**
 * It calls
 * course_interfaces__action__MoveDistance_Feedback__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Feedback__destroy(course_interfaces__action__MoveDistance_Feedback * msg);

/// Check for action/MoveDistance message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Feedback__are_equal(const course_interfaces__action__MoveDistance_Feedback * lhs, const course_interfaces__action__MoveDistance_Feedback * rhs);

/// Copy a action/MoveDistance message.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Feedback__copy(
  const course_interfaces__action__MoveDistance_Feedback * input,
  course_interfaces__action__MoveDistance_Feedback * output);

/// Initialize array of action/MoveDistance messages.
/**
 * It allocates the memory for the number of elements and calls
 * course_interfaces__action__MoveDistance_Feedback__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Feedback__Sequence__init(course_interfaces__action__MoveDistance_Feedback__Sequence * array, size_t size);

/// Finalize array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_Feedback__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Feedback__Sequence__fini(course_interfaces__action__MoveDistance_Feedback__Sequence * array);

/// Create array of action/MoveDistance messages.
/**
 * It allocates the memory for the array and calls
 * course_interfaces__action__MoveDistance_Feedback__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_Feedback__Sequence *
course_interfaces__action__MoveDistance_Feedback__Sequence__create(size_t size);

/// Destroy array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_Feedback__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_Feedback__Sequence__destroy(course_interfaces__action__MoveDistance_Feedback__Sequence * array);

/// Check for action/MoveDistance message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Feedback__Sequence__are_equal(const course_interfaces__action__MoveDistance_Feedback__Sequence * lhs, const course_interfaces__action__MoveDistance_Feedback__Sequence * rhs);

/// Copy an array of action/MoveDistance messages.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_Feedback__Sequence__copy(
  const course_interfaces__action__MoveDistance_Feedback__Sequence * input,
  course_interfaces__action__MoveDistance_Feedback__Sequence * output);

/// Initialize action/MoveDistance message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * course_interfaces__action__MoveDistance_SendGoal_Request
 * )) before or use
 * course_interfaces__action__MoveDistance_SendGoal_Request__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Request__init(course_interfaces__action__MoveDistance_SendGoal_Request * msg);

/// Finalize action/MoveDistance message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_SendGoal_Request__fini(course_interfaces__action__MoveDistance_SendGoal_Request * msg);

/// Create action/MoveDistance message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * course_interfaces__action__MoveDistance_SendGoal_Request__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_SendGoal_Request *
course_interfaces__action__MoveDistance_SendGoal_Request__create();

/// Destroy action/MoveDistance message.
/**
 * It calls
 * course_interfaces__action__MoveDistance_SendGoal_Request__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_SendGoal_Request__destroy(course_interfaces__action__MoveDistance_SendGoal_Request * msg);

/// Check for action/MoveDistance message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Request__are_equal(const course_interfaces__action__MoveDistance_SendGoal_Request * lhs, const course_interfaces__action__MoveDistance_SendGoal_Request * rhs);

/// Copy a action/MoveDistance message.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Request__copy(
  const course_interfaces__action__MoveDistance_SendGoal_Request * input,
  course_interfaces__action__MoveDistance_SendGoal_Request * output);

/// Initialize array of action/MoveDistance messages.
/**
 * It allocates the memory for the number of elements and calls
 * course_interfaces__action__MoveDistance_SendGoal_Request__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Request__Sequence__init(course_interfaces__action__MoveDistance_SendGoal_Request__Sequence * array, size_t size);

/// Finalize array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_SendGoal_Request__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_SendGoal_Request__Sequence__fini(course_interfaces__action__MoveDistance_SendGoal_Request__Sequence * array);

/// Create array of action/MoveDistance messages.
/**
 * It allocates the memory for the array and calls
 * course_interfaces__action__MoveDistance_SendGoal_Request__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_SendGoal_Request__Sequence *
course_interfaces__action__MoveDistance_SendGoal_Request__Sequence__create(size_t size);

/// Destroy array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_SendGoal_Request__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_SendGoal_Request__Sequence__destroy(course_interfaces__action__MoveDistance_SendGoal_Request__Sequence * array);

/// Check for action/MoveDistance message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Request__Sequence__are_equal(const course_interfaces__action__MoveDistance_SendGoal_Request__Sequence * lhs, const course_interfaces__action__MoveDistance_SendGoal_Request__Sequence * rhs);

/// Copy an array of action/MoveDistance messages.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Request__Sequence__copy(
  const course_interfaces__action__MoveDistance_SendGoal_Request__Sequence * input,
  course_interfaces__action__MoveDistance_SendGoal_Request__Sequence * output);

/// Initialize action/MoveDistance message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * course_interfaces__action__MoveDistance_SendGoal_Response
 * )) before or use
 * course_interfaces__action__MoveDistance_SendGoal_Response__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Response__init(course_interfaces__action__MoveDistance_SendGoal_Response * msg);

/// Finalize action/MoveDistance message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_SendGoal_Response__fini(course_interfaces__action__MoveDistance_SendGoal_Response * msg);

/// Create action/MoveDistance message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * course_interfaces__action__MoveDistance_SendGoal_Response__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_SendGoal_Response *
course_interfaces__action__MoveDistance_SendGoal_Response__create();

/// Destroy action/MoveDistance message.
/**
 * It calls
 * course_interfaces__action__MoveDistance_SendGoal_Response__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_SendGoal_Response__destroy(course_interfaces__action__MoveDistance_SendGoal_Response * msg);

/// Check for action/MoveDistance message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Response__are_equal(const course_interfaces__action__MoveDistance_SendGoal_Response * lhs, const course_interfaces__action__MoveDistance_SendGoal_Response * rhs);

/// Copy a action/MoveDistance message.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Response__copy(
  const course_interfaces__action__MoveDistance_SendGoal_Response * input,
  course_interfaces__action__MoveDistance_SendGoal_Response * output);

/// Initialize array of action/MoveDistance messages.
/**
 * It allocates the memory for the number of elements and calls
 * course_interfaces__action__MoveDistance_SendGoal_Response__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Response__Sequence__init(course_interfaces__action__MoveDistance_SendGoal_Response__Sequence * array, size_t size);

/// Finalize array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_SendGoal_Response__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_SendGoal_Response__Sequence__fini(course_interfaces__action__MoveDistance_SendGoal_Response__Sequence * array);

/// Create array of action/MoveDistance messages.
/**
 * It allocates the memory for the array and calls
 * course_interfaces__action__MoveDistance_SendGoal_Response__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_SendGoal_Response__Sequence *
course_interfaces__action__MoveDistance_SendGoal_Response__Sequence__create(size_t size);

/// Destroy array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_SendGoal_Response__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_SendGoal_Response__Sequence__destroy(course_interfaces__action__MoveDistance_SendGoal_Response__Sequence * array);

/// Check for action/MoveDistance message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Response__Sequence__are_equal(const course_interfaces__action__MoveDistance_SendGoal_Response__Sequence * lhs, const course_interfaces__action__MoveDistance_SendGoal_Response__Sequence * rhs);

/// Copy an array of action/MoveDistance messages.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_SendGoal_Response__Sequence__copy(
  const course_interfaces__action__MoveDistance_SendGoal_Response__Sequence * input,
  course_interfaces__action__MoveDistance_SendGoal_Response__Sequence * output);

/// Initialize action/MoveDistance message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * course_interfaces__action__MoveDistance_GetResult_Request
 * )) before or use
 * course_interfaces__action__MoveDistance_GetResult_Request__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Request__init(course_interfaces__action__MoveDistance_GetResult_Request * msg);

/// Finalize action/MoveDistance message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_GetResult_Request__fini(course_interfaces__action__MoveDistance_GetResult_Request * msg);

/// Create action/MoveDistance message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * course_interfaces__action__MoveDistance_GetResult_Request__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_GetResult_Request *
course_interfaces__action__MoveDistance_GetResult_Request__create();

/// Destroy action/MoveDistance message.
/**
 * It calls
 * course_interfaces__action__MoveDistance_GetResult_Request__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_GetResult_Request__destroy(course_interfaces__action__MoveDistance_GetResult_Request * msg);

/// Check for action/MoveDistance message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Request__are_equal(const course_interfaces__action__MoveDistance_GetResult_Request * lhs, const course_interfaces__action__MoveDistance_GetResult_Request * rhs);

/// Copy a action/MoveDistance message.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Request__copy(
  const course_interfaces__action__MoveDistance_GetResult_Request * input,
  course_interfaces__action__MoveDistance_GetResult_Request * output);

/// Initialize array of action/MoveDistance messages.
/**
 * It allocates the memory for the number of elements and calls
 * course_interfaces__action__MoveDistance_GetResult_Request__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Request__Sequence__init(course_interfaces__action__MoveDistance_GetResult_Request__Sequence * array, size_t size);

/// Finalize array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_GetResult_Request__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_GetResult_Request__Sequence__fini(course_interfaces__action__MoveDistance_GetResult_Request__Sequence * array);

/// Create array of action/MoveDistance messages.
/**
 * It allocates the memory for the array and calls
 * course_interfaces__action__MoveDistance_GetResult_Request__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_GetResult_Request__Sequence *
course_interfaces__action__MoveDistance_GetResult_Request__Sequence__create(size_t size);

/// Destroy array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_GetResult_Request__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_GetResult_Request__Sequence__destroy(course_interfaces__action__MoveDistance_GetResult_Request__Sequence * array);

/// Check for action/MoveDistance message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Request__Sequence__are_equal(const course_interfaces__action__MoveDistance_GetResult_Request__Sequence * lhs, const course_interfaces__action__MoveDistance_GetResult_Request__Sequence * rhs);

/// Copy an array of action/MoveDistance messages.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Request__Sequence__copy(
  const course_interfaces__action__MoveDistance_GetResult_Request__Sequence * input,
  course_interfaces__action__MoveDistance_GetResult_Request__Sequence * output);

/// Initialize action/MoveDistance message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * course_interfaces__action__MoveDistance_GetResult_Response
 * )) before or use
 * course_interfaces__action__MoveDistance_GetResult_Response__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Response__init(course_interfaces__action__MoveDistance_GetResult_Response * msg);

/// Finalize action/MoveDistance message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_GetResult_Response__fini(course_interfaces__action__MoveDistance_GetResult_Response * msg);

/// Create action/MoveDistance message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * course_interfaces__action__MoveDistance_GetResult_Response__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_GetResult_Response *
course_interfaces__action__MoveDistance_GetResult_Response__create();

/// Destroy action/MoveDistance message.
/**
 * It calls
 * course_interfaces__action__MoveDistance_GetResult_Response__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_GetResult_Response__destroy(course_interfaces__action__MoveDistance_GetResult_Response * msg);

/// Check for action/MoveDistance message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Response__are_equal(const course_interfaces__action__MoveDistance_GetResult_Response * lhs, const course_interfaces__action__MoveDistance_GetResult_Response * rhs);

/// Copy a action/MoveDistance message.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Response__copy(
  const course_interfaces__action__MoveDistance_GetResult_Response * input,
  course_interfaces__action__MoveDistance_GetResult_Response * output);

/// Initialize array of action/MoveDistance messages.
/**
 * It allocates the memory for the number of elements and calls
 * course_interfaces__action__MoveDistance_GetResult_Response__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Response__Sequence__init(course_interfaces__action__MoveDistance_GetResult_Response__Sequence * array, size_t size);

/// Finalize array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_GetResult_Response__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_GetResult_Response__Sequence__fini(course_interfaces__action__MoveDistance_GetResult_Response__Sequence * array);

/// Create array of action/MoveDistance messages.
/**
 * It allocates the memory for the array and calls
 * course_interfaces__action__MoveDistance_GetResult_Response__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_GetResult_Response__Sequence *
course_interfaces__action__MoveDistance_GetResult_Response__Sequence__create(size_t size);

/// Destroy array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_GetResult_Response__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_GetResult_Response__Sequence__destroy(course_interfaces__action__MoveDistance_GetResult_Response__Sequence * array);

/// Check for action/MoveDistance message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Response__Sequence__are_equal(const course_interfaces__action__MoveDistance_GetResult_Response__Sequence * lhs, const course_interfaces__action__MoveDistance_GetResult_Response__Sequence * rhs);

/// Copy an array of action/MoveDistance messages.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_GetResult_Response__Sequence__copy(
  const course_interfaces__action__MoveDistance_GetResult_Response__Sequence * input,
  course_interfaces__action__MoveDistance_GetResult_Response__Sequence * output);

/// Initialize action/MoveDistance message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * course_interfaces__action__MoveDistance_FeedbackMessage
 * )) before or use
 * course_interfaces__action__MoveDistance_FeedbackMessage__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_FeedbackMessage__init(course_interfaces__action__MoveDistance_FeedbackMessage * msg);

/// Finalize action/MoveDistance message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_FeedbackMessage__fini(course_interfaces__action__MoveDistance_FeedbackMessage * msg);

/// Create action/MoveDistance message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * course_interfaces__action__MoveDistance_FeedbackMessage__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_FeedbackMessage *
course_interfaces__action__MoveDistance_FeedbackMessage__create();

/// Destroy action/MoveDistance message.
/**
 * It calls
 * course_interfaces__action__MoveDistance_FeedbackMessage__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_FeedbackMessage__destroy(course_interfaces__action__MoveDistance_FeedbackMessage * msg);

/// Check for action/MoveDistance message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_FeedbackMessage__are_equal(const course_interfaces__action__MoveDistance_FeedbackMessage * lhs, const course_interfaces__action__MoveDistance_FeedbackMessage * rhs);

/// Copy a action/MoveDistance message.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_FeedbackMessage__copy(
  const course_interfaces__action__MoveDistance_FeedbackMessage * input,
  course_interfaces__action__MoveDistance_FeedbackMessage * output);

/// Initialize array of action/MoveDistance messages.
/**
 * It allocates the memory for the number of elements and calls
 * course_interfaces__action__MoveDistance_FeedbackMessage__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_FeedbackMessage__Sequence__init(course_interfaces__action__MoveDistance_FeedbackMessage__Sequence * array, size_t size);

/// Finalize array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_FeedbackMessage__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_FeedbackMessage__Sequence__fini(course_interfaces__action__MoveDistance_FeedbackMessage__Sequence * array);

/// Create array of action/MoveDistance messages.
/**
 * It allocates the memory for the array and calls
 * course_interfaces__action__MoveDistance_FeedbackMessage__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
course_interfaces__action__MoveDistance_FeedbackMessage__Sequence *
course_interfaces__action__MoveDistance_FeedbackMessage__Sequence__create(size_t size);

/// Destroy array of action/MoveDistance messages.
/**
 * It calls
 * course_interfaces__action__MoveDistance_FeedbackMessage__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
void
course_interfaces__action__MoveDistance_FeedbackMessage__Sequence__destroy(course_interfaces__action__MoveDistance_FeedbackMessage__Sequence * array);

/// Check for action/MoveDistance message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_FeedbackMessage__Sequence__are_equal(const course_interfaces__action__MoveDistance_FeedbackMessage__Sequence * lhs, const course_interfaces__action__MoveDistance_FeedbackMessage__Sequence * rhs);

/// Copy an array of action/MoveDistance messages.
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
ROSIDL_GENERATOR_C_PUBLIC_course_interfaces
bool
course_interfaces__action__MoveDistance_FeedbackMessage__Sequence__copy(
  const course_interfaces__action__MoveDistance_FeedbackMessage__Sequence * input,
  course_interfaces__action__MoveDistance_FeedbackMessage__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // COURSE_INTERFACES__ACTION__DETAIL__MOVE_DISTANCE__FUNCTIONS_H_
