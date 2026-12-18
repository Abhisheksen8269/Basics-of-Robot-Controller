// ==============================================================
// File: 11_qos_talker.cpp
// Concept: QoS Profiles (Quality of Service - Delivery Rules)
// ==============================================================
//
// PHYSICAL ANALOGY:
//   1. RELIABILITY:
//      - `reliable`    = Registered mail (must arrive, retries if lost). Good for commands.
//      - `best_effort` = Live radio stream (if one frame drops, skip it & send latest). Good for sensors.
//   2. DURABILITY:
//      - `volatile`        = Live TV (late viewers miss old episodes).
//      - `transient_local` = WhatsApp pinned message (late joiners still receive the last message!).
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 03 (`if/else`): Choose `best_effort()` vs `reliable()` based on parameter.
//   - File 09 (`class` & `.` operator): `rclcpp::QoS qos(10);` is just an object
//     whose methods `.best_effort()` / `.reliable()` we call!
//
// NEW C++ EXTRAS USED HERE (and WHY):
//   - `rclcpp::QoS` (From `rclcpp`): A configuration object passed into
//     `create_publisher("qos_topic", qos)` instead of a plain queue number `10`.
// ==============================================================

#include <chrono>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;

class QosTalker : public rclcpp::Node {
private:
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    int count_;

    void sendNext() {
        count_ = count_ + 1;
        std_msgs::msg::String msg;
        msg.data = "QoS Msg #" + std::to_string(count_);
        RCLCPP_INFO(this->get_logger(), "Sending: %s", msg.data.c_str());
        pub_->publish(msg);
    }

public:
    QosTalker() : Node("qos_talker") {
        count_ = 0;

        // Parameters let you test different QoS combinations without recompiling!
        this->declare_parameter<std::string>("reliability", "best_effort");
        this->declare_parameter<bool>("transient_local", false);

        
        std::string rel = this->get_parameter("reliability").as_string();
        bool transient = this->get_parameter("transient_local").as_bool();

        // Build a QoS settings object (history depth = 10)
        rclcpp::QoS qos(10);

        if (rel == "best_effort") {
            qos.best_effort();
        } else {
            qos.reliable();
        }

        if (transient) {
            qos.transient_local();
        } else {
            qos.durability_volatile();
        }

        pub_ = this->create_publisher<std_msgs::msg::String>("qos_topic", qos);
        timer_ = this->create_wall_timer(
            1s,
            [this]() {
                this->sendNext();
            }
        );

        RCLCPP_INFO(this->get_logger(), "QosTalker ready (reliability=%s, transient_local=%s)",
                    rel.c_str(), transient ? "true" : "false");
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<QosTalker> node = std::make_shared<QosTalker>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}


