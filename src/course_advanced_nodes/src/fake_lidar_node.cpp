#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

using namespace std::chrono_literals;

// Job 1 (Sensor): Only reads distance and publishes it. Knows nothing about motors!
class FakeLidarNode : public rclcpp::Node {
public:
  FakeLidarNode() : Node("fake_lidar_node"), distance_(2.0f) {
    pub_ = this->create_publisher<std_msgs::msg::Float32>("obstacle_distance", 10);
    timer_ = this->create_wall_timer(1s, [this]() {
      std_msgs::msg::Float32 msg;
      msg.data = distance_;
      RCLCPP_INFO(this->get_logger(), "[Sensor] Distance = %.2f m", msg.data);
      pub_->publish(msg);

      // Simulate obstacle getting closer, then resetting
      distance_ = (distance_ > 0.4f) ? (distance_ - 0.4f) : 2.0f;
    });
  }

private:
  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
  float distance_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<FakeLidarNode>());
  rclcpp::shutdown();
  return 0;
}

