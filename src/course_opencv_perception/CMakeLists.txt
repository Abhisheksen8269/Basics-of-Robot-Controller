cmake_minimum_required(VERSION 3.8)
project(course_opencv_perception)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(image_transport REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(OpenCV REQUIRED)

set(SAMPLE_IMG "${CMAKE_INSTALL_PREFIX}/share/${PROJECT_NAME}/images/cyber_eye.jpg")

# Helper for standalone OpenCV C++ programs (no ROS node needed)
macro(add_opencv_example target source)
  add_executable(${target} ${source})
  target_link_libraries(${target} ${OpenCV_LIBS})
  target_compile_definitions(${target} PRIVATE DEFAULT_IMAGE_PATH="${SAMPLE_IMG}")
  install(TARGETS ${target} DESTINATION lib/${PROJECT_NAME})
endmacro()

# Helper for ROS 2 + OpenCV perception nodes
macro(add_ros_vision_node target source)
  add_executable(${target} ${source})
  ament_target_dependencies(${target}
    rclcpp
    sensor_msgs
    geometry_msgs
    visualization_msgs
    cv_bridge
    image_transport
    tf2
    tf2_ros
  )
  target_link_libraries(${target} ${OpenCV_LIBS})
  target_compile_definitions(${target} PRIVATE DEFAULT_IMAGE_PATH="${SAMPLE_IMG}")
  install(TARGETS ${target} DESTINATION lib/${PROJECT_NAME})
endmacro()

# Standalone OpenCV lessons
add_opencv_example(01_image_io_colorspaces src/01_image_io_colorspaces.cpp)
add_opencv_example(02_filtering_and_edges src/02_filtering_and_edges.cpp)
add_opencv_example(03_contours_and_blobs src/03_contours_and_blobs.cpp)
add_opencv_example(05_camera_calibration src/05_camera_calibration.cpp)
add_opencv_example(06_stereo_vision src/06_stereo_vision.cpp)
add_opencv_example(08_color_shape_detection src/08_color_shape_detection.cpp)
add_opencv_example(09_features_orb_sift src/09_features_orb_sift.cpp)
add_opencv_example(10_optical_flow src/10_optical_flow.cpp)
add_opencv_example(11_yolo_onnx_dnn src/11_yolo_onnx_dnn.cpp)
add_opencv_example(12_depth_pose_estimation src/12_depth_pose_estimation.cpp)

# ROS 2 + OpenCV nodes
add_ros_vision_node(04_cv_bridge_node src/04_cv_bridge_node.cpp)
add_ros_vision_node(04b_synthetic_camera_pub src/04b_synthetic_camera_pub.cpp)
add_ros_vision_node(07_rgbd_pointcloud_node src/07_rgbd_pointcloud_node.cpp)
add_ros_vision_node(13_multi_camera_fusion_node src/13_multi_camera_fusion_node.cpp)
add_ros_vision_node(live_robot_perception_node src/live_robot_perception_node.cpp)

# Install our sample teaching image
install(DIRECTORY images DESTINATION share/${PROJECT_NAME})

ament_package()
