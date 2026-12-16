#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
// ==============================================================
// File: 02_publisher_node.cpp
// Concept: Topics & Publisher (Broadcasting Data on a Channel)
// ==============================================================
//
// PHYSICAL ANALOGY:
//   - Topic ("chatter") = A YouTube channel / Radio frequency.
//   - Publisher         = The creator uploading messages onto that channel.
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 08 (struct): A ROS 2 message (`std_msgs::msg::String`) is literally
//     just a `struct`! It has a member variable called `.data` (a `std::string`).
//   - File 12 (Inheritance): `SimplePublisher` inherits from `rclcpp::Node`.
//
// NEW C++ EXTRAS USED HERE (and WHY):
//   1. `#include "std_msgs/msg/string.hpp"` (From ROS 2 `std_msgs` package):
//      Gives us the pre-made `String` message struct so any ROS 2 node can
//      understand it.
//   2. Angle brackets `<std_msgs::msg::String>` (C++ Template):
//      Think of `<...>` as telling `create_publisher`:
//      "Make me a publisher that ONLY sends String boxes!"
//   3. `std::to_string(number)` (From `<string>`):
//      Converts an `int` (like 5) into text ("5") so we can join it with `+`.
// ==============================================================

#include <chrono>
#include <string>

using namespace std::chrono_literals;

class SimplePublisher : public rclcpp::Node {
private:
    // Smart pointer to our Publisher object
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    int count_;

    void publishMessage() {
        count_ = count_ + 1;

        // Create a message (just like creating a `struct` variable in File 08!)
        std_msgs::msg::String msg;
        msg.data = "Hello ROS 2! Message #" + std::to_string(count_);

        RCLCPP_INFO(this->get_logger(), "Sending: '%s'", msg.data.c_str());

        // Use `->` because `publisher_` is a pointer (File 07)
        publisher_->publish(msg);
    }

public:
    SimplePublisher() : Node("simple_publisher") {
        count_ = 0;

        // Topic name = "chatter", Queue size = 10 (buffer if receiver is busy)
        publisher_ = this->create_publisher<std_msgs::msg::String>("chatter", 10);

        timer_ = this->create_wall_timer(
            1s,
            [this]() {
                this->publishMessage();
            }
        );
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<SimplePublisher> node = std::make_shared<SimplePublisher>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
