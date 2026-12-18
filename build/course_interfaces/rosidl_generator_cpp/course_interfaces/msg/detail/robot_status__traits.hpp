// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from course_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

#ifndef COURSE_INTERFACES__MSG__DETAIL__ROBOT_STATUS__TRAITS_HPP_
#define COURSE_INTERFACES__MSG__DETAIL__ROBOT_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "course_interfaces/msg/detail/robot_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace course_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const RobotStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: robot_name
  {
    out << "robot_name: ";
    rosidl_generator_traits::value_to_yaml(msg.robot_name, out);
    out << ", ";
  }

  // member: battery_percent
  {
    out << "battery_percent: ";
    rosidl_generator_traits::value_to_yaml(msg.battery_percent, out);
    out << ", ";
  }

  // member: is_moving
  {
    out << "is_moving: ";
    rosidl_generator_traits::value_to_yaml(msg.is_moving, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const RobotStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: robot_name
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "robot_name: ";
    rosidl_generator_traits::value_to_yaml(msg.robot_name, out);
    out << "\n";
  }

  // member: battery_percent
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "battery_percent: ";
    rosidl_generator_traits::value_to_yaml(msg.battery_percent, out);
    out << "\n";
  }

  // member: is_moving
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "is_moving: ";
    rosidl_generator_traits::value_to_yaml(msg.is_moving, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const RobotStatus & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace course_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use course_interfaces::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const course_interfaces::msg::RobotStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  course_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use course_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const course_interfaces::msg::RobotStatus & msg)
{
  return course_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<course_interfaces::msg::RobotStatus>()
{
  return "course_interfaces::msg::RobotStatus";
}

template<>
inline const char * name<course_interfaces::msg::RobotStatus>()
{
  return "course_interfaces/msg/RobotStatus";
}

template<>
struct has_fixed_size<course_interfaces::msg::RobotStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<course_interfaces::msg::RobotStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<course_interfaces::msg::RobotStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // COURSE_INTERFACES__MSG__DETAIL__ROBOT_STATUS__TRAITS_HPP_
