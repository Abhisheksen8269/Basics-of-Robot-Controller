// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from course_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

#ifndef COURSE_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_H_
#define COURSE_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'robot_name'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/RobotStatus in the package course_interfaces.
/**
  * Custom message: describes a robot's current status
 */
typedef struct course_interfaces__msg__RobotStatus
{
  rosidl_runtime_c__String robot_name;
  float battery_percent;
  bool is_moving;
} course_interfaces__msg__RobotStatus;

// Struct for a sequence of course_interfaces__msg__RobotStatus.
typedef struct course_interfaces__msg__RobotStatus__Sequence
{
  course_interfaces__msg__RobotStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} course_interfaces__msg__RobotStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // COURSE_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_H_
