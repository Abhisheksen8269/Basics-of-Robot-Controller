// ==============================================================
// File: 01_simple_node.cpp
// Concept: Your First ROS 2 Node (Using OOP Inheritance!)
// ==============================================================
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 11 (Constructor): Runs automatically when the object is created.
//   - File 12 (Inheritance): `class SimpleNode : public rclcpp::Node`
//     Just like `UltrasonicSensor IS A Sensor`, `SimpleNode IS A Node`!
//   - File 10 (private/public): Member variables live in `private:`.
//
// NEW C++ EXTRAS USED HERE (and WHY):
//   1. `rclcpp::` (From `#include "rclcpp/rclcpp.hpp"`):
//      ROS 2's C++ toolbox (just like `std::` is C++'s standard toolbox).
//   2. `std::shared_ptr` / `std::make_shared` (From `<memory>`, inside rclcpp):
//      In File 07 you saw raw pointers (`Sensor*`). `shared_ptr` is a "smart
//      pointer" that automatically deletes the object when ROS 2 shuts down,
//      so we never leak memory!
//   3. `1s` (From `<chrono>` + `using namespace std::chrono_literals`):
//      Lets us write `1s` (1 second) or `500ms` instead of raw numbers.
//   4. Lambda `[this]() { ... }` (C++11 inline mini-function):
//      ROS 2 timers need a function to call later when the alarm rings.
//      `[this]()` means: "allow this mini-function to use `this` class's
//      functions (like `onTimer()`)."
// ==============================================================

#include <chrono>   // For time units like 1s, 500ms
#include "rclcpp/rclcpp.hpp"


using namespace std::chrono_literals;

// Inheritance: SimpleNode IS-A rclcpp::Node
class SimpleNode : public rclcpp::Node {
private:
    rclcpp::TimerBase::SharedPtr timer_;  // Smart pointer to our alarm timer
    int tick_count_;                      // Normal int variable (File 02)

    // Private helper function called every time the timer rings
    void onTimer() {
        tick_count_ = tick_count_ + 1;
        RCLCPP_INFO(this->get_logger(), "Heartbeat tick #%d", tick_count_);
    }

public:
    // CONSTRUCTOR (File 11): Runs once when the node boots up!
    // `: Node("simple_node")` passes our node's name up to the Parent `Node` class (File 12).
    SimpleNode() : Node("simple_node") {
        tick_count_ = 0;

        // RCLCPP_INFO is ROS 2's fancy version of `std::cout` with timestamps!
        RCLCPP_INFO(this->get_logger(), "SimpleNode booted up! Ready.");

        // Create a repeating 1-second alarm that calls `onTimer()`
        timer_ = this->create_wall_timer(
            1s,
            [this]() {
                this->onTimer();
            }
        );
    }
};

int main(int argc, char** argv) {
    // 1. Start ROS 2 communication system
    rclcpp::init(argc, argv);

    // 2. Create our node object using a smart pointer (like `new SimpleNode()`, but auto-cleaned!)
    std::shared_ptr<SimpleNode> my_node = std::make_shared<SimpleNode>();

    // 3. `spin()` = A built-in `while` loop that keeps the node alive & listens for timers
    rclcpp::spin(my_node);

    // 4. Clean shutdown (like Destructor cleanup)
    rclcpp::shutdown();
    return 0;
}
