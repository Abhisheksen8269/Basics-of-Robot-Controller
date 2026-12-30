import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    pkg_share = get_package_share_directory('course_ros2_basics')
    params_file = os.path.join(pkg_share, 'config', 'robot_params.yaml')

    return LaunchDescription([
        # Start publisher and subscriber with topic remapping
        Node(
            package='course_ros2_basics',
            executable='02_publisher_node',
            name='demo_talker',
            remappings=[('chatter', 'classroom_chatter')],
            output='screen',
        ),
        Node(
            package='course_ros2_basics',
            executable='03_subscriber_node',
            name='demo_listener',
            remappings=[('chatter', 'classroom_chatter')],
            output='screen',
        ),
        # Start parameters node loaded from YAML
        Node(
            package='course_ros2_basics',
            executable='08_params_node',
            name='params_demo_node',
            parameters=[params_file],
            output='screen',
        ),
    ])

 