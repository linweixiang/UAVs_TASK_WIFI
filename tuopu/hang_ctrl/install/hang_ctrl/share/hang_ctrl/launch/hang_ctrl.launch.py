from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([ 
        Node(
            package='hang_ctrl',
            executable='zmq_sender',
            name='sender_node',
            output='screen'
        ), 
        Node(
            package='hang_ctrl',
            executable='zmq_receiver',
            name='receiver_node',
            output='screen'
        )
    ])