from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(package='course_advanced_nodes', executable='fake_lidar_node', output='screen'),
        Node(package='course_advanced_nodes', executable='obstacle_avoider_node', output='screen'),
        Node(package='course_advanced_nodes', executable='motor_driver_node', output='screen'),
    ])

