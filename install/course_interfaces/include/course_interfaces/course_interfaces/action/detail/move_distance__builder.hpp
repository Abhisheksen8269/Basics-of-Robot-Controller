// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from course_interfaces:action/MoveDistance.idl
// generated code does not contain a copyright notice

#ifndef COURSE_INTERFACES__ACTION__DETAIL__MOVE_DISTANCE__BUILDER_HPP_
#define COURSE_INTERFACES__ACTION__DETAIL__MOVE_DISTANCE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "course_interfaces/action/detail/move_distance__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace course_interfaces
{

namespace action
{

namespace builder
{

class Init_MoveDistance_Goal_target_distance
{
public:
  Init_MoveDistance_Goal_target_distance()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::course_interfaces::action::MoveDistance_Goal target_distance(::course_interfaces::action::MoveDistance_Goal::_target_distance_type arg)
  {
    msg_.target_distance = std::move(arg);
    return std::move(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_Goal msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::course_interfaces::action::MoveDistance_Goal>()
{
  return course_interfaces::action::builder::Init_MoveDistance_Goal_target_distance();
}

}  // namespace course_interfaces


namespace course_interfaces
{

namespace action
{

namespace builder
{

class Init_MoveDistance_Result_success
{
public:
  explicit Init_MoveDistance_Result_success(::course_interfaces::action::MoveDistance_Result & msg)
  : msg_(msg)
  {}
  ::course_interfaces::action::MoveDistance_Result success(::course_interfaces::action::MoveDistance_Result::_success_type arg)
  {
    msg_.success = std::move(arg);
    return std::move(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_Result msg_;
};

class Init_MoveDistance_Result_final_distance
{
public:
  Init_MoveDistance_Result_final_distance()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MoveDistance_Result_success final_distance(::course_interfaces::action::MoveDistance_Result::_final_distance_type arg)
  {
    msg_.final_distance = std::move(arg);
    return Init_MoveDistance_Result_success(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_Result msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::course_interfaces::action::MoveDistance_Result>()
{
  return course_interfaces::action::builder::Init_MoveDistance_Result_final_distance();
}

}  // namespace course_interfaces


namespace course_interfaces
{

namespace action
{

namespace builder
{

class Init_MoveDistance_Feedback_current_distance
{
public:
  Init_MoveDistance_Feedback_current_distance()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::course_interfaces::action::MoveDistance_Feedback current_distance(::course_interfaces::action::MoveDistance_Feedback::_current_distance_type arg)
  {
    msg_.current_distance = std::move(arg);
    return std::move(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_Feedback msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::course_interfaces::action::MoveDistance_Feedback>()
{
  return course_interfaces::action::builder::Init_MoveDistance_Feedback_current_distance();
}

}  // namespace course_interfaces


namespace course_interfaces
{

namespace action
{

namespace builder
{

class Init_MoveDistance_SendGoal_Request_goal
{
public:
  explicit Init_MoveDistance_SendGoal_Request_goal(::course_interfaces::action::MoveDistance_SendGoal_Request & msg)
  : msg_(msg)
  {}
  ::course_interfaces::action::MoveDistance_SendGoal_Request goal(::course_interfaces::action::MoveDistance_SendGoal_Request::_goal_type arg)
  {
    msg_.goal = std::move(arg);
    return std::move(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_SendGoal_Request msg_;
};

class Init_MoveDistance_SendGoal_Request_goal_id
{
public:
  Init_MoveDistance_SendGoal_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MoveDistance_SendGoal_Request_goal goal_id(::course_interfaces::action::MoveDistance_SendGoal_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_MoveDistance_SendGoal_Request_goal(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_SendGoal_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::course_interfaces::action::MoveDistance_SendGoal_Request>()
{
  return course_interfaces::action::builder::Init_MoveDistance_SendGoal_Request_goal_id();
}

}  // namespace course_interfaces


namespace course_interfaces
{

namespace action
{

namespace builder
{

class Init_MoveDistance_SendGoal_Response_stamp
{
public:
  explicit Init_MoveDistance_SendGoal_Response_stamp(::course_interfaces::action::MoveDistance_SendGoal_Response & msg)
  : msg_(msg)
  {}
  ::course_interfaces::action::MoveDistance_SendGoal_Response stamp(::course_interfaces::action::MoveDistance_SendGoal_Response::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_SendGoal_Response msg_;
};

class Init_MoveDistance_SendGoal_Response_accepted
{
public:
  Init_MoveDistance_SendGoal_Response_accepted()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MoveDistance_SendGoal_Response_stamp accepted(::course_interfaces::action::MoveDistance_SendGoal_Response::_accepted_type arg)
  {
    msg_.accepted = std::move(arg);
    return Init_MoveDistance_SendGoal_Response_stamp(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_SendGoal_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::course_interfaces::action::MoveDistance_SendGoal_Response>()
{
  return course_interfaces::action::builder::Init_MoveDistance_SendGoal_Response_accepted();
}

}  // namespace course_interfaces


namespace course_interfaces
{

namespace action
{

namespace builder
{

class Init_MoveDistance_GetResult_Request_goal_id
{
public:
  Init_MoveDistance_GetResult_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::course_interfaces::action::MoveDistance_GetResult_Request goal_id(::course_interfaces::action::MoveDistance_GetResult_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return std::move(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_GetResult_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::course_interfaces::action::MoveDistance_GetResult_Request>()
{
  return course_interfaces::action::builder::Init_MoveDistance_GetResult_Request_goal_id();
}

}  // namespace course_interfaces


namespace course_interfaces
{

namespace action
{

namespace builder
{

class Init_MoveDistance_GetResult_Response_result
{
public:
  explicit Init_MoveDistance_GetResult_Response_result(::course_interfaces::action::MoveDistance_GetResult_Response & msg)
  : msg_(msg)
  {}
  ::course_interfaces::action::MoveDistance_GetResult_Response result(::course_interfaces::action::MoveDistance_GetResult_Response::_result_type arg)
  {
    msg_.result = std::move(arg);
    return std::move(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_GetResult_Response msg_;
};

class Init_MoveDistance_GetResult_Response_status
{
public:
  Init_MoveDistance_GetResult_Response_status()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MoveDistance_GetResult_Response_result status(::course_interfaces::action::MoveDistance_GetResult_Response::_status_type arg)
  {
    msg_.status = std::move(arg);
    return Init_MoveDistance_GetResult_Response_result(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_GetResult_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::course_interfaces::action::MoveDistance_GetResult_Response>()
{
  return course_interfaces::action::builder::Init_MoveDistance_GetResult_Response_status();
}

}  // namespace course_interfaces


namespace course_interfaces
{

namespace action
{

namespace builder
{

class Init_MoveDistance_FeedbackMessage_feedback
{
public:
  explicit Init_MoveDistance_FeedbackMessage_feedback(::course_interfaces::action::MoveDistance_FeedbackMessage & msg)
  : msg_(msg)
  {}
  ::course_interfaces::action::MoveDistance_FeedbackMessage feedback(::course_interfaces::action::MoveDistance_FeedbackMessage::_feedback_type arg)
  {
    msg_.feedback = std::move(arg);
    return std::move(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_FeedbackMessage msg_;
};

class Init_MoveDistance_FeedbackMessage_goal_id
{
public:
  Init_MoveDistance_FeedbackMessage_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MoveDistance_FeedbackMessage_feedback goal_id(::course_interfaces::action::MoveDistance_FeedbackMessage::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_MoveDistance_FeedbackMessage_feedback(msg_);
  }

private:
  ::course_interfaces::action::MoveDistance_FeedbackMessage msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::course_interfaces::action::MoveDistance_FeedbackMessage>()
{
  return course_interfaces::action::builder::Init_MoveDistance_FeedbackMessage_goal_id();
}

}  // namespace course_interfaces

#endif  // COURSE_INTERFACES__ACTION__DETAIL__MOVE_DISTANCE__BUILDER_HPP_
