from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node

def generate_launch_description():
    # 1. 声明 drone_id 参数（默认值为字符串 '1'）
    drone_id_arg = DeclareLaunchArgument(
        'drone_id',
        default_value='1',  # ROS 2 launch 参数值应为字符串
        description='ID of the drone'
    )
    drone_id = LaunchConfiguration('drone_id')

    # 2. 定义节点
    rosmsg_tcp_bridge_node = Node(
        package='rosmsg_tcp_bridge',
        executable='bridge_node',
        # 这里用列表拼接非常完美，最终会变成 bridge_node_1
        name=['bridge_node_', drone_id],
        output='screen',
        parameters=[
            {'next_drone_ip': '127.0.0.1'},
            {'broadcast_ip': '127.0.0.255'},
            {'drone_id': drone_id},           
            {'odom_max_freq': 70.0}
        ],
        remappings=[
            # 直接使用列表拼接！抛弃易错的 PythonExpression
            # 最终结果: drone_1_planning/pos_cmd
            ('position_cmd', ['drone_', drone_id, '_planning/pos_cmd']),
            
            # 注释掉的这一行如果需要放开，也是同样的改法
            # ('planning/bspline', ['drone_', drone_id, '_planning/bspline']),
            
            # 最终结果: drone_1_planning/my_odom
            ('my_odom', ['drone_', drone_id, '_planning/my_odom']) 
        ]
    )

    # 3. 构建 LaunchDescription
    return LaunchDescription([
        drone_id_arg,
        rosmsg_tcp_bridge_node,
    ])