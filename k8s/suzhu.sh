#!/bin/bash
# start_host_sim.sh - 宿主机端自动化集群启动 (逻辑重构版)

# ==========================================
# 1. 核心自动化配置
# ==========================================
NUM_DRONES=3          
POD_PREFIX="drone-swarm"       
PX4_DIR=~/PX4-Autopilot        
WORLD_NAME="default"           # Gazebo 世界名称

echo "================================================"
echo "🚁 开始启动 K8s-PX4 仿真集群 (Gazebo 先行模式)"
echo "================================================"

echo "正在清理旧进程..."
killall -9 px4 gz-sim ruby MicroXRCEAgent ros_gz_bridge 2>/dev/null
sleep 2


echo "清理历史 instance 缓存..."
rm -rf $PX4_DIR/build/px4_sitl_default/instance_*
# ==========================================
# 4. 步骤三：循环加入 PX4 无人机模型
# ==========================================
for (( i=0; i<$NUM_DRONES; i++ ))
do

    # POD_NAME="${POD_PREFIX}-${i}"

    # echo "------------------------------------------------"
    # echo "[无人机 $DRONE_ID] 正在同步 Pod: $POD_NAME"

    # ======= 阻塞等待 Pod 就绪 =======
    # TARGET_IP=""
    # TIMEOUT=60       # 最长等待 60 秒
    # ELAPSED=0
    # SLEEP_INTERVAL=2

    # while [ -z "$TARGET_IP" ] && [ $ELAPSED -lt $TIMEOUT ]; do
    #     TARGET_IP=$(kubectl get pod $POD_NAME -n default -o jsonpath='{.status.podIP}' 2>/dev/null)
    #     if [[ -z "$TARGET_IP" ]] || [[ ! $TARGET_IP =~ ^[0-9]+\.[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    #         TARGET_IP=""
    #         echo "   [!] Pod $POD_NAME 尚未就绪，等待中... ($ELAPSED/$TIMEOUT)"
    #         sleep $SLEEP_INTERVAL
    #         ELAPSED=$((ELAPSED + SLEEP_INTERVAL))
    #     fi
    # done

    # if [ -z "$TARGET_IP" ]; then
    #     echo "   [✗] 等待超时！Pod $POD_NAME 无法获取 IP，跳过启动 PX4 $DRONE_ID"
    #     continue
    # fi

    # echo "   [√] 目标 Agent IP: $TARGET_IP"
    # =========== 结束 ==============
    # 计算位置 (排成一排)
    DRONE_ID=$((i + 1))
    AGENT_PORT=$((30880 + DRONE_ID))
    Y_POS=$(echo "scale=1; $DRONE_ID * 2.0" | bc)
 
    echo "   [*] 注入模型 $DRONE_ID 到 Gazebo..."
   
    if [ $DRONE_ID -eq 1 ]; then
        gnome-terminal -- bash -c "export RMW_IMPLEMENTATION=rmw_fastrtps_cpp && \
        cd $PX4_DIR && \
        export PX4_SYS_AUTOSTART=4001 && \
        export PX4_GZ_STANDALONE=0 && \
        export PX4_GZ_WORLD=$WORLD_NAME && \
        export PX4_GZ_MODEL=x500 && \
        export PX4_GZ_MODEL_POSE=\"0.0,${Y_POS},0.2\" && \
        export PX4_UXRCE_DDS_NS=px4_${DRONE_ID} && \
        export PX4_UXRCE_DDS_HOST=192.168.0.17 && \
        ./build/px4_sitl_default/bin/px4 -i ${DRONE_ID}; \
        exec bash" &
        sleep 30
    else
        gnome-terminal -- bash -c "export RMW_IMPLEMENTATION=rmw_fastrtps_cpp && \
        cd $PX4_DIR && \
        export GZ_VERSION=harmonic && \
        export PX4_SYS_AUTOSTART=4001 && \
        export PX4_GZ_STANDALONE=1 && \
        export PX4_GZ_WORLD=$WORLD_NAME && \
        export PX4_GZ_MODEL=x500 && \
        export PX4_GZ_MODEL_POSE=\"0.0,${Y_POS},0.2\" && \
        export PX4_UXRCE_DDS_NS=px4_${DRONE_ID} && \ 
        export PX4_UXRCE_DDS_HOST=192.168.0.17 && \
        ./build/px4_sitl_default/bin/px4 -i $DRONE_ID; \
        exec bash" &
        
        sleep 10
    fi
done

echo "步骤 2: 启动全局仿真时钟桥接..."
# gnome-terminal -- bash -c "source ~/ros_gz_ws/install/setup.bash && \
# ros2 run ros_gz_bridge parameter_bridge '/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'; exec bash"  
gnome-terminal -- bash -c "export RMW_IMPLEMENTATION=rmw_fastrtps_cpp && \
source ~/ros_gz_ws/install/setup.bash && \
ros2 run ros_gz_bridge parameter_bridge '/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'; exec bash"
sleep 3

echo "步骤 3: 启动mavlink数据转换代码..."
gnome-terminal -- bash -c "
source ~/swarm/tuopu/host_mavlink_bridge/install/setup.bash && \
ros2 launch host_mavlink_bridge mavlink.launch.py ; exec bash"
sleep 3

gnome-terminal -- bash -c "
source ~/swarm/tuopu/hang_ctrl/install/setup.bash&& \
ros2 launch hang_ctrl hang_ctrl.launch.py ; exec bash"
sleep 3

gnome-terminal -- bash -c "
cd ~/swarm/tuopu && \
sudo python3 mininet_wifi.py ; exec bash"
sleep 3

gnome-terminal -- bash -c "
cd ~/swarm/tuopu/odom_bridge && \
source install/setup.bash
ros2 run odom_bridge odom_aggregator ; exec bash"
sleep 3

echo "================================================"
echo "🎉 全自动链路已建立：Gazebo -> 时钟 -> PX4集群"
echo "================================================"

# kubectl scale statefulset drone-swarm --replicas=0 暂停pod
# kubectl scale statefulset drone-swarm --replicas=3 开始