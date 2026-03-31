import os
import socket
import subprocess
from mininet.node import Controller
from mininet.link import Intf  #   关键导入：用于将宿主机网卡拉入仿真节点
from mn_wifi.net import Mininet_wifi 

def auto_inject_veth(num_drones=3, user='goodfly'):
    """
    全自动网卡注入逻辑 (完美替代 force.sh)
    """
    print("================================================")
    print("  [阶段 1] 开始自动跨界注入 K8s 虚拟网卡...")
    print("================================================")
    
    # 清理历史残留网卡
    for i in range(10):
        os.system(f'ip link del veth-h{i} 2>/dev/null')
        
    for i in range(num_drones):
        pod_name = f"drone-swarm-{i}"
        print(f"--> 正在自动处理: {pod_name}")
        
        try:
            # 1. 提取 Container ID (注意：因为运行 Python 用了 sudo，这里需切回原用户执行 kubectl)
            cmd_get_id = f"sudo -u {user} kubectl get pod {pod_name} -n default -o jsonpath='{{.status.containerStatuses[0].containerID}}'"
            cont_id_raw = subprocess.check_output(cmd_get_id, shell=True, stderr=subprocess.DEVNULL).decode().strip()
            cont_id = cont_id_raw.split('//')[-1] if '//' in cont_id_raw else cont_id_raw
            
            if not cont_id:
                print(f" 找不到 {pod_name} 的容器, Pod 可能还在启动中。")
                continue
                
            # 2. 提取并清洗 PID
            cmd_get_pid = f"crictl inspect {cont_id} | grep -m 1 -oP '(?<=\"pid\": )\\d+'"
            pid_raw = subprocess.check_output(cmd_get_pid, shell=True).decode().strip()
            pid = ''.join(filter(str.isdigit, pid_raw)) # 彻底清洗非数字字符
            
            if not pid:
                print(f" 获取 PID 失败。")
                continue
                
            # 3. 自动造网线并插线
            veth_host = f"veth-h{i}"
            veth_pod = f"veth-p{i}"
            ip_addr = f"10.0.0.{i+1}/24"
            
            # 生成网线
            os.system(f'ip link add {veth_host} type veth peer name {veth_pod}')
            os.system(f'ip link set {veth_host} up')
            
            # 强行塞入 Pod 网络空间
            os.system(f'ip link set {veth_pod} netns {pid}')
            os.system(f'nsenter -t {pid} -n ip link set {veth_pod} name net1')
            os.system(f'nsenter -t {pid} -n ip addr add {ip_addr} dev net1')
            os.system(f'nsenter -t {pid} -n ip link set net1 up')
            
            print(f"  注入成功！(PID: {pid}, 内部 IP: {ip_addr})")
            
        except subprocess.CalledProcessError as e:
            print(f"  自动注入失败: {e}")
            
    print(" [阶段 1] 注入完毕！\n")
    
def start_mn_manager():
    # 禁用自动关联
    NUM_DRONES = 3  # 你目前 K8s 里跑了 3 个 Pod
    auto_inject_veth(num_drones=NUM_DRONES)
    net = Mininet_wifi(controller=Controller, autoAssociation=False)
    
    stations = {}
    
    print("================================================")
    print("🚁 [阶段 2] 启动 Mininet-WiFi 无线网络仿真...")
    print("================================================")
    for i in range(NUM_DRONES):
        name = f'sta{i}'
        sta = net.addStation(name, position=f'{i*10},0,0', mode='g', channel='1')
        stations[i] = sta

    print("*** 设置传播模型...")
    net.setPropagationModel(model='logDistance', exp=3.5)
    
    print("*** 启动网络中...")
    net.build()
    net.start()
    
    print("*** 正在进行底层的网卡交接与桥接...")
    for i in range(NUM_DRONES):
        veth_name = f'veth-h{i}'
        wlan_intf = f'sta{i}-wlan0'
        sta = stations[i]
        
        print(f"正在配置 {veth_name} <---> {wlan_intf}")
        
        # 1. 解除短路：从宿主机的 br-wifi 上拔下网线（忽略报错）
        os.system(f'brctl delif br-wifi {veth_name} 2>/dev/null')
        
        try: 
            Intf(veth_name, node=sta)
 
            sta.cmd(f'iw dev {wlan_intf} set 4addr on')
            sta.cmd(f'ip link add br-internal type bridge')
 
            sta.cmd('echo 0 > /sys/class/net/br-internal/bridge/multicast_snooping')
 
            sta.cmd(f'ip link set {veth_name} master br-internal')
            sta.cmd(f'ip link set {wlan_intf} master br-internal')
            
            # 4. 激活所有链路
            sta.cmd(f'ip link set br-internal up')
            sta.cmd(f'ip link set {veth_name} up')
            print(f" sta{i} 物理链路桥接成功 (ZMQ 组播通道畅通)")
        except Exception as e:
            print(f" sta{i} 桥接失败: {e}")

    # --- 2. 设置 Unix Socket Server ---
    SOCK_PATH = "/tmp/mn_wifi.sock"
    if os.path.exists(SOCK_PATH): 
        os.remove(SOCK_PATH)
        
    server = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    server.bind(SOCK_PATH)
    os.chmod(SOCK_PATH, 0o777) 
    server.listen(1)
    
    try:
        # 【修改点 1】：加入外层循环，保证服务器永远不主动宕机
        while True:
            print("\n------------------------------------------------")
            print("⏳ 仿真网桥已就绪！等待 C++ 坐标桥接器连接...")
            print("------------------------------------------------")
            
            conn, addr = server.accept()
            print("✅ C++ 桥接器已连接，开始高频同步坐标！")
            
            # 内层循环：处理当前这一次连接的数据
            while True:
                try:
                    raw_data = conn.recv(4096).decode()
                    
                    # 收到空字符，说明 C++ 端断开了连接
                    if not raw_data: 
                        print("❌ C++ 桥接器断开了连接 (可能已退出或重启)。")
                        break # 跳出内层循环，回到外层继续等待 accept()
                        
                    for line in raw_data.strip().split('\n'):
                        parts = line.split(',')
                        if len(parts) == 3:
                            try:
                                idx, x, y = int(parts[0]), float(parts[1]), float(parts[2])
                                if idx in stations:
                                    stations[idx].set_pos(f'{x},{y},0')
                            except ValueError:
                                continue
                                
                except ConnectionResetError:
                    print("⚠️ C++ 桥接器异常崩溃！(Connection Reset)")
                    break # 跳出内层循环，回到外层等待
                except Exception as e:
                    print(f"⚠️ 解析坐标时发生未知错误: {e}")
                    break
                    
    except KeyboardInterrupt:
        # 【修改点 2】：只有当你手动按下 Ctrl+C 时，才优雅退出
        print("\n🛑 接收到退出信号 (Ctrl+C)，准备清理环境...")
        
    finally:
        print("*** 正在关闭 Mininet-WiFi 仿真网络...")
        net.stop()
        if os.path.exists(SOCK_PATH): 
            os.remove(SOCK_PATH)
        print("*** 仿真结束，拜拜！")

if __name__ == "__main__":
    start_mn_manager()