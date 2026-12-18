#include "course_advanced_nodes/processor_component.hpp"
#include <memory>
#include "rclcpp_components/register_node_macro.hpp"

namespace course_advanced_nodes {

ProcessorComponent::ProcessorComponent(const rclcpp::NodeOptions & options)
: Node("processor_component", options) {
  sub_ = this->create_subscription<std_msgs::msg::Int32>(
    "component_data", 10,
    [this](std_msgs::msg::Int32::UniquePtr msg) {
      // If intra-process zero-copy is enabled, this address matches SensorComponent's!
      RCLCPP_INFO(this->get_logger(), "Received value=%d at memory address=%p",
                  msg->data, static_cast<const void*>(msg.get()));
    });
}

}  // namespace course_advanced_nodes

RCLCPP_COMPONENTS_REGISTER_NODE(course_advanced_nodes::ProcessorComponent)

