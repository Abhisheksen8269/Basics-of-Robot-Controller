// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from course_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

#ifndef COURSE_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_
#define COURSE_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "course_interfaces/msg/detail/robot_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace course_interfaces
{

namespace msg
{

namespace builder
{

class Init_RobotStatus_is_moving
{
public:
  explicit Init_RobotStatus_is_moving(::course_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  ::course_interfaces::msg::RobotStatus is_moving(::course_interfaces::msg::RobotStatus::_is_moving_type arg)
  {
    msg_.is_moving = std::move(arg);
    return std::move(msg_);
  }

private:
  ::course_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_battery_percent
{
public:
  explicit Init_RobotStatus_battery_percent(::course_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_is_moving battery_percent(::course_interfaces::msg::RobotStatus::_battery_percent_type arg)
  {
    msg_.battery_percent = std::move(arg);
    return Init_RobotStatus_is_moving(msg_);
  }

private:
  ::course_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_robot_name
{
public:
  Init_RobotStatus_robot_name()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RobotStatus_battery_percent robot_name(::course_interfaces::msg::RobotStatus::_robot_name_type arg)
  {
    msg_.robot_name = std::move(arg);
    return Init_RobotStatus_battery_percent(msg_);
  }

private:
  ::course_interfaces::msg::RobotStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::course_interfaces::msg::RobotStatus>()
{
  return course_interfaces::msg::builder::Init_RobotStatus_robot_name();
}

}  // namespace course_interfaces

#endif  // COURSE_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_
