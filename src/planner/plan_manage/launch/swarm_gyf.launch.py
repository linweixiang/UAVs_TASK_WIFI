import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.substitutions import LaunchConfiguration, PythonExpression
from launch_ros.actions import Node
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    
    # 声明 drone_id 参数
    drone_id_arg = DeclareLaunchArgument(
        'drone_id',
        default_value='0',
        description='Drone ID (0-9)'
    )
    drone_id = LaunchConfiguration('drone_id')

    # ========== 1. 定义无人机配置字典（目标点、IP、端口） ==========
    # 假设所有无人机在同一个子网，IP 为 192.168.1.100 + drone_id
    # 端口也根据 drone_id 偏移，避免冲突
    drone_configs = {
        0: {'target_x': 20.0, 'target_y': 9.0, 'target_z': 1.0, 'next_drone_ip': '192.168.1.100', 'send_port': 6000, 'receive_port': 7000,},
        1: {'target_x': 20.0, 'target_y': 7.0, 'target_z': 1.0, 'next_drone_ip': '192.168.1.101', 'send_port': 6001, 'receive_port': 7001,},
        2: {'target_x': 20.0, 'target_y': 5.0, 'target_z': 1.0, 'next_drone_ip': '192.168.1.102', 'send_port': 6002, 'receive_port': 7002,},
        # 继续配置 3-9...
        3: {'target_x': 20.0, 'target_y': 3.0, 'target_z': 1.0, 'next_drone_ip': '192.168.1.103', 'send_port': 6003, 'receive_port': 7003},
        4: {'target_x': 20.0, 'target_y': 1.0, 'target_z': 1.0, 'next_drone_ip': '192.168.1.104', 'send_port': 6004, 'receive_port': 7004},
        5: {'target_x': 20.0, 'target_y': -1.0, 'target_z': 1.0, 'next_drone_ip': '192.168.1.105', 'send_port': 6005, 'receive_port': 7005},
        6: {'target_x': 20.0, 'target_y': -3.0, 'target_z': 1.0, 'next_drone_ip': '192.168.1.106', 'send_port': 6006, 'receive_port': 7006},
        7: {'target_x': 20.0, 'target_y': -5.0, 'target_z': 1.0, 'next_drone_ip': '192.168.1.107', 'send_port': 6007, 'receive_port': 7007},
        8: {'target_x': 20.0, 'target_y': -7.0, 'target_z': 1.0, 'next_drone_ip': '192.168.1.108', 'send_port': 6008, 'receive_port': 7008},
        9: {'target_x': 20.0, 'target_y': -9.0, 'target_z': 1.0, 'next_drone_ip': '192.168.1.109', 'send_port': 6009, 'receive_port': 7009},
    }

    config_dict_str = str(drone_configs)
 
    # ========== 2. 从字典中动态提取目标点和网络参数 ==========
    target_x = PythonExpression([config_dict_str, ".get(int(", drone_id, "), {}).get('target_x', 0.0)"])
    target_y = PythonExpression([config_dict_str, ".get(int(", drone_id, "), {}).get('target_y', 0.0)"])
    target_z = PythonExpression([config_dict_str, ".get(int(", drone_id, "), {}).get('target_z', 0.0)"])

    next_drone_ip = PythonExpression([config_dict_str, ".get(int(", drone_id, "), {}).get('next_drone_ip', '127.0.0.1')"])
    send_port = PythonExpression([config_dict_str, ".get(int(", drone_id, "), {}).get('send_port', 6000)"])
    receive_port = PythonExpression([config_dict_str, ".get(int(", drone_id, "), {}).get('receive_port', 7000)"])
    # ========== 3. 包含桥接节点，并传入动态网络参数 ==========
    bridge_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(get_package_share_directory('rosmsg_tcp_bridge'), 'launch', 'bridge.launch.py')
        ),
        launch_arguments={
            'drone_id': drone_id,
            'group_ip': '239.192.1.1', 
            'net_interface': 'wlan0',
            'next_drone_ip': next_drone_ip,
            'send_port': send_port,
            'receive_port': receive_port,
            'total_drones': '10',      
            # 如果有 broadcast_ip，也可类似添加
        }.items()
    )
 
    # ========== 4. 启动规划器节点 ==========
    planner_node = Node(
        package='ego_planner',
        executable='simple_waypoint_planner',
        name='simple_waypoint_planner',
        namespace=PythonExpression(['"drone_" + str(', drone_id, ')']),
        parameters=[{
            'drone_id': drone_id,
            'target_x': target_x,
            'target_y': target_y,
            'target_z': target_z,
        }],
        output='screen'
    )

    return LaunchDescription([
        drone_id_arg,
        bridge_launch,
        planner_node,
    ])

    