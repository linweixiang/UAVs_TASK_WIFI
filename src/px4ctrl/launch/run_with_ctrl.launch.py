from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    # 可选：保留 drone_id 参数（若需要）
    drone_id_arg = DeclareLaunchArgument(
        'drone_id',
        default_value='0',
        description='Drone ID (corresponds to px4 -i argument)'
    )
    drone_id = LaunchConfiguration('drone_id')

    # 直接定义参数字典（扁平形式，点分隔）
    param_dict = {
        # 基础参数
        'use_sim_time': True,
        'mass': 2.0, #1.2
        'gra': 9.81,
        'pose_solver': 1,
        'ctrl_freq_max': 100.0,
        'use_bodyrate_ctrl': False,
        'use_speed_ctrl': False,
        'use_position_ctrl': True,
        'max_manual_vel': 5.0, # 1.0
        'max_angle': 30.0,
        'low_voltage': 13.2,

        # RC 反向
        'rc_reverse.roll': False,
        'rc_reverse.pitch': False,
        'rc_reverse.yaw': False,
        'rc_reverse.throttle': False,

        # 自动起飞/降落
        'auto_takeoff_land.enable': True,
        'auto_takeoff_land.enable_auto_arm': True,
        'auto_takeoff_land.no_RC': True,
        'auto_takeoff_land.takeoff_height': 2.0,
        'auto_takeoff_land.takeoff_land_speed': 0.3,

        # 推力模型
        'thrust_model.print_value': False,
        'thrust_model.accurate_thrust_model': False,
        'thrust_model.K1': 1.0, # 0.7583
        'thrust_model.K2': 0.0, # 1.6942
        'thrust_model.K3': 0.0, # 0.6786
        'thrust_model.hover_percentage': 0.50,

        # PID 增益
        'gain.Kp0': 1.5,
        'gain.Kp1': 1.5,
        'gain.Kp2': 1.5,
        'gain.Kv0': 1.5,
        'gain.Kv1': 1.5,
        'gain.Kv2': 1.5,
        'gain.Kvi0': 0.0,
        'gain.Kvi1': 0.0,
        'gain.Kvi2': 0.0,
        'gain.Kvd0': 0.0,
        'gain.Kvd1': 0.0,
        'gain.Kvd2': 0.0,
        'gain.KAngR': 20.0,
        'gain.KAngP': 20.0,
        'gain.KAngY': 20.0,

        # 转子阻力
        'rotor_drag.x': 0.0,
        'rotor_drag.y': 0.0,
        'rotor_drag.z': 0.0,
        'rotor_drag.k_thrust_horz': 0.0,

        # 消息超时
        'msg_timeout.odom': 0.5,
        'msg_timeout.rc': 0.5,
        'msg_timeout.cmd': 0.5,
        'msg_timeout.imu': 0.5,
        'msg_timeout.bat': 0.5,
    }

    px4ctrl_node = Node(
        package='px4ctrl',
        executable='px4ctrl_node',
        name='px4ctrl',
        output='screen',
 
        remappings=[
            # 订阅话题映射（节点内部相对名 → 实际话题）
            ('out/vehicle_status', ['/px4_', drone_id, '/fmu/out/vehicle_status']),
            ('out/vehicle_land_detected', ['/px4_', drone_id, '/fmu/out/vehicle_land_detected']),
            ('out/vehicle_odometry', ['/px4_', drone_id, '/fmu/out/vehicle_odometry']),
            ('cmd', ['/drone_', drone_id, '/planning/pos_cmd']),           # 注意格式
            ('out/sensor_combined', ['/px4_', drone_id, '/fmu/out/sensor_combined']),
            ('out/vehicle_command_ack', ['/px4_', drone_id, '/fmu/out/vehicle_command_ack']),
            ('out/rc_channels', ['/px4_', drone_id, '/fmu/out/rc_channels']),
            ('out/battery_status', ['/px4_', drone_id, '/fmu/out/battery_status']),
            ('takeoff_land', ['/drone_', drone_id, '/takeoff_land']),

            # 发布话题映射（节点内部相对名 → 实际话题）
            ('in/offboard_control_mode', ['/px4_', drone_id, '/fmu/in/offboard_control_mode']),
            ('in/trajectory_setpoint', ['/px4_', drone_id, '/fmu/in/trajectory_setpoint']),
            ('in/vehicle_attitude_setpoint', ['/px4_', drone_id, '/fmu/in/vehicle_attitude_setpoint']),
            ('in/vehicle_rates_setpoint', ['/px4_', drone_id, '/fmu/in/vehicle_rates_setpoint']),
            ('traj_start_trigger', ['/drone_', drone_id, '/traj_start_trigger']),
            ('debugPx4ctrl', ['/drone_', drone_id, '/debugPx4ctrl']),
            ('in/vehicle_command', ['/px4_', drone_id, '/fmu/in/vehicle_command']),
            ('odom', ['/drone_', drone_id, '/odom']),                     # 你发布的 odom 话题
        ],
        parameters=[param_dict]   
    )

    return LaunchDescription([
        drone_id_arg,
        px4ctrl_node
    ])