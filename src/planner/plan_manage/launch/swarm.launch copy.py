import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory
from launch.substitutions import PythonExpression
from launch.conditions import IfCondition, UnlessCondition

def generate_launch_description():
    # 定义参数的 LaunchConfiguration
 
    odom_topic = LaunchConfiguration('odom_topic', default = 'visual_slam/odom')
    
    # 声明全局参数

    odom_topic_cmd = DeclareLaunchArgument('odom_topic', default_value=odom_topic, description='Odometry topic')
 

    drone_configs = [
        {'drone_id': 0, 'init_x': -20.0, 'init_y': -9.0, 'init_z': 0.1, 'target_x': 20.0, 'target_y': 9.0, 'target_z': 1.0},
        {'drone_id': 1, 'init_x': -20.0, 'init_y': -7.0, 'init_z': 0.1, 'target_x': 20.0, 'target_y': 7.0, 'target_z': 1.0},
        {'drone_id': 2, 'init_x': -20.0, 'init_y': -5.0, 'init_z': 0.1, 'target_x': 20.0, 'target_y': 5.0, 'target_z': 1.0},
        {'drone_id': 3, 'init_x': -20.0, 'init_y': -3.0, 'init_z': 0.1, 'target_x': 20.0, 'target_y': 3.0, 'target_z': 1.0},
        {'drone_id': 4, 'init_x': -20.0, 'init_y': -1.0, 'init_z': 0.1, 'target_x': 20.0, 'target_y': 1.0, 'target_z': 1.0},
        {'drone_id': 5, 'init_x': -20.0, 'init_y': 1.0,  'init_z': 0.1, 'target_x': 20.0, 'target_y': -1.0, 'target_z': 1.0},
        {'drone_id': 6, 'init_x': -20.0, 'init_y': 3.0,  'init_z': 0.1, 'target_x': 20.0, 'target_y': -3.0, 'target_z': 1.0},
        {'drone_id': 7, 'init_x': -20.0, 'init_y': 5.0,  'init_z': 0.1, 'target_x': 20.0, 'target_y': -5.0, 'target_z': 1.0},
        {'drone_id': 8, 'init_x': -20.0, 'init_y': 7.0,  'init_z': 0.1, 'target_x': 20.0, 'target_y': -7.0, 'target_z': 1.0},
        {'drone_id': 9, 'init_x': -20.0, 'init_y': 9.0,  'init_z': 0.1, 'target_x': 20.0, 'target_y': -9.0, 'target_z': 1.0}
    ]

    # 使用配置定义每个 drone 的 launch
    drone_nodes = []

    for config in drone_configs:        
        drone_launch = IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                os.path.join(get_package_share_directory('ego_planner'), 'launch', 'run_in_sim.launch.py')),
            launch_arguments={
                'drone_id': str(config['drone_id']),
                'init_x': str(config['init_x']),
                'init_y': str(config['init_y']),
                'init_z': str(config['init_z']),
                'target_x': str(config['target_x']),
                'target_y': str(config['target_y']),
                'target_z': str(config['target_z']),
                'odom_topic': odom_topic
            }.items()
        )
        drone_nodes.append(drone_launch)


    for config in drone_configs:
        drone_id = config['drone_id']
        # 为每架无人机启动一个包含 PX4 SITL, Gazebo 和 MAVROS 的 launch 文件
        # 假设这个文件位于 px4_package 中，并能根据 drone_id 配置不同的实例
        sitl_launch = IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                os.path.join(get_package_share_directory('px4'), 'launch', 'mavros_posix_sitl.launch.py') # 假设是Python launch文件
                # 或者如果是ROS1风格的XML launch文件，路径可能为 'launch/mavros_posix_sitl.launch'
            ),
            launch_arguments={
                'vehicle': 'iris',
                'x': str(config['init_x']),
                'y': str(config['init_y']),
                'z': str(config['init_z']),
                'ID': str(drone_id), # 用于设置MAVROS命名空间等
                'fcu_url': f'udp://:[email protected]:{14540 + drone_id}'
            }.items()
        )
        drone_nodes.append(sitl_launch)
    # 假设 drone_configs 中已定义每架无人机的 target_x/y/z
    waypoint_generator_node = Node(
        package='your_package_name',
        executable='waypoint_generator',
        name='waypoint_generator',
        parameters=[{
            'drone_count': len(drone_configs),
            # 为每架无人机设置初始目标点参数（可选）
            'target_x_0': drone_configs[0]['target_x'],
            'target_y_0': drone_configs[0]['target_y'],
            'target_z_0': drone_configs[0]['target_z'],
            # ... 可以为所有无人机逐一设置，或者通过循环生成
        }],
        output='screen'
    )
    ld.add_action(waypoint_generator_node)
    # ... (添加其他节点，如 ego_planner 的相关启动)
    ld = LaunchDescription()
 
    ld.add_action(odom_topic_cmd)

    # 添加 Drone 节点
    for drone in drone_nodes:        
        ld.add_action(drone)

    return ld