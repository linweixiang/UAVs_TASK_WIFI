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
killall -9 px4 gz-sim ruby ros_gz_bridge 2>/dev/null
sleep 2

# ==========================================
# 2. 步骤一：创建 Gazebo 空白世界
# ==========================================
echo "步骤 1: 正在启动 Gazebo 空白世界 ($WORLD_NAME)..."
# 使用 -r 参数表示直接运行，-s 表示 headless (如果需要界面请去掉 -s)
echo "步骤 2: 启动全局仿真时钟桥接..."
# gnome-terminal -- bash -c "export GZ_VERSION=harmonic && \
#     export RMW_IMPLEMENTATION=rmw_fastrtps_cpp && \
#     source ~/ros_gz_ws/install/setup.bash && \
#     ros2 run ros_gz_bridge parameter_bridge '/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'; exec bash" &
gnome-terminal -- bash -c "export RMW_IMPLEMENTATION=rmw_fastrtps_cpp && \
    cd $PX4_DIR && \
    export PX4_SYS_AUTOSTART=4001 && \
    export PX4_GZ_STANDALONE=1 && \
    export PX4_GZ_WORLD=$WORLD_NAME && \
    export PX4_GZ_MODEL=x500 && \
    export PX4_GZ_MODEL_POSE=\"0.0,999,0.2\" && \
    export PX4_UXRCE_DDS_NS=px4_999 && \
    ./build/px4_sitl_default/bin/px4 -i 999; \
    exec bash" &
sleep 12

# ==========================================
# 3. 步骤二：启动全局仿真时钟桥接
# ==========================================
echo "步骤 2: 启动全局仿真时钟桥接..."
# gnome-terminal -- bash -c "source ~/ros_gz_ws/install/setup.bash && \
# ros2 run ros_gz_bridge parameter_bridge '/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'; exec bash"  
gnome-terminal -- bash -c "export RMW_IMPLEMENTATION=rmw_fastrtps_cpp && \
source ~/ros_gz_ws/install/setup.bash && \
ros2 run ros_gz_bridge parameter_bridge '/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'; exec bash"
sleep 3

echo "清理历史 instance 缓存..."
rm -rf $PX4_DIR/build/px4_sitl_default/instance_*
# ==========================================
# 4. 步骤三：循环加入 PX4 无人机模型
# ==========================================
for (( i=0; i<$NUM_DRONES; i++ ))
do
    DRONE_ID=$((i + 1))
    AGENT_PORT=$((30880 + DRONE_ID))
    POD_NAME="${POD_PREFIX}-${i}"

    echo "------------------------------------------------"
    echo "[无人机 $DRONE_ID] 正在同步 Pod: $POD_NAME"

    # ======= 阻塞等待 Pod 就绪 =======
    TARGET_IP=""
    TIMEOUT=60       # 最长等待 60 秒
    ELAPSED=0
    SLEEP_INTERVAL=2

    while [ -z "$TARGET_IP" ] && [ $ELAPSED -lt $TIMEOUT ]; do
        TARGET_IP=$(kubectl get pod $POD_NAME -n default -o jsonpath='{.status.podIP}' 2>/dev/null)
        if [[ -z "$TARGET_IP" ]] || [[ ! $TARGET_IP =~ ^[0-9]+\.[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
            TARGET_IP=""
            echo "   [!] Pod $POD_NAME 尚未就绪，等待中... ($ELAPSED/$TIMEOUT)"
            sleep $SLEEP_INTERVAL
            ELAPSED=$((ELAPSED + SLEEP_INTERVAL))
        fi
    done

    if [ -z "$TARGET_IP" ]; then
        echo "   [✗] 等待超时！Pod $POD_NAME 无法获取 IP，跳过启动 PX4 $DRONE_ID"
        continue
    fi

    echo "   [√] 目标 Agent IP: $TARGET_IP"

    # 计算位置 (排成一排)
    Y_POS=$(echo "scale=1; $DRONE_ID * 2.0" | bc)
 
    # 核心逻辑：所有机型都使用 PX4_GZ_STANDALONE=1 
    # 这样它们就不会尝试启动新世界，而是寻找现有的仿真环境PX4_UXRCE_DDS_HOST=$TARGET_IP \
    echo "   [*] 注入模型 $DRONE_ID 到 Gazebo..."
    
    # 直接在 PX4 根目录下运行，让 -i 自动处理隔离
    gnome-terminal -- bash -c "export RMW_IMPLEMENTATION=rmw_fastrtps_cpp && \
        cd $PX4_DIR && \
        export GZ_VERSION=harmonic && \
        export PX4_SYS_AUTOSTART=4001 && \
        export PX4_GZ_STANDALONE=1 && \
        export PX4_GZ_WORLD=$WORLD_NAME && \
        export PX4_GZ_MODEL=x500 && \
        export PX4_GZ_MODEL_POSE=\"0.0,${Y_POS},0.2\" && \
        export PX4_UXRCE_DDS_NS=px4_${DRONE_ID} && \
        export PX4_UXRCE_DDS_PORT=$AGENT_PORT && \
        export PX4_UXRCE_DDS_HOST=192.168.0.17 && \
        ./build/px4_sitl_default/bin/px4 -i $DRONE_ID; \
        exec bash" &
        
    sleep 10
done

echo "================================================"
echo "🎉 全自动链路已建立：Gazebo -> 时钟 -> PX4集群"
echo "================================================"