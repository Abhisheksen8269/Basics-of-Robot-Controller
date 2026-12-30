# OpenCV Perception for Robotics (Sessions 18–23)

All 13 OpenCV & ROS 2 perception examples are written in simple, beginner-friendly C++ syntax and use your sample image **`images/cyber_eye.jpg`** automatically (you can also pass any custom image path as a command-line argument).

---

## Build Once

```bash
cd /home/abhishek/new_course
source /opt/ros/humble/setup.bash
colcon build --packages-select course_opencv_perception
source install/setup.bash
```

---

## Session-by-Session File & Run Map

| Session | Curriculum Topic | File | Command to Run |
| :--- | :--- | :--- | :--- |
| **18** | Image I/O, color spaces (`0.5h`) | `src/01_image_io_colorspaces.cpp` | `ros2 run course_opencv_perception 01_image_io_colorspaces` |
| **18–19** | Filtering, edge detection (`1h`) | `src/02_filtering_and_edges.cpp` | `ros2 run course_opencv_perception 02_filtering_and_edges` |
| **19** | Contours, blob detection (`0.5h`) | `src/03_contours_and_blobs.cpp` | `ros2 run course_opencv_perception 03_contours_and_blobs` |
| **19** | `cv_bridge` conversions (`0.5h`) | `src/04_cv_bridge_node.cpp` + `04b_synthetic_camera_pub.cpp` | Run `04b_synthetic_camera_pub` & `04_cv_bridge_node` in 2 terminals |
| **19–20** | Camera calibration (`1h`) | `src/05_camera_calibration.cpp` | `ros2 run course_opencv_perception 05_camera_calibration` |
| **20** | Stereo vision basics (`1h`) | `src/06_stereo_vision.cpp` | `ros2 run course_opencv_perception 06_stereo_vision` |
| **20–21** | RGB-D point clouds (`1h`) | `src/07_rgbd_pointcloud_node.cpp` | `ros2 run course_opencv_perception 07_rgbd_pointcloud_node` *(view `/rgbd/points` in `rviz2`, Fixed Frame: `camera_link`)* |
| **21** | Color/shape object detection (`0.5h`) | `src/08_color_shape_detection.cpp` | `ros2 run course_opencv_perception 08_color_shape_detection` |
| **21** | Feature detection: ORB, SIFT (`1h`) | `src/09_features_orb_sift.cpp` | `ros2 run course_opencv_perception 09_features_orb_sift` |
| **22** | Optical flow (`0.5h`) | `src/10_optical_flow.cpp` | `ros2 run course_opencv_perception 10_optical_flow` |
| **22** | Lightweight ML detection: YOLO/ONNX (`1.5h`) | `src/11_yolo_onnx_dnn.cpp` | `ros2 run course_opencv_perception 11_yolo_onnx_dnn` *(or pass `<model.onnx> <image.jpg>`)* |
| **23** | Depth-based pose/distance (`1h`) | `src/12_depth_pose_estimation.cpp` | `ros2 run course_opencv_perception 12_depth_pose_estimation` |
| **23** | Multi-camera fusion (`1h`) | `src/13_multi_camera_fusion_node.cpp` | `ros2 run course_opencv_perception 13_multi_camera_fusion_node` *(view `TF` & `/fused_objects` in `rviz2`, Fixed Frame: `base_link`)* |

> **Tip:** Standalone programs (`01`–`03`, `05`–`06`, `08`–`12`) automatically open OpenCV GUI windows on desktop AND save output PNGs to `/tmp/*.png` so you can also inspect results directly.

---

## Live Gazebo Robot Front Camera Demo (All CV Use Cases Live!)

`course_bot` now has a **front RGB-D camera** (`/camera/image_raw`, `/camera/depth_image`, `/camera/camera_info`, `/camera/points`).

```bash
# Terminal 1: Launch Gazebo + RViz (shows FrontCameraRaw & OpenCVProcessed)
ros2 launch course_tf2_and_urdf sim_robot.launch.py

# Terminal 2: Start live OpenCV perception on the robot's front camera
ros2 run course_opencv_perception live_robot_perception_node

# Terminal 3 (optional): Drive autonomously while watching OpenCV react live!
ros2 run course_tf2_and_urdf obstacle_avoid_nav_node --ros-args -p use_sim_time:=true
```

Press keys **`1`–`7`** inside the OpenCV window (or run `ros2 param set /live_robot_perception mode <mode>`) to switch live between:
- `1` (`colorspaces`) — BGR | Grayscale | HSV
- `2` (`edges`) — Gaussian Blur + Canny Edges
- `3` (`contours`) — Contours + Bounding Boxes
- `4` (`hsv`) — Red / Blue / Green Obstacle Color Detection
- `5` (`orb`) — Live ORB Feature Matching across frames
- `6` (`flow`) — Live Optical Flow motion arrows
- `7` (`depth`) — Live Depth Distance (meters) to obstacles

You can also run `ros2 run course_opencv_perception 04_cv_bridge_node` directly against Gazebo's `/camera/image_raw`!

