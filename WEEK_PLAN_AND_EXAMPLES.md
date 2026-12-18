# ROS 2 Core — 1-Week Teaching Plan & Hands-On Guide (Sessions 8–14)

For first-time setup on Ubuntu 22.04 with ROS 2 Humble and Gazebo Harmonic, see [INSTALLATION.md](INSTALLATION.md).

All code examples live inside `src/` in four beginner-friendly packages:
1. `course_interfaces` — Custom `.msg`, `.srv`, `.action`
2. `course_ros2_basics` — Nodes, Topics, Services, Actions, Params/YAML, Launch, QoS *(1st-semester beginner C++ bridge from `src/cpp_basics_to_oop` — see `src/course_ros2_basics/README.md`)*
3. `course_tf2_and_urdf` — Static/Dynamic `tf2`, Listener, URDF, XACRO
4. `course_advanced_nodes` — Multi-node design, Composable nodes, Lifecycle nodes

---

## First-Time Build Setup (In Workspace Root `/home/abhishek/new_course`)
> Note: We use `--packages-select` so it builds only the 4 teaching packages cleanly without touching `my_robot_controller`.

```bash
source /opt/ros/humble/setup.bash
colcon build --packages-select course_interfaces course_ros2_basics course_tf2_and_urdf course_advanced_nodes
source install/setup.bash
```

---

## Session 8: Architecture, DDS, Topics, Services & Actions

### 1. ROS 2 Architecture, DDS & First OOP Node (`1h`)
- **Explain:** One `main()` doing everything is fragile. ROS 2 splits programs into **Nodes**, and **DDS** acts as the automatic peer-to-peer post office (no central `roscore` server).
- **File:** `src/course_ros2_basics/src/01_simple_node.cpp`
- **Run:**
  ```bash
  ros2 run course_ros2_basics 01_simple_node
  ```
- **Exercise:** Ask her to change the timer from `1s` to `500ms` and rename the node.

### 2. Nodes, Topics, Publishers & Subscribers (`1h`)
- **Explain:** Topic = YouTube channel; Publisher = uploader; Subscriber = viewer with a callback function.
- **Files:**
  - `src/course_ros2_basics/src/02_publisher_node.cpp`
  - `src/course_ros2_basics/src/03_subscriber_node.cpp`
- **Run (2 terminals):**
  ```bash
  ros2 run course_ros2_basics 02_publisher_node
  ros2 run course_ros2_basics 03_subscriber_node
  ```
- **Inspect (3rd terminal):**
  ```bash
  ros2 topic list
  ros2 topic echo /chatter
  ```

### 3. Services (Request → Response) (`0.5h`)
- **Explain:** Fast-food counter: send a request, wait briefly, get one answer.
- **Files:**
  - `src/course_ros2_basics/src/04_service_server.cpp`
  - `src/course_ros2_basics/src/05_service_client.cpp`
- **Run:**
  ```bash
  ros2 run course_ros2_basics 04_service_server
  ros2 run course_ros2_basics 05_service_client 3.2
  ros2 run course_ros2_basics 05_service_client 9.9   # Rejected!
  ```

---

## Session 9: Actions, Workspaces, Package Files & Launch Files

### 4. Actions (Goal → Feedback → Result) (`0.5h`)
- **Explain:** Pizza delivery: long task with live progress updates and ability to cancel.
- **Files:**
  - `src/course_ros2_basics/src/06_action_server.cpp`
  - `src/course_ros2_basics/src/07_action_client.cpp`
- **Run:**
  ```bash
  ros2 run course_ros2_basics 06_action_server
  ros2 run course_ros2_basics 07_action_client 3.0
  ```

### 5. `colcon` Workspaces, `package.xml`, `CMakeLists.txt` (`1h`)
- **Walkthrough:**
  - `src/` (code), `build/` (compiler temp), `install/` (compiled binaries), `log/` (logs).
  - Open `src/course_ros2_basics/package.xml` (ID card & dependencies).
  - Open `src/course_ros2_basics/CMakeLists.txt` (compiler recipe + `install(TARGETS ...)`).
- **Exercise:** Have her create a new empty package with `ros2 pkg create --build-type ament_cmake test_pkg --dependencies rclcpp`.

### 6. Launch Files (Python) (`0.5h` + `0.5h` in Session 10)
- **File:** `src/course_ros2_basics/launch/basics_demo.launch.py`
- **Run:**
  ```bash
  ros2 launch course_ros2_basics basics_demo.launch.py
  ```
- **Highlight:** Show how `remappings=[('chatter', 'classroom_chatter')]` connects nodes without editing C++.

---

## Session 10: Parameters, YAML & Custom Interfaces

### 7. Parameters & YAML Configs (`0.5h`)
- **Files:**
  - `src/course_ros2_basics/src/08_params_node.cpp`
  - `src/course_ros2_basics/config/robot_params.yaml`
- **Run:**
  ```bash
  ros2 run course_ros2_basics 08_params_node --ros-args --params-file src/course_ros2_basics/config/robot_params.yaml
  ```
- **Live Change (2nd terminal):**
  ```bash
  ros2 param set /params_demo_node max_speed 4.5
  ```

### 8. Custom `msg` / `srv` / `action` Definitions (`1h`)
- **Files:**
  - `src/course_interfaces/msg/RobotStatus.msg`
  - `src/course_interfaces/srv/SetSpeed.srv`
  - `src/course_interfaces/action/MoveDistance.action`
  - `src/course_ros2_basics/src/09_custom_msg_pub.cpp`
  - `src/course_ros2_basics/src/10_custom_msg_sub.cpp`
- **Run:**
  ```bash
  ros2 run course_ros2_basics 09_custom_msg_pub
  ros2 run course_ros2_basics 10_custom_msg_sub
  ```
- **Exercise:** Add a `bool is_charging` field to `RobotStatus.msg`, rebuild `course_interfaces`, and print it in `10_custom_msg_sub.cpp`.

---

## Session 11: `tf2` & URDF Basics

### 9. `tf2`: Static Transforms (`0.5h`)
- **File:** `src/course_tf2_and_urdf/src/static_tf_broadcaster.cpp` (`base_link` → `lidar_link`)
- **Run:**
  ```bash
  ros2 run course_tf2_and_urdf static_tf_broadcaster
  ```

### 10. `tf2`: Dynamic Transforms & Listening (`1h`)
- **Files:**
  - `src/course_tf2_and_urdf/src/dynamic_tf_broadcaster.cpp` (`odom` → `base_link`)
  - `src/course_tf2_and_urdf/src/tf_listener.cpp` (queries `odom` → `lidar_link` automatically!)
- **Run (3 terminals):**
  ```bash
  ros2 run course_tf2_and_urdf static_tf_broadcaster
  ros2 run course_tf2_and_urdf dynamic_tf_broadcaster
  ros2 run course_tf2_and_urdf tf_listener
  ```
- **Visual Check:** Open `rviz2`, set Fixed Frame = `odom`, and add the **TF** display!

### 11. URDF Basics (`0.5h` + `0.5h` in Session 12)
- **Files:**
  - `src/course_tf2_and_urdf/urdf/01_simple_robot.urdf`
  - `src/course_tf2_and_urdf/launch/view_urdf.launch.py`
- **Run:**
  ```bash
  ros2 launch course_tf2_and_urdf view_urdf.launch.py
  ```
- **RViz2 Tip:** Set Fixed Frame = `base_link`, add **RobotModel**, set Description Topic = `/robot_description`, then drag the wheel slider!

---

## Session 12: XACRO Macros & Multi-Node Design

### 12. XACRO Macros & Modular Robot Descriptions (`1h`)
- **Files:**
  - `src/course_tf2_and_urdf/urdf/wheel_macro.xacro`
  - `src/course_tf2_and_urdf/urdf/02_modular_robot.urdf.xacro`
  - `src/course_tf2_and_urdf/launch/view_xacro.launch.py`
- **Run:**
  ```bash
  ros2 launch course_tf2_and_urdf view_xacro.launch.py
  ```
- **Exercise:** Ask her to change `wheel_radius` in `02_modular_robot.urdf.xacro` once and see *both* wheels resize!

### 13. Multi-Node Architecture Design (`0.5h` + `0.5h` in Session 13)
- **Files:**
  - `src/course_advanced_nodes/src/fake_lidar_node.cpp` (Sensor)
  - `src/course_advanced_nodes/src/obstacle_avoider_node.cpp` (Brain)
  - `src/course_advanced_nodes/src/motor_driver_node.cpp` (Motors)
  - `src/course_advanced_nodes/launch/multi_node_robot.launch.py`
- **Run:**
  ```bash
  ros2 launch course_advanced_nodes multi_node_robot.launch.py
  ```

---

## Session 13: Composable Nodes & QoS Profiles

### 14. Composable Nodes / Component Containers (`1h`)
- **Files:**
  - `src/course_advanced_nodes/include/course_advanced_nodes/sensor_component.hpp`
  - `src/course_advanced_nodes/src/sensor_component.cpp`
  - `src/course_advanced_nodes/include/course_advanced_nodes/processor_component.hpp`
  - `src/course_advanced_nodes/src/processor_component.cpp`
  - `src/course_advanced_nodes/launch/composable_demo.launch.py`
- **Run:**
  ```bash
  ros2 launch course_advanced_nodes composable_demo.launch.py
  ```
- **Aha! Moment:** Point out that both nodes print the **exact same memory address** (`0x...`) because they share one process with zero-copy!

### 15. QoS Profiles (`0.5h`)
- **Files:**
  - `src/course_ros2_basics/src/11_qos_talker.cpp`
  - `src/course_ros2_basics/src/12_qos_listener.cpp`
- **Test 1 (Compatible — works):**
  ```bash
  ros2 run course_ros2_basics 11_qos_talker --ros-args -p reliability:=best_effort
  ros2 run course_ros2_basics 12_qos_listener --ros-args -p reliability:=best_effort
  ```
- **Test 2 (Incompatible — listener gets NOTHING!):**
  ```bash
  ros2 run course_ros2_basics 11_qos_talker --ros-args -p reliability:=best_effort
  ros2 run course_ros2_basics 12_qos_listener --ros-args -p reliability:=reliable
  ```

---

## Session 14: Lifecycle Nodes

### 16. Lifecycle Nodes (`0.5h`)
- **File:** `src/course_advanced_nodes/src/lifecycle_sensor_node.cpp`
- **Run (Terminal 1):**
  ```bash
  ros2 run course_advanced_nodes lifecycle_sensor_node
  ```
- **Control State Transitions (Terminal 2):**
  ```bash
  ros2 lifecycle get /lifecycle_sensor
  ros2 lifecycle set /lifecycle_sensor configure
  ros2 lifecycle set /lifecycle_sensor activate     # Now it starts publishing!
  ros2 lifecycle set /lifecycle_sensor deactivate   # Pauses publishing!
  ros2 lifecycle set /lifecycle_sensor shutdown
  ```

