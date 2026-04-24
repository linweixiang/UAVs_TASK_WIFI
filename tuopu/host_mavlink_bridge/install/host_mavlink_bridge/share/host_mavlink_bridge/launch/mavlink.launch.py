import subprocess
from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration

def get_pod_ips():
    """
    运行 kubectl 获取 Pod 列表，并根据名字末尾的数字匹配 IP
    返回格式: {1: '10.244.0.160', 2: '10.244.0.161', ...}
    """
    pod_dict = {}
    try:
        # 使用 jsonpath 精确提取名字和 IP
        cmd = "kubectl get pods -l app=drone-swarm -o jsonpath='{range .items[*]}{.metadata.name}{\" \"}{.status.podIP}{\"\\n\"}{end}'"
        output = subprocess.check_output(cmd, shell=True, text=True)
        
        for line in output.strip().split('\n'):
            if not line: continue
            parts = line.split()
            if len(parts) == 2:
                pod_name, pod_ip = parts
                
                # 提取末位数字 (例如 'drone-swarm-0' -> '0')
                idx_str = pod_name.split('-')[-1]
                if idx_str.isdigit():
                    # 假设你的 drone_id 是从 1 开始，所以 id = 末位数字 + 1
                    drone_id = int(idx_str) + 1 
                    pod_dict[drone_id] = pod_ip
    except Exception as e:
        print(f"警告：获取 Pod IP 失败: {e}")
        
    return pod_dict

def generate_launch_description():
    
    extern_ip_arg = DeclareLaunchArgument(
        'extern_target_ip', 
        default_value='127.0.0.1', 
        description='接收原生 MAVLink 透传数据的目标 IP'
    )
    
    extern_port_arg = DeclareLaunchArgument(
        'extern_target_port', 
        default_value='9020', 
        description='接收原生 MAVLink 透传数据的目标端口'
    )
    
    mn_socket_arg = DeclareLaunchArgument(
        'mn_socket_path', 
        default_value='/tmp/mn_wifi.sock', 
        description='Mininet-WiFi 监听的 Unix Socket 路径'
    )
    # 1. 动态获取所有存活 Pod 的 IP
    pod_ips_map = get_pod_ips()
    
    drone_min = 1
    drone_max = 3
    
    # 2. 准备传给 C++ 的参数字典
    node_params = {
        'drone_min': drone_min,
        'drone_max': drone_max,
        'extern_target_ip': LaunchConfiguration('extern_target_ip'),
        'extern_target_port': LaunchConfiguration('extern_target_port'),
        'mn_socket_path': LaunchConfiguration('mn_socket_path')
    }
    
    # 动态生成 pod_ip_1, pod_ip_2, pod_ip_3 等参数
    for drone_id in range(drone_min, drone_max + 1):
        ip = pod_ips_map.get(drone_id, "")
        node_params[f'pod_ip_{drone_id}'] = ip
        print(f"[Launch] 发现 Drone {drone_id} 对应的 IP: {ip}")

    return LaunchDescription([
        extern_ip_arg,
        extern_port_arg,
        mn_socket_arg,
        Node(
            package='host_mavlink_bridge',
            executable='host_bridge',
            name='host_bridge',
            parameters=[node_params],
            output='screen'
        )
    ])
 
