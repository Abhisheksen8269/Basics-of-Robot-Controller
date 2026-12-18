#include <chrono>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "tf2/exceptions.h"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"

using namespace std::chrono_literals;

class TfListenerNode : public rclcpp::Node {
public:
  TfListenerNode() : Node("tf_listener") {
    tf_buffer_ = std::make_unique<tf2_ros::Buffer>(this->get_clock());
    tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

    timer_ = this->create_wall_timer(500ms, [this]() { this->lookup_lidar(); });
  }

private:
  void lookup_lidar() {
    try {
      // Asks tf2: "Where is lidar_link in the odom frame right now?"
      // Notice tf2 automatically chains: odom -> base_link -> lidar_link!
      auto t = tf_buffer_->lookupTransform("odom", "lidar_link", tf2::TimePointZero);
      RCLCPP_INFO(this->get_logger(),
                  "lidar_link in odom: x=%.2f, y=%.2f, z=%.2f",
                  t.transform.translation.x,
                  t.transform.translation.y,
                  t.transform.translation.z);
    } catch (const tf2::TransformException & ex) {
      RCLCPP_WARN(this->get_logger(), "Waiting for transform odom -> lidar_link: %s", ex.what());
    }
  }

  std::unique_ptr<tf2_ros::Buffer> tf_buffer_;
  std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TfListenerNode>());
  rclcpp::shutdown();
  return 0;
}

