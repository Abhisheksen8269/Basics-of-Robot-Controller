// ==============================================================
// File: 08_params_node.cpp
// Concept: ROS 2 Parameters & YAML Configs (Tuning Without Recompiling!)
// ==============================================================
//
// PHYSICAL ANALOGY:
//   Instead of hardcoding `double max_speed = 1.0;` in C++ (where changing it
//   requires `colcon build` every time), Parameters act like external knobs
//   you can set from a YAML file or change live in the terminal!
//
// CONNECTS TO WHAT YOU ALREADY KNOW (cpp_basics_to_oop):
//   - File 02 (Variables): `std::string` and `double` variables.
//   - File 11 (Constructor): Default values are declared in the constructor.
//
// NEW C++ EXTRAS USED HERE (and WHY):
//   1. `this->declare_parameter<std::string>("robot_name", "my_bot");`
//      Registers a parameter name + default value with ROS 2 (using `<type>`
//      template syntax to tell ROS 2 whether it's a string, double, int, or bool).
//   2. `this->get_parameter("max_speed").as_double()`
//      Reads the current value (from YAML, terminal, or default) as a `double`.
// ==============================================================

#include <chrono>
#include <string>
#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;


class ParamsDemoNode : public rclcpp::Node {
private:
    rclcpp::TimerBase::SharedPtr timer_;

    void printParams() {
        // Read live values (if someone runs `ros2 param set`, this updates instantly!)
        std::string name = this->get_parameter("robot_name").as_string();
        double speed = this->get_parameter("max_speed").as_double();

        RCLCPP_INFO(this->get_logger(), "Robot='%s' | max_speed=%.2f m/s",
                    name.c_str(), speed);
    }

public:
    ParamsDemoNode() : Node("params_demo_node") {
        // Declare parameter knobs with safe default values
        this->declare_parameter<std::string>("robot_name", "my_bot");
        this->declare_parameter<double>("max_speed", 1.0);

        timer_ = this->create_wall_timer(
            2s,
            [this]() {
                this->printParams();
            }
        );
    }
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    std::shared_ptr<ParamsDemoNode> node = std::make_shared<ParamsDemoNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
