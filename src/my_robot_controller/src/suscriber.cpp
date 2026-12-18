#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

// Global pointer so our simple function can print using the node
rclcpp::Node::SharedPtr global_node;

// Simple normal function that runs every time a message arrives
void receiveMessage(const std_msgs::msg::String::SharedPtr msg) {
  RCLCPP_INFO(global_node->get_logger(), "I heard: '%s'", msg->data.c_str());
}

// A plain, normal C++ class (no inheritance!)
class MySubscriber {
public:
  rclcpp::Node::SharedPtr node;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription;

  // Constructor
  MySubscriber() {
    node = std::make_shared<rclcpp::Node>("simple_subscriber");
    subscription = node->create_subscription<std_msgs::msg::String>(
      "chatter", 10, receiveMessage);
  }
};

int main(int argc, char * argv[]) {
  rclcpp::init(argc, argv);

  // Create a normal object (just like first-sem C++!)
  MySubscriber sub;
  global_node = sub.node;

  // Wait and listen for incoming messages
  rclcpp::spin(sub.node);

  rclcpp::shutdown();
  return 0;
}
