#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

// Job 2 (Brain): Only decides speed from distance. Swappable without changing hardware!
class ObstacleAvoiderNode : public rclcpp::Node {
public:
  ObstacleAvoiderNode() : Node("obstacle_avoider_node") {
    pub_ = this->create_publisher<std_msgs::msg::Float32>("cmd_speed", 10);
    sub_ = this->create_subscription<std_msgs::msg::Float32>(
      "obstacle_distance", 10,
      [this](const std_msgs::msg::Float32::SharedPtr msg) {
        std_msgs::msg::Float32 cmd;
        cmd.data = (msg->data < 0.8f) ? 0.0f : 1.0f;
        RCLCPP_INFO(this->get_logger(), "[Brain] Dist=%.2f m -> cmd_speed=%.1f",
                    msg->data, cmd.data);
        pub_->publish(cmd);
      });
  }

private:
  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr pub_;
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr sub_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ObstacleAvoiderNode>());
  rclcpp::shutdown();
  return 0;
}

