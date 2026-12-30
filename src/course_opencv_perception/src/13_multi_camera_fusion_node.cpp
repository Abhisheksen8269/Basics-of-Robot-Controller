// ==============================================================
// File: 13_multi_camera_fusion_node.cpp
// Topic: Multi-Camera Fusion in ROS 2 (Simple Version)
// ==============================================================
//
// SIMPLE IDEA:
//   Two cameras (`cam_left` and `cam_right`) sit on opposite sides of `base_link`.
//   1. Each camera detects an object in its OWN local frame.
//   2. We convert BOTH detections into the robot's shared `base_link` frame.
//   3. If two detections are closer than 0.35 m, we FUSE (average) them!
// ==============================================================

#include <chrono>
#include <cmath>
#include <memory>
#include <string>
#include <vector>

#include "geometry_msgs/msg/transform_stamped.hpp"
#include "rclcpp/rclcpp.hpp"
#include "tf2/LinearMath/Quaternion.h"
#include "tf2/LinearMath/Transform.h"
#include "tf2/LinearMath/Vector3.h"
#include "tf2_ros/static_transform_broadcaster.h"
#include "visualization_msgs/msg/marker_array.hpp"

using namespace std::chrono_literals;

class MultiCameraFusionNode : public rclcpp::Node {
private:
    std::shared_ptr<tf2_ros::StaticTransformBroadcaster> tf_broadcaster_;
    rclcpp::Publisher<visualization_msgs::msg::MarkerArray>::SharedPtr marker_pub_;
    rclcpp::TimerBase::SharedPtr timer_;

    tf2::Transform base_T_left_;
    tf2::Transform base_T_right_;
    double tick_;

    geometry_msgs::msg::TransformStamped makeTransformMsg(
        const std::string& child_name, const tf2::Transform& tf)
    {
        geometry_msgs::msg::TransformStamped msg;
        msg.header.stamp = this->get_clock()->now();
        msg.header.frame_id = "base_link";
        msg.child_frame_id = child_name;
        msg.transform.translation.x = tf.getOrigin().x();
        msg.transform.translation.y = tf.getOrigin().y();
        msg.transform.translation.z = tf.getOrigin().z();
        msg.transform.rotation.x = tf.getRotation().x();
        msg.transform.rotation.y = tf.getRotation().y();
        msg.transform.rotation.z = tf.getRotation().z();
        msg.transform.rotation.w = tf.getRotation().w();
        return msg;
    }

    void setupCameraFrames() {
        tf2::Quaternion q_left;
        q_left.setRPY(0.0, 0.0, -0.26);
        base_T_left_ = tf2::Transform(q_left, tf2::Vector3(0.20, 0.25, 0.30));

        tf2::Quaternion q_right;
        q_right.setRPY(0.0, 0.0, 0.26);
        base_T_right_ = tf2::Transform(q_right, tf2::Vector3(0.20, -0.25, 0.30));

        std::vector<geometry_msgs::msg::TransformStamped> list;
        list.push_back(makeTransformMsg("cam_left", base_T_left_));
        list.push_back(makeTransformMsg("cam_right", base_T_right_));
        tf_broadcaster_->sendTransform(list);
    }

    void fuseAndPublish() {
        tick_ = tick_ + 0.1;

        // Simulated moving target seen by BOTH cameras (with small sensor noise)
        tf2::Vector3 real_obj(2.0, 0.4 * std::sin(tick_), 0.25);
        tf2::Vector3 seen_by_left = base_T_left_.inverse() * real_obj + tf2::Vector3(0.04, -0.03, 0.0);
        tf2::Vector3 seen_by_right = base_T_right_.inverse() * real_obj + tf2::Vector3(-0.03, 0.04, 0.0);

        // Extra object seen ONLY by Right camera
        tf2::Vector3 right_only_obj(1.8, -0.9, 0.25);
        tf2::Vector3 extra_by_right = base_T_right_.inverse() * right_only_obj;

        // Step 1: Convert all detections into base_link
        tf2::Vector3 left_in_base = base_T_left_ * seen_by_left;
        std::vector<tf2::Vector3> right_in_base;
        right_in_base.push_back(base_T_right_ * seen_by_right);
        right_in_base.push_back(base_T_right_ * extra_by_right);

        // Step 2: Fuse detections closer than 0.35 m
        std::vector<tf2::Vector3> fused;
        bool left_matched = false;

        for (int i = 0; i < (int)right_in_base.size(); i++) {
            double dist = left_in_base.distance(right_in_base[i]);
            if (!left_matched && dist < 0.35) {
                tf2::Vector3 average_pos = 0.5 * (left_in_base + right_in_base[i]);
                fused.push_back(average_pos);
                left_matched = true;
            } else {
                fused.push_back(right_in_base[i]);
            }
        }
        if (!left_matched) {
            fused.push_back(left_in_base);
        }

        RCLCPP_INFO_THROTTLE(
            this->get_logger(), *this->get_clock(), 1000,
            "Fused %d objects | Shared target=(%.2f, %.2f, %.2f)",
            (int)fused.size(), fused[0].x(), fused[0].y(), fused[0].z());

        // Publish green spheres for RViz2
        visualization_msgs::msg::MarkerArray markers;
        for (int i = 0; i < (int)fused.size(); i++) {
            visualization_msgs::msg::Marker m;
            m.header.frame_id = "base_link";
            m.header.stamp = this->get_clock()->now();
            m.ns = "fused_detections";
            m.id = i;
            m.type = visualization_msgs::msg::Marker::SPHERE;
            m.action = visualization_msgs::msg::Marker::ADD;
            m.pose.position.x = fused[i].x();
            m.pose.position.y = fused[i].y();
            m.pose.position.z = fused[i].z();
            m.pose.orientation.w = 1.0;
            m.scale.x = 0.25;
            m.scale.y = 0.25;
            m.scale.z = 0.25;
            m.color.r = 0.1f;
            m.color.g = 0.9f;
            m.color.b = 0.2f;
            m.color.a = 0.9f;
            markers.markers.push_back(m);
        }
        marker_pub_->publish(markers);
    }

public:
    MultiCameraFusionNode() : Node("multi_camera_fusion_node") {
        tick_ = 0.0;
        tf_broadcaster_ = std::make_shared<tf2_ros::StaticTransformBroadcaster>(this);
        marker_pub_ = this->create_publisher<visualization_msgs::msg::MarkerArray>("/fused_objects", 10);

        setupCameraFrames();
        timer_ = this->create_wall_timer(100ms, [this]() { this->fuseAndPublish(); });
        RCLCPP_INFO(this->get_logger(), "MultiCameraFusionNode running -> /fused_objects (frame: base_link)");
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<MultiCameraFusionNode> node = std::make_shared<MultiCameraFusionNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
