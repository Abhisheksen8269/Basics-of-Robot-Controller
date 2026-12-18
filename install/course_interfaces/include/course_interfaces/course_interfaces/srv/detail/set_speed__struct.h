// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from course_interfaces:srv/SetSpeed.idl
// generated code does not contain a copyright notice

#ifndef COURSE_INTERFACES__SRV__DETAIL__SET_SPEED__STRUCT_H_
#define COURSE_INTERFACES__SRV__DETAIL__SET_SPEED__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in srv/SetSpeed in the package course_interfaces.
typedef struct course_interfaces__srv__SetSpeed_Request
{
  double target_speed;
} course_interfaces__srv__SetSpeed_Request;

// Struct for a sequence of course_interfaces__srv__SetSpeed_Request.
typedef struct course_interfaces__srv__SetSpeed_Request__Sequence
{
  course_interfaces__srv__SetSpeed_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} course_interfaces__srv__SetSpeed_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'message'
#include "rosidl_runtime_c/string.h"

/// Struct defined in srv/SetSpeed in the package course_interfaces.
typedef struct course_interfaces__srv__SetSpeed_Response
{
  bool success;
  rosidl_runtime_c__String message;
} course_interfaces__srv__SetSpeed_Response;

// Struct for a sequence of course_interfaces__srv__SetSpeed_Response.
typedef struct course_interfaces__srv__SetSpeed_Response__Sequence
{
  course_interfaces__srv__SetSpeed_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} course_interfaces__srv__SetSpeed_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // COURSE_INTERFACES__SRV__DETAIL__SET_SPEED__STRUCT_H_
