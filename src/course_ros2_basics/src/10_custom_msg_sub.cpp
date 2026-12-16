// ==============================================================
// File: 10_custom_msg_sub.cpp
// Concept: Subscribing to a Custom Message (`RobotStatus.msg`)
// ==============================================================
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 07 (Pointers `->`): `msg->robot_name`, `msg->battery_percent`,
//     `msg->is_moving` read the fields out of our custom ROS struct pointer!
//   - File 03 (`if/else`): Print a low-battery warning when `battery_percent <= 15`.
//
// NEW C++ EXTRAS USED HERE (and WHY):
//   - Same `RobotStatus` header generated from `course_interfaces/msg/RobotStatus.msg`.
// ==============================================================

#include "rclcpp/rclcpp.hpp"
#include "course_interfaces/msg/robot_status.hpp"

using RobotStatus = course_interfaces::msg::RobotStatus;

class StatusSubscriber : public rclcpp::Node {
private:
    rclcpp::Subscription<RobotStatus>::SharedPtr sub_;

    void onStatus(const RobotStatus::SharedPtr msg) {
        if (msg->battery_percent <= 15.0f) {
            RCLCPP_WARN(this->get_logger(), "LOW BATTERY! %s at %.1f%% (stopped!)",
                        msg->robot_name.c_str(), msg->battery_percent);
        } else {
            RCLCPP_INFO(this->get_logger(), "Status -> name=%s, battery=%.1f%%, moving=%s",
                        msg->robot_name.c_str(),
                        msg->battery_percent,
                        msg->is_moving ? "YES" : "NO");
        }
    }

public:
    StatusSubscriber() : Node("status_subscriber") {
        sub_ = this->create_subscription<RobotStatus>(
            "robot_status",
            10,
            [this](const RobotStatus::SharedPtr msg) {
                this->onStatus(msg);
            }
        );
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<StatusSubscriber> node = std::make_shared<StatusSubscriber>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
