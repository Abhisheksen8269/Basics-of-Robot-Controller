# Installation Guide (ROS 2 Humble)

This guide covers building the ROS 2 workspace and running its TF, URDF, RViz, and Gazebo examples. The Gazebo demo in this repository uses **Gazebo Harmonic with `ros_gz`**. It is not a Gazebo Classic project.

## 1. Supported setup

- Ubuntu 22.04 (Jammy), 64-bit
- ROS 2 Humble; the Desktop installation is recommended for RViz and GUI tools
- A graphical desktop session for RViz and the Gazebo GUI
- Internet access for package installation

The repository uses Gazebo Harmonic with ROS 2 Humble. This is a non-default pairing: Humble's standard ROS repository provides Gazebo Fortress, while Harmonic support for Humble is provided through OSRF's package repository. For a clean setup, use a fresh Ubuntu 22.04 environment and follow the Gazebo steps below exactly. Do not mix the Humble Fortress `ros-humble-ros-gz*` packages with the Harmonic packages.

## 2. Install ROS and workspace tools

If ROS 2 Humble is not installed yet, install the **Desktop** variant using the [official ROS 2 Humble Ubuntu instructions](https://docs.ros.org/en/humble/Installation/Ubuntu-Install-Debs.html). Then install the workspace tools:

```bash
sudo apt update
sudo apt install -y git python3-colcon-common-extensions python3-rosdep
```

Initialize rosdep once per machine, then refresh its rules:

```bash
sudo rosdep init
rosdep update
```

If `rosdep init` reports that it was already initialized, continue with `rosdep update`.

## 3. Install Gazebo Harmonic and its ROS integration

Add the official Gazebo package repository and install Harmonic, following the [Gazebo Harmonic Ubuntu instructions](https://gazebosim.org/docs/harmonic/install_ubuntu/):

```bash
sudo apt install -y curl lsb-release gnupg
sudo curl https://packages.osrfoundation.org/gazebo.gpg \
  --output /usr/share/keyrings/pkgs-osrf-archive-keyring.gpg
echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/pkgs-osrf-archive-keyring.gpg] https://packages.osrfoundation.org/gazebo/ubuntu-stable $(lsb_release -cs) main" \
  | sudo tee /etc/apt/sources.list.d/gazebo-stable.list > /dev/null
sudo apt update
sudo apt install -y gz-harmonic
```

Install the OSRF ROS 2 Humble integration for Harmonic:

```bash
sudo apt install -y ros-humble-ros-gzharmonic
```

This is the Harmonic-specific integration package documented by Gazebo. Avoid installing `ros-humble-ros-gz` for this workspace: that is the standard Humble/Fortress pairing and can conflict with the Harmonic integration. See the [Gazebo ROS installation compatibility notes](https://gazebosim.org/docs/harmonic/ros_installation/) for details.

## 4. Clone the course branch

The workspace was pushed to the `workspace-upload` branch:

```bash
git clone --branch workspace-upload https://github.com/Abhisheksen8269/Basics-of-Robot-Controller.git
cd Basics-of-Robot-Controller
```

If the branch is updated later, use `git pull` from this checkout to get those updates.

## 5. Install package dependencies and build

Source ROS in the terminal where you will build. Skip the two Gazebo rosdep keys so rosdep does not select Humble's default Fortress packages; the Harmonic-specific package was installed in the previous step.

```bash
source /opt/ros/humble/setup.bash
rosdep install --from-paths src --ignore-src --rosdistro humble -y \
  --skip-keys="ros_gz_bridge ros_gz_sim"
colcon build --symlink-install
```

The full build discovers and builds the ROS packages under `src/`, including `my_robot_controller`. To build only the four teaching packages instead:

```bash
colcon build --symlink-install --packages-select \
  course_interfaces course_ros2_basics course_tf2_and_urdf course_advanced_nodes
```

When the build finishes, source the workspace overlay:

```bash
source install/setup.bash
```

In **every new terminal**, source both the ROS installation and the workspace overlay before running ROS commands:

```bash
source /opt/ros/humble/setup.bash
source <workspace-directory>/install/setup.bash
```

Replace `<workspace-directory>` with the path where you cloned this repository. For example, if it is in `~/Basics-of-Robot-Controller`, use `source ~/Basics-of-Robot-Controller/install/setup.bash`.

## 6. Run the Gazebo and RViz robot simulation

In a sourced terminal:

```bash
ros2 launch course_tf2_and_urdf sim_robot.launch.py
```

To start the simulation without RViz:

```bash
ros2 launch course_tf2_and_urdf sim_robot.launch.py rviz:=false
```

The Gazebo Harmonic simulator and GUI should open, and the course robot should spawn in the classroom world. Startup may take several seconds. The launch waits up to 20 seconds before requesting the spawn.

To drive the robot, open another sourced terminal and run:

```bash
ros2 run teleop_twist_keyboard teleop_twist_keyboard --ros-args \
  -r cmd_vel:=/model/course_bot/cmd_vel
```

If that executable is missing, install the optional keyboard teleoperation package:

```bash
sudo apt install -y ros-humble-teleop-twist-keyboard
```

## 7. Other examples

Run these after sourcing ROS and the workspace overlay:

```bash
# Static and dynamic TF examples (run each in a separate terminal)
ros2 run course_tf2_and_urdf static_tf_broadcaster
ros2 run course_tf2_and_urdf dynamic_tf_broadcaster
ros2 run course_tf2_and_urdf tf_listener

# URDF/Xacro viewers
ros2 launch course_tf2_and_urdf view_urdf.launch.py
ros2 launch course_tf2_and_urdf view_xacro.launch.py

# Other course demonstrations
ros2 launch course_ros2_basics basics_demo.launch.py
ros2 launch course_advanced_nodes multi_node_robot.launch.py
ros2 launch course_advanced_nodes composable_demo.launch.py
```

See [WEEK_PLAN_AND_EXAMPLES.md](WEEK_PLAN_AND_EXAMPLES.md) for the full list of lessons and commands, and [the simulation guide](src/course_tf2_and_urdf/SIMULATION_GUIDE.md) for the Gazebo topics and controls.

## 8. Verify the installation

With ROS and the workspace sourced:

```bash
gz sim --version
ros2 pkg prefix course_tf2_and_urdf
ros2 pkg list | grep '^ros_gz'
```

The first command should report a Gazebo Sim 8.x version (Harmonic). The package prefix should point into this workspace's `install/` directory, and the final command should list installed `ros_gz` packages.

## Troubleshooting

- **`Package 'ros_gz_sim' not found` or `ros_gz_bridge` missing:** confirm `ros-humble-ros-gzharmonic` is installed and that you have sourced `/opt/ros/humble/setup.bash` and the workspace overlay in the current terminal.
- **Build reports a missing dependency:** rerun the `rosdep install` command from the workspace root after sourcing Humble.
- **Gazebo opens blank, crashes, or is very slow:** verify the graphics drivers and desktop session. Try `rviz:=false` to disable RViz while isolating the Gazebo issue. Check the [simulation guide](src/course_tf2_and_urdf/SIMULATION_GUIDE.md) for startup and network notes.
- **Commands work in one terminal but not another:** source both setup files in each terminal, or add them to your shell startup file if appropriate.
- **Workspace clone lacks `src/cpp_basics_to_oop`:** that path is currently recorded in Git as a nested repository pointer without a `.gitmodules` mapping. This does not affect the ROS package build, but the standalone C++ lesson files are not included in a fresh clone of this branch.

For standalone C++ lessons, install a C++17 compiler such as `g++`; they are not required to build or run the ROS packages.