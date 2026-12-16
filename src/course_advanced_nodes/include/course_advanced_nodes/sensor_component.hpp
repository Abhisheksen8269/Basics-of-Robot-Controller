#pragma once
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

namespace course_advanced_nodes {

// Composable Node: constructor takes rclcpp::NodeOptions, NO main() needed!
class SensorComponent : public rclcpp::Node {
public:
  explicit SensorComponent(const rclcpp::NodeOptions & options);

private:
  rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
  int count_;
};

}  // namespace course_advanced_nodes

