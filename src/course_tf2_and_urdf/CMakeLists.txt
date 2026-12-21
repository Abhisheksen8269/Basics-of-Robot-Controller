cmake_minimum_required(VERSION 3.8)
project(course_tf2_and_urdf)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)

macro(add_tf_node target source)
  add_executable(${target} ${source})
  ament_target_dependencies(${target} rclcpp geometry_msgs tf2 tf2_ros)
  install(TARGETS ${target} DESTINATION lib/${PROJECT_NAME})
endmacro()

add_tf_node(static_tf_broadcaster src/static_tf_broadcaster.cpp)
add_tf_node(dynamic_tf_broadcaster src/dynamic_tf_broadcaster.cpp)
add_tf_node(tf_listener src/tf_listener.cpp)

add_executable(obstacle_avoid_nav_node src/obstacle_avoid_nav_node.cpp)
ament_target_dependencies(obstacle_avoid_nav_node
  rclcpp
  geometry_msgs
  nav_msgs
  sensor_msgs
  visualization_msgs
  tf2
)
install(TARGETS obstacle_avoid_nav_node DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY
  urdf
  launch
  worlds
  rviz
  gui
  DESTINATION share/${PROJECT_NAME}
)

install(PROGRAMS
  scripts/odom_to_tf.py
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()

