// ==============================================================
// File: 03_subscriber_node.cpp
// Concept: Topics & Subscriber (Listening to a Channel)
// ==============================================================
//
// PHYSICAL ANALOGY:
//   - Subscriber = Turning on notifications for the "chatter" YouTube channel.
//   - Callback   = The function that runs AUTOMATICALLY when a new message lands.
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 07 (Pointers & `->`): `msg` arrives as a pointer, so we write
//     `msg->data` to read the string inside it!
//   - File 05 (Functions): `onMessage(...)` is just a regular class function
//     taking a parameter!
//
// NEW C++ EXTRAS USED HERE (and WHY):
//   1. `const std_msgs::msg::String::SharedPtr msg`:
//      - `SharedPtr`: Smart pointer to the incoming message (avoids copying big data).
//      - `const`: Promise we will ONLY READ the message, not modify it.
//   2. Lambda `[this](const std_msgs::msg::String::SharedPtr msg) { ... }`:
//      Passes the incoming `msg` pointer straight into our `onMessage(msg)` function.
// ==============================================================

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class SimpleSubscriber : public rclcpp::Node {
private:
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;

    // Runs automatically every time the Publisher sends a message on "chatter"
    void onMessage(const std_msgs::msg::String::SharedPtr msg) {
        RCLCPP_INFO(this->get_logger(), "I heard: '%s'", msg->data.c_str());
    }

public:
    SimpleSubscriber() : Node("simple_subscriber") {
        // Subscribe to topic "chatter", queue size 10
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "chatter",
            10,
            [this](const std_msgs::msg::String::SharedPtr msg) {
                this->onMessage(msg);
            }
        );

        RCLCPP_INFO(this->get_logger(), "Subscriber ready! Waiting on topic /chatter...");
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<SimpleSubscriber> node = std::make_shared<SimpleSubscriber>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
