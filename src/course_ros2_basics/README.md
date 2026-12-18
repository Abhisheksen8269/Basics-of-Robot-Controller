# ROS 2 Basics for 1st-Semester C++ Students

This package bridges directly from **`src/cpp_basics_to_oop`** into **ROS 2 (Humble)**.
Every file uses the same OOP style you already learned (`class`, `private`/`public`, Constructors, Inheritance, `if`/`else`, `while`, structs, pointers `->`) and explicitly marks any **new C++ feature** with **where it comes from** and **why ROS 2 needs it**.

---

## Only 6 New C++ Extras You'll See Here (Beyond `cpp_basics_to_oop`)

| New C++ Syntax | Where It Comes From | Why ROS 2 Needs It |
| :--- | :--- | :--- |
| `rclcpp::...` | `#include "rclcpp/rclcpp.hpp"` | ROS 2's C++ library namespace (just like `std::` is C++'s standard library). |
| `std::shared_ptr<T>` / `std::make_shared<T>()` | `<memory>` (auto-included by `rclcpp`) | A **smart pointer** (upgrade to raw `Sensor*` from File 07). Automatically frees memory when ROS 2 shuts down. |
| `<std_msgs::msg::String>` | C++ **Templates** | Tells `create_publisher<...>` or `create_subscription<...>` *what type of message box* it handles. |
| `[this](...) { ... }` | C++ **Lambda** (inline mini-function) | Hands ROS 2 a tiny callback function to run later when a timer rings or a message arrives. |
| `1s`, `500ms` | `<chrono>` (`std::chrono_literals`) | Lets us write readable time durations (`1s`) instead of plain integers. |
| `std::thread` & `auto` | `<thread>` & C++11 type deduction | `thread` runs a slow Action loop without freezing the node; `auto` lets C++ fill in super-long return types (like `future`). |

---

## File Map (Connected to `cpp_basics_to_oop`)

| ROS 2 File | ROS 2 Concept | Builds On (`cpp_basics_to_oop`) | New Extras Used |
| :--- | :--- | :--- | :--- |
| `01_simple_node.cpp` | First Node + Timer | File 11 (Constructor), File 12 (Inheritance) | `rclcpp::Node`, `shared_ptr`, `1s`, Lambda |
| `02_publisher_node.cpp` | Topic Publisher | File 08 (`struct` `.data`), File 07 (`->`) | `<std_msgs/msg/string.hpp>`, `<...>` template, `std::to_string` |
| `03_subscriber_node.cpp` | Topic Subscriber | File 05 (Functions), File 07 (`->`) | `const ...::SharedPtr`, Lambda with parameter |
| `04_service_server.cpp` | Service Server | File 03 (`if/else`), File 10 (safety clamp) | `using` nickname, `SetSpeed::Request` / `Response` |
| `05_service_client.cpp` | Service Client | File 04 (`while` loop), File 08 (`->`) | `argc`/`argv`, `std::atof`, `auto future` |
| `06_action_server.cpp` | Action Server | File 04 (`while` loop), File 03 (`if`) | `rclcpp_action`, `std::thread`, `sleep_for` |
| `07_action_client.cpp` | Action Client | File 08 (`struct` `.`), File 05 (Functions) | `GoalHandle`, `SendGoalOptions` callbacks |
| `08_params_node.cpp` | Parameters & YAML | File 02 (Variables), File 11 (Constructor) | `declare_parameter<T>`, `get_parameter().as_...()` |
| `09_custom_msg_pub.cpp` | Custom `.msg` Pub | File 08 (`struct`), File 03 (`if/else`) | Auto-generated `robot_status.hpp`, `float` literal `100.0f` |
| `10_custom_msg_sub.cpp` | Custom `.msg` Sub | File 07 (`->`), File 03 (`if/else`) | Same generated `RobotStatus` header |
| `11_qos_talker.cpp` | QoS Publisher | File 03 (`if/else`), File 09 (Class methods) | `rclcpp::QoS` object |
| `12_qos_listener.cpp` | QoS Subscriber | File 03 (`if/else`), File 09 (Class methods) | Matching vs mismatching `rclcpp::QoS` |

---

## Quick Build & Run

```bash
cd /home/abhishek/new_course
source /opt/ros/humble/setup.bash
colcon build --packages-select course_interfaces course_ros2_basics
source install/setup.bash

# Example: run publisher & subscriber
ros2 run course_ros2_basics 02_publisher_node
ros2 run course_ros2_basics 03_subscriber_node
```

