#!/bin/bash

# 1. 获取所有相关的 Pod 名称 (根据你的标签或名称前缀过滤)
# 假设你的 Pod 命名规则是 drone-swarm-0, drone-swarm-1 ...
PODS=$(kubectl get pods -l app=drone-swarm -o jsonpath='{.items[*].metadata.name}')

if [ -z "$PODS" ]; then
    echo "未找到任何 drone pods。"
    exit 1
fi

echo "正在向所有 Pod 发送起飞指令..."

for POD in $PODS; do
    # 异步执行，提高效率
    (
        # 2. 提取 INDEX
        INDEX=${POD##*-}
        # 3. 计算 DRONE_ID
        DRONE_ID=$((INDEX + 1))
        
        echo "[Pod: $POD] 正在为 Drone_$DRONE_ID 发布起飞指令..."

        # 4. 执行 exec。注意：必须在内部 source 环境，因为 exec 不会自动加载 .bashrc
        kubectl exec $POD -- bash -c "
            source /opt/ros/humble/setup.bash
            # 如果有自定义工作空间也要 source
            # source /root/ros2_ws/install/setup.bash 
            
            export ROS_LOCALHOST_ONLY=1
            
            ros2 topic pub --once /drone_${DRONE_ID}/takeoff_land quadrotor_msgs/msg/TakeoffLand "{takeoff_land_cmd: 1}"
 
        "
        echo "[Pod: $POD] 指令已发送。"
    ) &
done

# 等待所有后台任务完成
wait
echo "所有起飞指令已送达。"