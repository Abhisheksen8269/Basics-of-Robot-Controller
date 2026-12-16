// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from course_interfaces:action/MoveDistance.idl
// generated code does not contain a copyright notice

#ifndef COURSE_INTERFACES__ACTION__DETAIL__MOVE_DISTANCE__STRUCT_H_
#define COURSE_INTERFACES__ACTION__DETAIL__MOVE_DISTANCE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in action/MoveDistance in the package course_interfaces.
typedef struct course_interfaces__action__MoveDistance_Goal
{
  double target_distance;
} course_interfaces__action__MoveDistance_Goal;

// Struct for a sequence of course_interfaces__action__MoveDistance_Goal.
typedef struct course_interfaces__action__MoveDistance_Goal__Sequence
{
  course_interfaces__action__MoveDistance_Goal * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} course_interfaces__action__MoveDistance_Goal__Sequence;


// Constants defined in the message

/// Struct defined in action/MoveDistance in the package course_interfaces.
typedef struct course_interfaces__action__MoveDistance_Result
{
  double final_distance;
  bool success;
} course_interfaces__action__MoveDistance_Result;

// Struct for a sequence of course_interfaces__action__MoveDistance_Result.
typedef struct course_interfaces__action__MoveDistance_Result__Sequence
{
  course_interfaces__action__MoveDistance_Result * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} course_interfaces__action__MoveDistance_Result__Sequence;


// Constants defined in the message

/// Struct defined in action/MoveDistance in the package course_interfaces.
typedef struct course_interfaces__action__MoveDistance_Feedback
{
  double current_distance;
} course_interfaces__action__MoveDistance_Feedback;

// Struct for a sequence of course_interfaces__action__MoveDistance_Feedback.
typedef struct course_interfaces__action__MoveDistance_Feedback__Sequence
{
  course_interfaces__action__MoveDistance_Feedback * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} course_interfaces__action__MoveDistance_Feedback__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'goal'
#include "course_interfaces/action/detail/move_distance__struct.h"

/// Struct defined in action/MoveDistance in the package course_interfaces.
typedef struct course_interfaces__action__MoveDistance_SendGoal_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
  course_interfaces__action__MoveDistance_Goal goal;
} course_interfaces__action__MoveDistance_SendGoal_Request;

// Struct for a sequence of course_interfaces__action__MoveDistance_SendGoal_Request.
typedef struct course_interfaces__action__MoveDistance_SendGoal_Request__Sequence
{
  course_interfaces__action__MoveDistance_SendGoal_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} course_interfaces__action__MoveDistance_SendGoal_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"

/// Struct defined in action/MoveDistance in the package course_interfaces.
typedef struct course_interfaces__action__MoveDistance_SendGoal_Response
{
  bool accepted;
  builtin_interfaces__msg__Time stamp;
} course_interfaces__action__MoveDistance_SendGoal_Response;

// Struct for a sequence of course_interfaces__action__MoveDistance_SendGoal_Response.
typedef struct course_interfaces__action__MoveDistance_SendGoal_Response__Sequence
{
  course_interfaces__action__MoveDistance_SendGoal_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} course_interfaces__action__MoveDistance_SendGoal_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"

/// Struct defined in action/MoveDistance in the package course_interfaces.
typedef struct course_interfaces__action__MoveDistance_GetResult_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
} course_interfaces__action__MoveDistance_GetResult_Request;

// Struct for a sequence of course_interfaces__action__MoveDistance_GetResult_Request.
typedef struct course_interfaces__action__MoveDistance_GetResult_Request__Sequence
{
  course_interfaces__action__MoveDistance_GetResult_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} course_interfaces__action__MoveDistance_GetResult_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'result'
// already included above
// #include "course_interfaces/action/detail/move_distance__struct.h"

/// Struct defined in action/MoveDistance in the package course_interfaces.
typedef struct course_interfaces__action__MoveDistance_GetResult_Response
{
  int8_t status;
  course_interfaces__action__MoveDistance_Result result;
} course_interfaces__action__MoveDistance_GetResult_Response;

// Struct for a sequence of course_interfaces__action__MoveDistance_GetResult_Response.
typedef struct course_interfaces__action__MoveDistance_GetResult_Response__Sequence
{
  course_interfaces__action__MoveDistance_GetResult_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} course_interfaces__action__MoveDistance_GetResult_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'feedback'
// already included above
// #include "course_interfaces/action/detail/move_distance__struct.h"

/// Struct defined in action/MoveDistance in the package course_interfaces.
typedef struct course_interfaces__action__MoveDistance_FeedbackMessage
{
  unique_identifier_msgs__msg__UUID goal_id;
  course_interfaces__action__MoveDistance_Feedback feedback;
} course_interfaces__action__MoveDistance_FeedbackMessage;

// Struct for a sequence of course_interfaces__action__MoveDistance_FeedbackMessage.
typedef struct course_interfaces__action__MoveDistance_FeedbackMessage__Sequence
{
  course_interfaces__action__MoveDistance_FeedbackMessage * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} course_interfaces__action__MoveDistance_FeedbackMessage__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // COURSE_INTERFACES__ACTION__DETAIL__MOVE_DISTANCE__STRUCT_H_
