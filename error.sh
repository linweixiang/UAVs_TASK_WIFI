#!/bin/bash
# 文件名: entry.sh (随 Docker 镜像打包，也可被 ConfigMap 覆盖)

# --- 1. 智能解析无人机 ID (Docker / K8s 双重兼容) ---
if [ -n "$DRONE_ID" ]; then
    # 场景 A: docker run -e DRONE_ID=6 直接传入了明确的 ID
    echo "检测到外部注入 DRONE_ID: $DRONE_ID"
elif [ -n "$POD_NAME" ]; then
    # 场景 B: K8s StatefulSet 环境，通过 Downward API 注入了 POD_NAME (如 drone-swarm-5)
    INDEX=${POD_NAME##*-}
    DRONE_ID=$((INDEX + 1))
    echo "从 POD_NAME 解析出 DRONE_ID: $DRONE_ID"
else
    # 场景 C: 纯本地无参数运行，兜底防呆
    DRONE_ID=1
    echo "警告: 未提供 DRONE_ID 或 POD_NAME, 使用默认值 DRONE_ID: $DRONE_ID"
fi

# 接收其他环境变量 (带默认值)
MASTER_IP=${MASTER_IP:-"127.0.0.1"}
# 【注意】本地 Docker 测试时，你的网卡大概率不叫 net1，可能是 eth0。这里保留默认 net1。
SIM_WIFI_IFACE=${SIM_WIFI_IFACE:-"net1"}
STARTUP_DELAY_MULTIPLIER=${STARTUP_DELAY_MULTIPLIER:-2}

export ROS_DOMAIN_ID=${ROS_DOMAIN_ID:-42}
export ROS_LOCALHOST_ONLY=0
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp

# --- 2. 等待并绑定虚拟网卡 ---
echo "正在等待虚拟网卡 ${SIM_WIFI_IFACE} 就绪..."
while ! ip addr show ${SIM_WIFI_IFACE} > /dev/null 2>&1; do sleep 1; done

WIFI_IP=$(ip -4 addr show ${SIM_WIFI_IFACE} | grep -oP '(?<=inet\s)\d+(\.\d+){3}')
export ROS_IP=$WIFI_IP
export CYCLONEDDS_URI="<CycloneDDS><Domain><General><NetworkInterfaceAddress>${SIM_WIFI_IFACE}</NetworkInterfaceAddress></General></Domain></CycloneDDS>"

AGENT_PORT=$((8880 + DRONE_ID))

echo "------------------------------------------------"
echo "无人机 Pod 启动! ID: $DRONE_ID"
echo "通信网卡: $SIM_WIFI_IFACE | 仿真 IP: $WIFI_IP"
echo "宿主机 IP: $MASTER_IP | Agent 端口: $AGENT_PORT"
echo "------------------------------------------------"

# --- 加载 ROS 2 环境 ---
source /opt/ros/humble/setup.bash
cd /root/ws
source install/setup.bash

# --- 3. 启动后台依赖进程 ---
MicroXRCEAgent udp4 -p $AGENT_PORT &

until ping -c 1 $MASTER_IP > /dev/null 2>&1; do
    echo "等待宿主机 $MASTER_IP ..."
    sleep 2
done

# 动态错峰启动延时 (本地单机运行跑得快，其实不需要等太久)
sleep $((DRONE_ID * STARTUP_DELAY_MULTIPLIER)) 

# --- 4. 启动控制程序 ---
ros2 launch px4ctrl run_with_ctrl.launch.py \
    drone_id:=${DRONE_ID} \
    simulator_ip:=${MASTER_IP} &
sleep 5

ros2 topic pub --once /drone_${DRONE_ID}/takeoff_land quadrotor_msgs/msg/TakeoffLand "{takeoff_land_cmd: 1}" &

# --- 5. 启动主程序 (exec 替换 PID 1) ---
echo "启动规划器 ego_planner..."
exec ros2 launch ego_planner swarm_gyf.launch.py drone_id:=${DRONE_ID}


