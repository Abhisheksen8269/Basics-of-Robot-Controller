// ==============================================================
// File: 09_custom_msg_pub.cpp
// Concept: Publishing a Custom Message (`RobotStatus.msg`)
// ==============================================================
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 08 (`struct`!): In C++, you wrote:
//       struct Position { int x; int y; };
//     In ROS 2, `course_interfaces/msg/RobotStatus.msg` is literally a
//     cross-language `struct` with 3 fields:
//       string robot_name
//       float32 battery_percent
//       bool is_moving
//   - File 03 (`if/else`): Used to reset battery to 100% when it drops low.
//
// NEW C++ EXTRAS USED HERE (and WHY):
//   1. `#include "course_interfaces/msg/robot_status.hpp"`
//      Notice: ROS 2 converts CamelCase file name `RobotStatus.msg` into
//      snake_case header `robot_status.hpp` automatically during `colcon build`!
//   2. `100.0f` (`float` literal):
//      In `RobotStatus.msg`, `battery_percent` is `float32` (32-bit `float`),
//      so we write `100.0f` instead of `100.0` (`double`).
// ==============================================================

#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "course_interfaces/msg/robot_status.hpp"

using namespace std::chrono_literals;
using RobotStatus = course_interfaces::msg::RobotStatus;

class StatusPublisher : public rclcpp::Node {
private:
    rclcpp::Publisher<RobotStatus>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    float battery_;

    void publishStatus() {
        // Fill our custom "ROS struct" fields using the dot '.' operator (File 08)
        RobotStatus msg;
        msg.robot_name = "rover_1";
        msg.battery_percent = battery_;

        if (battery_ > 15.0f) {
            msg.is_moving = true;
        } else {
            msg.is_moving = false;
        }

        RCLCPP_INFO(this->get_logger(), "Publishing -> %s | battery=%.1f%% | moving=%s",
                    msg.robot_name.c_str(),
                    msg.battery_percent,
                    msg.is_moving ? "true" : "false");

        pub_->publish(msg);

        // Drain battery by 5% each tick, recharge back to 100% below 10%
        if (battery_ > 10.0f) {
            battery_ = battery_ - 5.0f;
        } else {
            battery_ = 100.0f;
        }
    }

public:
    StatusPublisher() : Node("status_publisher") {
        battery_ = 100.0f;
        pub_ = this->create_publisher<RobotStatus>("robot_status", 10);

        timer_ = this->create_wall_timer(
            1s,
            [this]() {
                this->publishStatus();
            }
        );
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<StatusPublisher> node = std::make_shared<StatusPublisher>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
