from launch import LaunchDescription
from launch_ros.actions import ComposableNodeContainer
from launch_ros.descriptions import ComposableNode


def generate_launch_description():
    # Both nodes run inside ONE OS process ('my_container') with zero-copy enabled!
    container = ComposableNodeContainer(
        name='my_container',
        namespace='',
        package='rclcpp_components',
        executable='component_container',
        composable_node_descriptions=[
            ComposableNode(
                package='course_advanced_nodes',
                plugin='course_advanced_nodes::SensorComponent',
                name='sensor_component',
                extra_arguments=[{'use_intra_process_comms': True}],
            ),
            ComposableNode(
                package='course_advanced_nodes',
                plugin='course_advanced_nodes::ProcessorComponent',
                name='processor_component',
                extra_arguments=[{'use_intra_process_comms': True}],
            ),
        ],
        output='screen',
    )

    return LaunchDescription([container])

