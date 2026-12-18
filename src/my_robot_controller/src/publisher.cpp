#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

// A plain, normal C++ class
class MyPublisher {
public:
  rclcpp::Node::SharedPtr node;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher;
  int count;

  MyPublisher() {
    node = std::make_shared<rclcpp::Node>("simple_publisher");
    publisher = node->create_publisher<std_msgs::msg::String>("chatter", 10);
    count = 0;
  }

  void sendMessage() {
    std_msgs::msg::String message;
    message.data = "Hello ROS 2! Count: " + std::to_string(count);
    count++;

    RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message.data.c_str());
    publisher->publish(message);
  }
};

int main(int argc, char * argv[]) {
  rclcpp::init(argc, argv);

  MyPublisher pub;

  rclcpp::WallRate loop_rate(std::chrono::seconds(1));

  while (rclcpp::ok()) {
    pub.sendMessage();
    rclcpp::spin_some(pub.node);
    loop_rate.sleep();
  }

  rclcpp::shutdown();
  return 0;
}
