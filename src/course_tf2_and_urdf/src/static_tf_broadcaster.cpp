#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2_ros/static_transform_broadcaster.h"

class StaticLidarFrameNode : public rclcpp::Node {
public:
  StaticLidarFrameNode() : Node("static_lidar_tf_broadcaster") {
    broadcaster_ = std::make_shared<tf2_ros::StaticTransformBroadcaster>(this);
    publish_static_transform();
  }

private:
  void publish_static_transform() {
    geometry_msgs::msg::TransformStamped t;
    t.header.stamp = this->get_clock()->now();
    t.header.frame_id = "base_link";   // Parent frame (robot center)
    t.child_frame_id = "lidar_link";   // Child frame (sensor mounted on robot)

    // LiDAR is bolted 0.15m forward and 0.20m above base_link (never moves)
    t.transform.translation.x = 0.15;
    t.transform.translation.y = 0.0;
    t.transform.translation.z = 0.20;
    t.transform.rotation.w = 1.0;

    broadcaster_->sendTransform(t);
    RCLCPP_INFO(this->get_logger(), "Published static transform: base_link -> lidar_link");
  }

  std::shared_ptr<tf2_ros::StaticTransformBroadcaster> broadcaster_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StaticLidarFrameNode>());
  rclcpp::shutdown();
  return 0;
}

