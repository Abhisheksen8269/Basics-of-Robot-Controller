cmake_minimum_required(VERSION 3.8)
project(course_advanced_nodes)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(std_msgs REQUIRED)

# 1. Multi-node architecture executables
foreach(node_name fake_lidar_node obstacle_avoider_node motor_driver_node)
  add_executable(${node_name} src/${node_name}.cpp)
  ament_target_dependencies(${node_name} rclcpp std_msgs)
  install(TARGETS ${node_name} DESTINATION lib/${PROJECT_NAME})
endforeach()

# 2. Composable nodes (compiled as a shared library plugin, NO main()!)
add_library(course_components SHARED
  src/sensor_component.cpp
  src/processor_component.cpp
)
target_include_directories(course_components PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
ament_target_dependencies(course_components rclcpp rclcpp_components std_msgs)

rclcpp_components_register_nodes(course_components
  "course_advanced_nodes::SensorComponent"
  "course_advanced_nodes::ProcessorComponent"
)

install(TARGETS course_components
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

# 3. Lifecycle node executable
add_executable(lifecycle_sensor_node src/lifecycle_sensor_node.cpp)
ament_target_dependencies(lifecycle_sensor_node rclcpp rclcpp_lifecycle std_msgs)
install(TARGETS lifecycle_sensor_node DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY launch DESTINATION share/${PROJECT_NAME})

ament_package()

