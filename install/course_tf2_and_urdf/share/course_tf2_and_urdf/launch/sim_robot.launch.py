import os

import xacro
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import (
    DeclareLaunchArgument,
    IncludeLaunchDescription,
    SetEnvironmentVariable,
    TimerAction,
)
from launch.conditions import IfCondition
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def _gazebo_transport_ip():
    """Use local-only Gazebo transport discovery for this single-host demo."""
    configured_ip = os.environ.get('GZ_IP')
    if configured_ip:
        return configured_ip
    return '127.0.0.1'


def generate_launch_description():
    package_share = get_package_share_directory('course_tf2_and_urdf')
    gazebo_share = get_package_share_directory('ros_gz_sim')
    world_file = os.path.join(package_share, 'worlds', 'classroom.sdf')
    gui_config = os.path.join(package_share, 'gui', 'course_bot_gui.config')
    xacro_file = os.path.join(package_share, 'urdf', '03_sim_robot.urdf.xacro')
    rviz_config = os.path.join(package_share, 'rviz', 'course_bot.rviz')

    robot_description = xacro.process_file(xacro_file).toxml()

    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(gazebo_share, 'launch', 'gz_sim.launch.py')
        ),
        launch_arguments={
            'gz_args': f'-r --gui-config {gui_config} {world_file}'
        }.items(),
    )

    state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        output='screen',
        parameters=[{
            'robot_description': robot_description,
            'use_sim_time': True,
        }],
    )

    spawn_robot = Node(
        package='ros_gz_sim',
        executable='create',
        arguments=[
            '-world', 'empty',
            '-name', 'course_bot',
            '-topic', '/robot_description',
            '-x', '0.0', '-y', '0.0', '-z', '0.0',
        ],
        output='screen',
    )

    bridge = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        name='gazebo_ros_bridge',
        arguments=[
            '/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock',
            '/world/empty/model/course_bot/joint_state@sensor_msgs/msg/JointState[gz.msgs.Model',
            '/model/course_bot/cmd_vel@geometry_msgs/msg/Twist@gz.msgs.Twist',
            '/model/course_bot/odometry@nav_msgs/msg/Odometry[gz.msgs.Odometry',
            '/scan@sensor_msgs/msg/LaserScan[gz.msgs.LaserScan',
            '/camera/image@sensor_msgs/msg/Image[gz.msgs.Image',
            '/camera/depth_image@sensor_msgs/msg/Image[gz.msgs.Image',
            '/camera/camera_info@sensor_msgs/msg/CameraInfo[gz.msgs.CameraInfo',
            '/camera/points@sensor_msgs/msg/PointCloud2[gz.msgs.PointCloudPacked',
        ],
        remappings=[
            ('/world/empty/model/course_bot/joint_state', '/joint_states'),
            ('/camera/image', '/camera/image_raw'),
        ],
        output='screen',
    )

    odom_to_tf = Node(
        package='course_tf2_and_urdf',
        executable='odom_to_tf.py',
        name='odom_to_tf',
        output='screen',
        parameters=[{'use_sim_time': True}],
    )

    rviz = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        arguments=['-d', rviz_config],
        parameters=[{'use_sim_time': True}],
        condition=IfCondition(LaunchConfiguration('rviz')),
        output='screen',
    )

    return LaunchDescription([
        SetEnvironmentVariable(name='GZ_IP', value=_gazebo_transport_ip()),
        DeclareLaunchArgument(
            'rviz', default_value='true', description='Start RViz alongside Gazebo.'
        ),
        gazebo,
        state_publisher,
        bridge,
        # Give Gazebo time to expose /world/empty/create before requesting the spawn.
        TimerAction(period=20.0, actions=[spawn_robot]),
        odom_to_tf,
        rviz,
    ])
