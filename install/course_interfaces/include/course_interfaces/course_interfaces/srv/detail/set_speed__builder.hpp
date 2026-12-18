// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from course_interfaces:srv/SetSpeed.idl
// generated code does not contain a copyright notice

#ifndef COURSE_INTERFACES__SRV__DETAIL__SET_SPEED__BUILDER_HPP_
#define COURSE_INTERFACES__SRV__DETAIL__SET_SPEED__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "course_interfaces/srv/detail/set_speed__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace course_interfaces
{

namespace srv
{

namespace builder
{

class Init_SetSpeed_Request_target_speed
{
public:
  Init_SetSpeed_Request_target_speed()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::course_interfaces::srv::SetSpeed_Request target_speed(::course_interfaces::srv::SetSpeed_Request::_target_speed_type arg)
  {
    msg_.target_speed = std::move(arg);
    return std::move(msg_);
  }

private:
  ::course_interfaces::srv::SetSpeed_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::course_interfaces::srv::SetSpeed_Request>()
{
  return course_interfaces::srv::builder::Init_SetSpeed_Request_target_speed();
}

}  // namespace course_interfaces


namespace course_interfaces
{

namespace srv
{

namespace builder
{

class Init_SetSpeed_Response_message
{
public:
  explicit Init_SetSpeed_Response_message(::course_interfaces::srv::SetSpeed_Response & msg)
  : msg_(msg)
  {}
  ::course_interfaces::srv::SetSpeed_Response message(::course_interfaces::srv::SetSpeed_Response::_message_type arg)
  {
    msg_.message = std::move(arg);
    return std::move(msg_);
  }

private:
  ::course_interfaces::srv::SetSpeed_Response msg_;
};

class Init_SetSpeed_Response_success
{
public:
  Init_SetSpeed_Response_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_SetSpeed_Response_message success(::course_interfaces::srv::SetSpeed_Response::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_SetSpeed_Response_message(msg_);
  }

private:
  ::course_interfaces::srv::SetSpeed_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::course_interfaces::srv::SetSpeed_Response>()
{
  return course_interfaces::srv::builder::Init_SetSpeed_Response_success();
}

}  // namespace course_interfaces

#endif  // COURSE_INTERFACES__SRV__DETAIL__SET_SPEED__BUILDER_HPP_
