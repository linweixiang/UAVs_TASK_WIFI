def start_mn_manager():
    DRONE_IDS = [1, 2, 3] # 你的无人机 ID 列表
    
    # 提前注入 K8s/Docker 的虚拟网卡 (你之前的 auto_inject_veth 函数)
    auto_inject_veth(drone_ids=DRONE_IDS)
    
    # =================================================================
    # 🌟 第一步：初始化 Mininet-WiFi 核心引擎
    # =================================================================
    # autoAssociation=False 很关键，因为我们要手动桥接 ZMQ 组播网络
    net = Mininet_wifi(controller=Controller, autoAssociation=False)
    
    stations = {}
    
    print("================================================")
    print("🚁 启动 Mininet-WiFi 无线网络仿真与信号模型...")
    print("================================================")
    
    # =================================================================
    # 🌟 第二步：添加虚拟无人机天线 (Station) 并设置初始位置
    # =================================================================
    for i in DRONE_IDS:
        name = f'sta{i}'
        # mode='g' 代表 802.11g (54Mbps)，你可以根据需要改成 'n' 或 'ac'
        # channel='1' 确保所有人都在同一个物理频段内，才能收到组播
        sta = net.addStation(name, position=f'{i*10},0,0', mode='g', channel='1')
        stations[i] = sta

    # =================================================================
    # 🌟 第三步：设置核心“无线电传播模型” (The Propagation Model)
    # =================================================================
    # 只有设置了这个，无人机飞远了之后，ZMQ 组播包才会因为信号弱而“丢包”，实现真实物理仿真！
    print("*** 设置传播模型 (Log-Distance Path Loss)...")
    
    # model='logDistance': 行业标准的对数距离路径损耗模型
    # exp=3.5: 环境衰减指数。2.0 相当于纯真空/开阔外场，3.5 相当于有障碍物的环境，你可以自由调整
    net.setPropagationModel(model='logDistance', exp=3.5)
    
    # （可选）你甚至可以设置所有天线的发射功率 (dBm)
    # for sta in net.stations:
    #     sta.setTxPower(15) 
    
    # =================================================================
    # 🌟 第四步：编译并启动虚拟物理层
    # =================================================================
    print("*** 启动网络中...")
    net.build()
    net.start()
    
    # =================================================================
    # 🌟 第五步：执行你刚才贴出的底层网卡桥接代码
    # =================================================================
    print("*** 正在进行底层的网卡交接与桥接...")
    for i in DRONE_IDS:
        veth_name = f'veth-h{i}'
        wlan_intf = f'sta{i}-wlan0'
        sta = stations[i]
        
        print(f"正在配置 {veth_name} <---> {wlan_intf}")
        os.system(f'brctl delif br-wifi {veth_name} 2>/dev/null')
        
        try: 
            Intf(veth_name, node=sta)
            sta.cmd(f'iw dev {wlan_intf} set 4addr on')
            sta.cmd(f'ip link add br-internal type bridge') 
            sta.cmd('echo 0 > /sys/class/net/br-internal/bridge/multicast_snooping') 
            sta.cmd(f'ip link set {veth_name} master br-internal')
            sta.cmd(f'ip link set {wlan_intf} master br-internal')  
            sta.cmd(f'ip link set br-internal up')
            sta.cmd(f'ip link set {veth_name} up')
            print(f" sta{i} 物理链路桥接成功 (ZMQ 组播通道畅通)")
        except Exception as e:
            print(f" sta{i} 桥接失败: {e}")

    # =================================================================
    # 🌟 第六步：启动 Unix Socket Server，倾听 C++ 发来的实时坐标
    # =================================================================
    SOCK_PATH = "/tmp/mn_wifi.sock"
    if os.path.exists(SOCK_PATH): 
        os.remove(SOCK_PATH)
        
    server = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    server.bind(SOCK_PATH)
    os.chmod(SOCK_PATH, 0o777) 
    server.listen(1)
    
    try:
        while True:
            print("\n⏳ 仿真网桥已就绪！等待 C++ 坐标桥接器连接...")
            conn, addr = server.accept()
            print("✅ C++ 桥接器已连接！")
            
            # ... (这部分是你用来接收数据并执行 stations[idx].set_pos 的缓冲切割逻辑) ...
            # ...
            
    except KeyboardInterrupt:
        print("\n🛑 接收到退出信号 (Ctrl+C)...")
    finally:
        net.stop()
        if os.path.exists(SOCK_PATH): os.remove(SOCK_PATH)