# Gazebo Harmonic + RViz mobile robot demo

This demo targets the ROS 2 Humble / Gazebo Harmonic / `ros_gz` installation in this workspace. The same Xacro supplies the robot model to Gazebo and `robot_state_publisher`.

## Build and launch

From the workspace root:

1. Source ROS: `source /opt/ros/humble/setup.bash`
2. Build the package: `colcon build --packages-select course_tf2_and_urdf`
3. Source the workspace: `source install/setup.bash`
4. Start Gazebo and RViz together: `ros2 launch course_tf2_and_urdf sim_robot.launch.py`

To start Gazebo without RViz, append `rviz:=false`.

The world uses a lower-load CPU LiDAR rather than a GPU LiDAR to be friendlier to laptops. The Gazebo Harmonic GUI uses OGRE2 plus the `GzSceneManager` and `InteractiveViewControl` plugins so the viewport receives and displays world geometry. The launch sets Gazebo Transport's `GZ_IP` to `127.0.0.1` by default; this single-machine demo uses loopback because the host's network multicast was unreachable. You can override it by setting `GZ_IP` before launching if other machines need to discover Gazebo. Gazebo can take several seconds to initialize; the launch waits 20 seconds before requesting the robot spawn. If the Gazebo window remains blank or the desktop reports it as unresponsive, close the launch with Ctrl+C and retry with `rviz:=false` to isolate Gazebo from RViz.

## Drive the robot

In another terminal, source ROS and the workspace, then run:

`ros2 run teleop_twist_keyboard teleop_twist_keyboard --ros-args -r cmd_vel:=/model/course_bot/cmd_vel`

Use the teleop keys shown in that terminal. Press `k` to stop. Keep the Gazebo window active while driving.

## Autonomous obstacle avoidance navigation (Gazebo + RViz)

Run everything in one command (starts Gazebo, RViz, spawns `course_bot`, and launches the local obstacle-avoidance navigator toward `(3.5, 0.0)`):

```bash
ros2 launch course_tf2_and_urdf navigate_demo.launch.py
```

Or start the navigator manually in a second terminal while `sim_robot.launch.py` is running:

```bash
ros2 run course_tf2_and_urdf obstacle_avoid_nav_node --ros-args -p use_sim_time:=true -p goal_x:=3.5 -p goal_y:=0.0
```

In RViz, you can also click **2D Goal Pose** on the top toolbar and drag anywhere on the grid to send a new goal live!

## What the demo shows

- `urdf/03_sim_robot.urdf.xacro`: links, inertias, visuals, collisions, fixed/continuous joints, a differential-drive system, and a low-load CPU 2D LiDAR.
- `worlds/classroom.sdf`: physics, ground, lighting, and the Gazebo sensor system.
- `gui/course_bot_gui.config`: the Gazebo Harmonic OGRE2 layout, scene manager, camera controls, and entity tree.
- `launch/sim_robot.launch.py`: Gazebo, robot state publisher, spawn, ROS-Gazebo bridges, odometry TF, and RViz.
- `rviz/course_bot.rviz`: RobotModel, TF, LaserScan, and Odometry displays.

ROS topics: `/joint_states`, `/scan`, `/clock`, `/model/course_bot/cmd_vel`, and `/model/course_bot/odometry`. The bridge forwards Gazebo wheel joint states to ROS `/joint_states`; `robot_state_publisher` uses those states for wheel transforms. The small `odom_to_tf.py` node publishes only `odom -> base_footprint` from the simulated odometry, avoiding duplicate TF publishers.

If a dependency is missing, install the matching ROS Humble packages for `ros_gzharmonic`, `ros_gzharmonic-bridge`, `ros_gzharmonic-sim`, `robot-state-publisher`, `xacro`, `rviz2`, and `teleop-twist-keyboard` before building.
