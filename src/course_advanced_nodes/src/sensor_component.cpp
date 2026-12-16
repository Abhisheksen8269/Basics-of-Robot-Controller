#include "course_advanced_nodes/sensor_component.hpp"
#include <chrono>
#include <memory>
#include <utility>
#include "rclcpp_components/register_node_macro.hpp"

using namespace std::chrono_literals;

namespace course_advanced_nodes {

SensorComponent::SensorComponent(const rclcpp::NodeOptions & options)
: Node("sensor_component", options), count_(0) {
  pub_ = this->create_publisher<std_msgs::msg::Int32>("component_data", 10);
  timer_ = this->create_wall_timer(1s, [this]() {
    auto msg = std::make_unique<std_msgs::msg::Int32>();
    msg->data = ++count_;

    // Print memory address so students can see ZERO-COPY in action!
    RCLCPP_INFO(this->get_logger(), "Publishing value=%d at memory address=%p",
                msg->data, static_cast<const void*>(msg.get()));
    pub_->publish(std::move(msg));
  });
}

}  // namespace course_advanced_nodes

RCLCPP_COMPONENTS_REGISTER_NODE(course_advanced_nodes::SensorComponent)

