#!/usr/bin/env python3
import yaml
import subprocess
import sys
import os
from mininet.log import setLogLevel, info
from mn_wifi.cli import CLI
from mn_wifi.net import Mininet_wifi
from mn_wifi.link import wmediumd, adhoc
from mn_wifi.wmediumdConnector import interference

def load_config(config_file='nodes_config.yaml'):
    """加载简洁的配置文件"""
    try:
        with open(config_file, 'r', encoding='utf-8') as f:
            config = yaml.safe_load(f)
        
        # 从配置中生成完整的节点列表
        nodes = []
        count = config.get('count', 3)  # 默认3个节点
        base_ip = config.get('base_ip', '10.0.0.1')
        base_position = config.get('base_position', '10,10,10')
        step = config.get('position_step', 10)
        default_range = config.get('range', 50)
        
        # 解析基础位置坐标
        base_x, base_y, base_z = map(int, base_position.split(','))
        
        # 解析基础IP
        ip_prefix = '.'.join(base_ip.split('.')[:-1])
        ip_start = int(base_ip.split('.')[-1])
        
        info(f"配置文件解析: 将创建 {count} 个节点\n")
        info(f"  位置起始: ({base_x}, {base_y}, {base_z}), 步长: {step}\n")
        info(f"  IP起始: {base_ip}, 递增\n")
        
        # 动态生成所有节点
        for i in range(1, count + 1):
            # 计算位置: 每个节点在 x 和 y 方向上递增
            pos_x = base_x + (i-1) * step
            pos_y = base_y + (i-1) * step
            position = f"{pos_x},{pos_y},{base_z}"
            
            # 计算IP
            ip = f"{ip_prefix}.{ip_start + i - 1}"
            
            node = {
                'name': f'uav{i}',
                'position': position,
                'pod_name': f'uav{i}-pod',
                'ip': ip,
                'range': default_range
            }
            nodes.append(node)
            
            info(f"    生成节点 {i}: {node['name']} @ {position} -> {ip}\n")
        
        config['nodes'] = nodes
        return config
        
    except FileNotFoundError:
        info(f"错误: 配置文件 {config_file} 不存在！\n")
        info("请创建配置文件，例如:\n")
        info("""ssid: swarm-net
            count: 5
            base_ip: 10.0.0.1
            base_position: "10,10,10"
            position_step: 10
            range: 50\n""")
        sys.exit(1)
    except Exception as e:
        info(f"错误: 配置文件解析失败 - {e}\n")
        sys.exit(1)

def create_stations(net, config):
    """根据生成的配置创建节点"""
    stations = []
    for node in config['nodes']:
        info(f"  创建节点: {node['name']} @ 位置 {node['position']}\n")
        station = net.addStation(
            node['name'],
            position=node['position'],
            range=node.get('range', 50)
        )
        stations.append(station)
    return stations

def setup_adhoc_links(net, stations, config):
    """设置 Ad-hoc 无线链路"""
    for station in stations:
        net.addLink(
            station,
            cls=adhoc,
            intf=f'{station.name}-wlan0',
            ssid=config.get('ssid', 'swarm-net')
        )
        info(f"  为 {station.name} 添加 Ad-hoc 链路 (SSID: {config.get('ssid')})\n")

def inject_interfaces_to_pods(config):
    """将网卡注入到 K8s Pod 中"""
    info("\n*** 开始注入网卡到 Pod\n")
    
    if not os.path.isfile('./inject_wlan.sh'):
        info("警告: inject_wlan.sh 脚本不存在！\n")
        return
    
    for node in config['nodes']:
        intf_name = f"{node['name']}-wlan0"
        pod_name = node['pod_name']
        ip_addr = node['ip']
        
        info(f"  注入: {intf_name} -> {pod_name} ({ip_addr})\n")
        
        try:
            result = subprocess.run(
                ["./inject_wlan.sh", pod_name, intf_name, ip_addr],
                capture_output=True,
                text=True,
                check=True
            )
        except Exception as e:
            info(f"    错误: {e}\n")

def verify_interfaces(config):
    """验证创建的网卡"""
    info("\n*** 验证网络接口\n")
    result = subprocess.run(['ip', 'link', 'show'], 
                           capture_output=True, text=True)
    
    expected_count = len(config['nodes'])
    found_count = 0
    
    for i in range(1, expected_count + 1):
        intf_name = f"uav{i}-wlan0"
        if intf_name in result.stdout:
            info(f"  ✓ 接口 {intf_name} 已创建\n")
            found_count += 1
        else:
            info(f"  ✗ 接口 {intf_name} 未找到\n")
    
    info(f"共创建 {found_count}/{expected_count} 个虚拟无线接口\n")
    return found_count

def start_k8s_simulation(config_file='nodes_config.yaml'):
    """主函数"""
    info("*** 启动 Mininet-WiFi + K8s 仿真\n")
    info("=" * 50 + "\n")
    
    # 1. 加载配置并生成节点
    config = load_config(config_file)
    
    # 2. 创建 Mininet-WiFi 网络
    net = Mininet_wifi(link=wmediumd, wmediumd_mode=interference)
    
    # 3. 创建节点
    info("\n*** 1. 创建 Mininet 逻辑节点\n")
    stations = create_stations(net, config)
    
    # 4. 配置无线
    info("\n*** 2. 配置无线网络\n")
    net.configureWifiNodes()
    
    # 5. 设置 Ad-hoc 链路
    setup_adhoc_links(net, stations, config)
    
    # 6. 构建网络
    net.build()
    
    # 7. 验证接口创建
    verify_interfaces(config)
    
    # 8. 注入网卡到 Pod
    inject_interfaces_to_pods(config)
    
    info("\n*** 注入完成！所有节点已就绪\n")
    info("=" * 50 + "\n")
    
    # 9. 进入 CLI 模式
    CLI(net)
    
    # 10. 清理
    net.stop()
    info("*** 仿真结束\n")

if __name__ == '__main__':
    setLogLevel('info')
    
    import argparse
    parser = argparse.ArgumentParser(description='Mininet-WiFi + K8s 仿真启动器')
    parser.add_argument('-c', '--config', default='nodes_config.yaml',
                       help='配置文件路径 (默认: nodes_config.yaml)')
    
    args = parser.parse_args()
    start_k8s_simulation(args.config)