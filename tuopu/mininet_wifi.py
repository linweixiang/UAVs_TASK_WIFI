import os
import socket
import subprocess
from mininet.node import Controller
from mininet.link import Intf
from mn_wifi.net import Mininet_wifi 
import time
def auto_inject_veth(num_drones=3, user='goodfly'):
    """
    全自动网卡注入逻辑 (保持你的原样，非常完美)
    """
    print("================================================")
    print("  [阶段 1] 开始自动跨界注入 K8s 虚拟网卡...")
    print("================================================")
    
    for i in range(10):
        os.system(f'ip link del veth-h{i} 2>/dev/null')
        
    for i in range(num_drones):
        pod_name = f"drone-swarm-{i}"
        print(f"--> 正在自动处理: {pod_name}")
        
        try:
            cmd_get_id = f"sudo -u {user} kubectl get pod {pod_name} -n default -o jsonpath='{{.status.containerStatuses[0].containerID}}'"
            cont_id_raw = subprocess.check_output(cmd_get_id, shell=True, stderr=subprocess.DEVNULL).decode().strip()
            cont_id = cont_id_raw.split('//')[-1] if '//' in cont_id_raw else cont_id_raw
            
            if not cont_id:
                print(f" 找不到 {pod_name} 的容器, Pod 可能还在启动中。")
                continue
                
            cmd_get_pid = f"crictl inspect {cont_id} | grep -m 1 -oP '(?<=\"pid\": )\\d+'"
            pid_raw = subprocess.check_output(cmd_get_pid, shell=True).decode().strip()
            pid = ''.join(filter(str.isdigit, pid_raw))
            
            if not pid:
                print(f" 获取 PID 失败。")
                continue
                
            veth_host = f"veth-h{i}"
            veth_pod = f"veth-p{i}"
            ip_addr = f"10.0.0.{i+1}/24"
            
            os.system(f'ip link add {veth_host} type veth peer name {veth_pod}')
            os.system(f'ip link set {veth_host} up')
            
            os.system(f'ip link set {veth_pod} netns {pid}')
            os.system(f'nsenter -t {pid} -n ip link set {veth_pod} name net2')
            os.system(f'nsenter -t {pid} -n ip addr add {ip_addr} dev net2')
            os.system(f'nsenter -t {pid} -n ip link set net2 up')
            
            print(f"  注入成功！(PID: {pid}, 内部 IP: {ip_addr})")
            
        except subprocess.CalledProcessError as e:
            print(f"  自动注入失败: {e}")
            
    print(" [阶段 1] 注入完毕！\n")
    
def start_mn_manager():
    NUM_DRONES = 3
    auto_inject_veth(num_drones=NUM_DRONES)
    
    net = Mininet_wifi(controller=Controller, autoAssociation=False)
    
    # 【删除点 1】：彻底删除了全局 AP (ap1) 的所有定义
    
    stations = {}
    print("================================================")
    print("🚁 [阶段 2] 启动去中心化 Mesh 自组网仿真...")
    print("================================================")
    
    for i in range(NUM_DRONES):
        name = f'sta{i}'
        # 【核心修改 1】：使用 mode='mesh'，这是支持外部桥接的最强自组网模式
        sta = net.addStation(name, position=f'{i*10},0,0', mode='mesh', channel='1')
        stations[i] = sta

    print("*** 设置传播模型...")
    net.setPropagationModel(model='logDistance', exp=3.5)
    
    net.configureWifiNodes()
    
    # 【删除点 2】：删除了所有连向 AP 的 addLink 代码
    
    print("*** 启动网络中...")
    net.build()
    net.start()
    
    # ================= 核心底层配置区 =================
    print("*** 正在组建 802.11s Mesh 自组网集群...")
    for i in range(NUM_DRONES):
        wlan_intf = f'sta{i}-wlan0'
        sta = stations[i]
        # 【核心修改 2】：手动让所有无人机的网卡加入同一个 Mesh 蜂群网络 (ID: swarm-mesh)
        # sta.cmd(f'iw dev {wlan_intf} mesh join swarm-mesh')
        # 在 net.start() 之后，mesh join 之前

        sta.cmd(f'ip link set {wlan_intf} down')
        sta.cmd(f'iw dev {wlan_intf} set type mp')
        sta.cmd(f'ip link set {wlan_intf} up')
        sta.cmd(f'iw dev {wlan_intf} mesh join swarm-mesh freq 2412')
        time.sleep(1) 
        
    
    print("*** 正在进行底层的网卡交接与桥接...")
    for i in range(NUM_DRONES):
        veth_name = f'veth-h{i}'
        wlan_intf = f'sta{i}-wlan0'
        sta = stations[i]
        
        print(f"正在配置 {veth_name} <---> {wlan_intf}")
        os.system(f'brctl delif br-wifi {veth_name} 2>/dev/null')
        
        try: 
            Intf(veth_name, node=sta)
            
            # 【核心修改 3】：彻底删除了 `set 4addr on`。因为 Mesh 模式天生就是 4addr 的，不需要强制开启！
            
            sta.cmd(f'ip link add br-internal type bridge') 
            sta.cmd('echo 0 > /sys/class/net/br-internal/bridge/multicast_snooping') 
            sta.cmd(f'ip link set {veth_name} master br-internal')
            sta.cmd(f'ip link set {wlan_intf} master br-internal') 
             
            sta.cmd(f'ip link set br-internal up')
            sta.cmd(f'ip link set {veth_name} up')
            sta.cmd(f'ip link set {wlan_intf} up') 
            
            # print(f" sta{i} Mesh 物理链路桥接成功 (无中心组播通道畅通)")
            # sta.cmd(f'iw dev {wlan_intf} mesh join swarm-mesh')
            sta.cmd(f'iw dev {wlan_intf} info | grep mesh')
            # print(f" sta{i} Mesh 物理链路桥接成功 (无中心组播通道畅通)")
        except Exception as e:
            print(f" sta{i} 桥接失败: {e}")

    # --- 2. 设置 Unix Socket Server (完全保留你的原逻辑) ---
    SOCK_PATH = "/tmp/mn_wifi.sock"
    if os.path.exists(SOCK_PATH): 
        os.remove(SOCK_PATH)
        
    server = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    server.bind(SOCK_PATH)
    os.chmod(SOCK_PATH, 0o777) 
    server.listen(1)
    
    try:
        while True:
            print("\n------------------------------------------------")
            print("⏳ 自组网桥已就绪！等待 C++ 坐标桥接器连接...")
            print("------------------------------------------------")
            
            conn, addr = server.accept()
            print("✅ C++ 桥接器已连接，开始高频同步坐标！")
            buffer = ""

            while True:
                try:
                    raw_data = conn.recv(4096).decode()
                    if not raw_data: 
                        print("❌ C++ 桥接器主动断开了连接。")
                        break
                        
                    buffer += raw_data
                    
                    while '\n' in buffer:
                        line, buffer = buffer.split('\n', 1) 
                        parts = line.strip().split(',')
                        
                        if len(parts) == 3:
                            try:
                                idx = int(parts[0])
                                x = float(parts[1])
                                y = float(parts[2])
                                if idx in stations:
                                    stations[idx].setPosition(f'{x},{y},0')
                                    net.updateNodeConn()
                                    print(f"DEBUG: Sta {idx} 坐标已同步为: {x}, {y}")
                            except ValueError:
                                pass 
                                
                except ConnectionResetError:
                    print("⚠️ C++ 桥接器异常崩溃！(Connection Reset)")
                    break
                except Exception as e:
                    print(f"⚠️ 解析坐标时发生未知错误: {e}")
                    break
                
    except KeyboardInterrupt:
        print("\n🛑 接收到退出信号 (Ctrl+C)，准备清理环境...")
        
    finally:
        print("*** 正在关闭 Mininet-WiFi 仿真网络...")
        net.stop()
        if os.path.exists(SOCK_PATH): 
            os.remove(SOCK_PATH)
        print("*** 仿真结束，拜拜！")

if __name__ == "__main__":
    start_mn_manager()