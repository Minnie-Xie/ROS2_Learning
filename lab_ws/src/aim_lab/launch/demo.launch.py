from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(package='aim_lab', executable='hub', parameters=[{'spin_rate': 1.5}]),
        Node(package='aim_lab', executable='chassis'),
    ])
