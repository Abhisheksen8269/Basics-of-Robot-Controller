#pragma once
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

namespace course_advanced_nodes {

class ProcessorComponent : public rclcpp::Node {
public:
  explicit ProcessorComponent(const rclcpp::NodeOptions & options);

private:
  rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr sub_;
};

}  // namespace course_advanced_nodes

