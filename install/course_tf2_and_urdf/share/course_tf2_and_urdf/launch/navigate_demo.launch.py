import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, TimerAction
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    package_share = get_package_share_directory('course_tf2_and_urdf')

    sim_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(package_share, 'launch', 'sim_robot.launch.py')
        ),
        launch_arguments={'rviz': LaunchConfiguration('rviz')}.items(),
    )

    nav_node = Node(
        package='course_tf2_and_urdf',
        executable='obstacle_avoid_nav_node',
        name='obstacle_avoid_nav_node',
        output='screen',
        parameters=[{
            'use_sim_time': True,
            'goal_x': LaunchConfiguration('goal_x'),
            'goal_y': LaunchConfiguration('goal_y'),
        }],
    )

    return LaunchDescription([
        DeclareLaunchArgument('rviz', default_value='true', description='Start RViz alongside Gazebo.'),
        DeclareLaunchArgument('goal_x', default_value='3.5', description='Target X coordinate (meters).'),
        DeclareLaunchArgument('goal_y', default_value='0.0', description='Target Y coordinate (meters).'),
        sim_launch,
        # Wait until after Gazebo spawns course_bot (20s in sim_robot.launch.py) before driving
        TimerAction(period=22.0, actions=[nav_node]),
    ])

