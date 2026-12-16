// ==============================================================
// File: 12_qos_listener.cpp
// Concept: QoS Profiles (Testing Compatible vs Incompatible QoS)
// ==============================================================
//
// GOLDEN RULE OF QoS:
//   Publisher and Subscriber MUST have compatible QoS rules!
//   Example: If Talker is `best_effort` and Listener demands `reliable`,
//   ROS 2 refuses to connect them (Listener stays silent!).
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 03 (`if/else`) + File 09 (`.method()` calls on `qos` object).
// ==============================================================

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <string>

class QosListener : public rclcpp::Node {
private:
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr sub_;

    void onMessage(const std_msgs::msg::String::SharedPtr msg) {
        RCLCPP_INFO(this->get_logger(), "Received: %s", msg->data.c_str());
    }

public:
    QosListener() : Node("qos_listener") {
        this->declare_parameter<std::string>("reliability", "best_effort");
        this->declare_parameter<bool>("transient_local", false);

        std::string rel = this->get_parameter("reliability").as_string();
        bool transient = this->get_parameter("transient_local").as_bool();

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

        sub_ = this->create_subscription<std_msgs::msg::String>(
            "qos_topic",
            qos,
            [this](const std_msgs::msg::String::SharedPtr msg) {
                this->onMessage(msg);
            }
        );

        RCLCPP_INFO(this->get_logger(), "QosListener ready (reliability=%s, transient_local=%s)",
                    rel.c_str(), transient ? "true" : "false");
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<QosListener> node = std::make_shared<QosListener>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
