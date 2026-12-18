cmake_minimum_required(VERSION 3.8)
project(course_ros2_basics)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(std_msgs REQUIRED)
find_package(course_interfaces REQUIRED)

# Helper macro so we don't repeat boilerplate for each example node
macro(add_example_node target source)
  add_executable(${target} ${source})
  ament_target_dependencies(${target} rclcpp rclcpp_action std_msgs course_interfaces)
  install(TARGETS ${target} DESTINATION lib/${PROJECT_NAME})
endmacro()

add_example_node(01_simple_node src/01_simple_node.cpp)
add_example_node(02_publisher_node src/02_publisher_node.cpp)
add_example_node(03_subscriber_node src/03_subscriber_node.cpp)
add_example_node(04_service_server src/04_service_server.cpp)
add_example_node(05_service_client src/05_service_client.cpp)
add_example_node(06_action_server src/06_action_server.cpp)
add_example_node(07_action_client src/07_action_client.cpp)
add_example_node(08_params_node src/08_params_node.cpp)
add_example_node(09_custom_msg_pub src/09_custom_msg_pub.cpp)
add_example_node(10_custom_msg_sub src/10_custom_msg_sub.cpp)
add_example_node(11_qos_talker src/11_qos_talker.cpp)
add_example_node(12_qos_listener src/12_qos_listener.cpp)

install(DIRECTORY
  launch
  config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()

