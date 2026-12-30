// ==============================================================
// File: obstacle_avoid_nav_node.cpp
// Concept: Local Path Navigation + Obstacle Avoidance (Gazebo & RViz)
// ==============================================================
//
// HOW IT WORKS (Simple 3-Step Robot Loop):
//   1. READ ODOMETRY (/model/course_bot/odometry):
//      Know where the robot is (x, y, yaw) and how far it is from the Goal.
//   2. READ LIDAR (/scan):
//      Check the closest obstacle in 3 zones: FRONT, LEFT, and RIGHT.
//   3. PUBLISH VELOCITY (/model/course_bot/cmd_vel):
//      - Reached goal?           -> Stop!
//      - Blocked straight ahead?   -> Stop & turn toward the more open side.
//      - Obstacle nearby?        -> Slow down & steer away from it.
//      - Wall beside our wheel?  -> Drive straight before turning into it.
//      - Clear path?             -> Steer smoothly toward the Goal!
//
// RVIZ EXTRAS:
//   - Publishes `/goal_marker` (green sphere at the target)
//   - Publishes `/robot_path`  (trail of poses the robot drove)
//   - Subscribes `/goal_pose`  (click "2D Goal Pose" in RViz to set a new goal!)
// ==============================================================

#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>
#include <memory>
#include <vector>

#include "geometry_msgs/msg/pose_stamped.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "nav_msgs/msg/path.hpp"
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "tf2/LinearMath/Matrix3x3.h"
#include "tf2/LinearMath/Quaternion.h"
#include "visualization_msgs/msg/marker.hpp"

using namespace std::chrono_literals;

class ObstacleAvoidNavigator : public rclcpp::Node {
private:
    // ROS publishers & subscribers
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_pub_;
    rclcpp::Publisher<nav_msgs::msg::Path>::SharedPtr path_pub_;
    rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr marker_pub_;

    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_;
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr goal_sub_;
    rclcpp::TimerBase::SharedPtr control_timer_;

    // Robot state (updated by odometry)
    double robot_x_ = 0.0;
    double robot_y_ = 0.0;
    double robot_yaw_ = 0.0;
    bool has_odom_ = false;

    // LiDAR sector distances (updated by /scan)
    double min_front_ = 10.0;
    double min_left_ = 10.0;
    double min_right_ = 10.0;
    bool has_scan_ = false;

    // Goal & tuning parameters
    double goal_x_ = 3.5;
    double goal_y_ = 0.0;
    double goal_tolerance_ = 0.25;
    double stop_distance_ = 0.55;
    double caution_distance_ = 1.05;
    double side_safe_distance_ = 0.52;

    // Remembers turn direction while blocked in front so robot doesn't wiggle
    bool is_avoiding_ = false;
    double turn_direction_ = 1.0;  // +1.0 = left, -1.0 = right
    bool goal_reached_logged_ = false;

    // Trail for RViz Path display
    nav_msgs::msg::Path driven_path_;

    // Keep angles cleanly in [-pi, +pi]
    double normalizeAngle(double angle) {
        while (angle > M_PI) {
            angle -= 2.0 * M_PI;
        }
        while (angle < -M_PI) {
            angle += 2.0 * M_PI;
        }
        return angle;
    }

    double clampValue(double val, double min_val, double max_val) {
        return std::max(min_val, std::min(val, max_val));
    }

    void onOdometry(const nav_msgs::msg::Odometry::SharedPtr msg) {
        robot_x_ = msg->pose.pose.position.x;
        robot_y_ = msg->pose.pose.position.y;

        tf2::Quaternion q(
            msg->pose.pose.orientation.x,
            msg->pose.pose.orientation.y,
            msg->pose.pose.orientation.z,
            msg->pose.pose.orientation.w);
        double roll = 0.0;
        double pitch = 0.0;
        tf2::Matrix3x3(q).getRPY(roll, pitch, robot_yaw_);

        has_odom_ = true;

        // Record point into RViz Path if moved at least 5 cm from last point
        bool add_point = driven_path_.poses.empty();
        if (!add_point) {
            const auto& last = driven_path_.poses.back().pose.position;
            if (std::hypot(robot_x_ - last.x, robot_y_ - last.y) > 0.05) {
                add_point = true;
            }
        }
        if (add_point) {
            geometry_msgs::msg::PoseStamped pose;
            pose.header.frame_id = "odom";
            pose.header.stamp = msg->header.stamp;
            pose.pose = msg->pose.pose;
            driven_path_.poses.push_back(pose);
            driven_path_.header.stamp = msg->header.stamp;
            path_pub_->publish(driven_path_);
        }
    }

    
    void onScan(const sensor_msgs::msg::LaserScan::SharedPtr scan) {
        double front = scan->range_max;
        double left = scan->range_max;
        double right = scan->range_max;

        for (size_t i = 0; i < scan->ranges.size(); ++i) {
            float raw_r = scan->ranges[i];
            double r = scan->range_max;
            if (std::isfinite(raw_r) && raw_r >= scan->range_min && raw_r <= scan->range_max) {
                r = static_cast<double>(raw_r);
            }

            double angle = normalizeAngle(scan->angle_min + static_cast<double>(i) * scan->angle_increment);

            // Front cone: -30 deg to +30 deg
            if (angle >= -0.52 && angle <= 0.52) {
                front = std::min(front, r);
            }
            // Front-left cone: +20 deg to +85 deg
            if (angle > 0.35 && angle <= 1.48) {
                left = std::min(left, r);
            }
            // Front-right cone: -85 deg to -20 deg
            if (angle >= -1.48 && angle < -0.35) {
                right = std::min(right, r);
            }
        }

        min_front_ = front;
        min_left_ = left;
        min_right_ = right;
        has_scan_ = true;
    }

    // Allows clicking "2D Goal Pose" in RViz2 to send a new goal live!
    void onNewGoal(const geometry_msgs::msg::PoseStamped::SharedPtr msg) {
        goal_x_ = msg->pose.position.x;
        goal_y_ = msg->pose.position.y;
        goal_reached_logged_ = false;
        driven_path_.poses.clear();
        RCLCPP_INFO(this->get_logger(), "New goal received: (%.2f, %.2f)", goal_x_, goal_y_);
        publishGoalMarker();
    }

    void publishGoalMarker() {
        visualization_msgs::msg::Marker marker;
        marker.header.frame_id = "odom";
        marker.header.stamp = this->get_clock()->now();
        marker.ns = "navigation_goal";
        marker.id = 0;
        marker.type = visualization_msgs::msg::Marker::SPHERE;
        marker.action = visualization_msgs::msg::Marker::ADD;

        marker.pose.position.x = goal_x_;
        marker.pose.position.y = goal_y_;
        marker.pose.position.z = 0.25;
        marker.pose.orientation.w = 1.0;

        marker.scale.x = 0.30;
        marker.scale.y = 0.30;
        marker.scale.z = 0.30;

        marker.color.r = 0.1f;
        marker.color.g = 0.9f;
        marker.color.b = 0.2f;
        marker.color.a = 0.9f;

        marker_pub_->publish(marker);
    }

    void controlLoop() {
        publishGoalMarker();

        if (!has_odom_ || !has_scan_) {
            RCLCPP_INFO_THROTTLE(
                this->get_logger(), *this->get_clock(), 2000,
                "Waiting for topics... odom=%s, scan=%s",
                has_odom_ ? "OK" : "MISSING",
                has_scan_ ? "OK" : "MISSING");
            return;
        }

        geometry_msgs::msg::Twist cmd;

        double dx = goal_x_ - robot_x_;
        double dy = goal_y_ - robot_y_;
        double dist_to_goal = std::hypot(dx, dy);

        // 1. Check if we arrived at the goal
        if (dist_to_goal < goal_tolerance_) {
            cmd.linear.x = 0.0;
            cmd.angular.z = 0.0;
            cmd_pub_->publish(cmd);

            if (!goal_reached_logged_) {
                RCLCPP_INFO(this->get_logger(), "GOAL REACHED at (%.2f, %.2f)!", robot_x_, robot_y_);
                goal_reached_logged_ = true;
            }
            return;
        }

        goal_reached_logged_ = false;

        double desired_yaw = std::atan2(dy, dx);
        double angle_error = normalizeAngle(desired_yaw - robot_yaw_);

        // 2. Local obstacle avoidance + go-to-goal decision
        if (min_front_ < stop_distance_) {
            // Pick a turn direction ONCE when entering avoidance so we never wiggle
            if (!is_avoiding_) {
                turn_direction_ = (min_left_ >= min_right_ - 0.05) ? 1.0 : -1.0;
                is_avoiding_ = true;
            }
            cmd.linear.x = 0.0;
            cmd.angular.z = 0.85 * turn_direction_;
            RCLCPP_INFO_THROTTLE(
                this->get_logger(), *this->get_clock(), 1000,
                "[AVOID STOP] Front=%.2fm -> turning %s",
                min_front_, (turn_direction_ > 0.0) ? "LEFT" : "RIGHT");
        } else if (min_front_ < caution_distance_) {
            // Pick a turn direction ONCE when entering avoidance so we never wiggle
            if (!is_avoiding_) {
                turn_direction_ = (min_left_ >= min_right_ - 0.05) ? 1.0 : -1.0;
                is_avoiding_ = true;
            }
            cmd.linear.x = 0.20;
            cmd.angular.z = 0.90 * turn_direction_;
            RCLCPP_INFO_THROTTLE(
                this->get_logger(), *this->get_clock(), 1000,
                "[AVOID CURVE] Front=%.2fm (L=%.2f, R=%.2f) -> steering %s",
                min_front_, min_left_, min_right_,
                (turn_direction_ > 0.0) ? "LEFT" : "RIGHT");
        } else if ((min_right_ < side_safe_distance_ && angle_error < 0.0) ||
                   (min_left_ < side_safe_distance_ && angle_error > 0.0)) {
            is_avoiding_ = false;
            // Obstacle is still beside our wheel: pass it straight before turning back!
            cmd.linear.x = 0.28;
            cmd.angular.z = 0.0;
        } else {
            is_avoiding_ = false;
            // Path is clear: drive toward the goal
            cmd.angular.z = clampValue(1.2 * angle_error, -1.0, 1.0);
            if (std::abs(angle_error) > 0.65) {
                cmd.linear.x = 0.12;  // Turn sharply first before speeding up
            } else {
                cmd.linear.x = 0.35;
            }
        }

        cmd_pub_->publish(cmd);
    }

public:
    ObstacleAvoidNavigator() : Node("obstacle_avoid_nav_node") {
        // Parameters so you can easily change the goal from terminal or launch file
        this->declare_parameter<double>("goal_x", 3.5);
        this->declare_parameter<double>("goal_y", 0.0);
        this->declare_parameter<double>("goal_tolerance", 0.25);

        goal_x_ = this->get_parameter("goal_x").as_double();
        goal_y_ = this->get_parameter("goal_y").as_double();
        goal_tolerance_ = this->get_parameter("goal_tolerance").as_double();

        driven_path_.header.frame_id = "odom";

        cmd_pub_ = this->create_publisher<geometry_msgs::msg::Twist>(
            "/model/course_bot/cmd_vel", 10);
        path_pub_ = this->create_publisher<nav_msgs::msg::Path>(
            "/robot_path", 10);
        marker_pub_ = this->create_publisher<visualization_msgs::msg::Marker>(
            "/goal_marker", 10);

        // SensorDataQoS (Best Effort) works smoothly with Gazebo /scan bridges
        scan_sub_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
            "/scan", rclcpp::SensorDataQoS(),
            [this](const sensor_msgs::msg::LaserScan::SharedPtr msg) {
                this->onScan(msg);
            });

        odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
            "/model/course_bot/odometry", 10,
            [this](const nav_msgs::msg::Odometry::SharedPtr msg) {
                this->onOdometry(msg);
            });

        goal_sub_ = this->create_subscription<geometry_msgs::msg::PoseStamped>(
            "/goal_pose", 10,
            [this](const geometry_msgs::msg::PoseStamped::SharedPtr msg) {
                this->onNewGoal(msg);
            });

        control_timer_ = this->create_wall_timer(
            100ms, [this]() { this->controlLoop(); });

        RCLCPP_INFO(this->get_logger(),
                    "ObstacleAvoidNavigator started! Navigating to goal (%.2f, %.2f)",
                    goal_x_, goal_y_);
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ObstacleAvoidNavigator>());
    rclcpp::shutdown();
    return 0;
}

