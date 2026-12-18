#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

// Job 3 (Actuator): Only listens to speed commands and drives motors.
class MotorDriverNode : public rclcpp::Node {
public:
  MotorDriverNode() : Node("motor_driver_node") {
    sub_ = this->create_subscription<std_msgs::msg::Float32>(
      "cmd_speed", 10,
      [this](const std_msgs::msg::Float32::SharedPtr msg) {
        if (msg->data == 0.0f) {
          RCLCPP_WARN(this->get_logger(), "[Motors] BRAKE! (speed = 0.0)");
        } else {
          RCLCPP_INFO(this->get_logger(), "[Motors] Driving at %.1f m/s", msg->data);
        }
      });
  }

private:
  rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr sub_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MotorDriverNode>());
  rclcpp::shutdown();
  return 0;
}

