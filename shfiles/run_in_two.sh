#!/bin/bash

# start_cluster_gnome.sh - 使用 gnome-terminal 启动双无人机集群仿真

# 设置工作目录（请根据实际路径修改）
PX4_DIR=~/PX4-Autopilot
ROS_WS=~/swarm/ego-planner-swarm  # 你的 ROS 2 工作空间路径

# 清理可能残留的进程（可选）
# killall -9 px4 MicroXRCEAgent 2>/dev/null
killall -9 px4 gz-sim ruby MicroXRCEAgent ros_gz_bridge

echo "启动 PX4 SITL 实例 1 (ID=1)..."
# gnome-terminal -- bash -c "cd $PX4_DIR && \
#     PX4_SYS_AUTOSTART=4001 PX4_GZ_MODEL=x500 \
#     PX4_GZ_MODEL_POSE=\"0.0,-0.7, 0.4\" \
#     ./build/px4_sitl_default/bin/px4 -i 1; exec bash"
gnome-terminal -- bash -c "cd $PX4_DIR && \
    PX4_GZ_WORLD="default" \
    PX4_SYS_AUTOSTART=4001 PX4_GZ_MODEL=x500 \
    PX4_GZ_MODEL_POSE=\"0.0,-0.7\" \
    ./build/px4_sitl_default/bin/px4 -i 1; exec bash"

sleep 10
echo "启动 PX4 SITL 实例 2 (ID=2)..."

gnome-terminal -- bash -c "cd $PX4_DIR && \
    PX4_GZ_STANDALONE=1 \
    PX4_SYS_AUTOSTART=4001 PX4_GZ_MODEL=x500 \
    PX4_GZ_MODEL_POSE=\"0.0,0.7\" \
    ./build/px4_sitl_default/bin/px4 -i 2; exec bash"

echo "启动 Micro XRCE-DDS Agent..."
gnome-terminal -- bash -c "MicroXRCEAgent udp4 -p 8888; exec bash"
# 将 Gazebo 的时钟桥接到 ROS 2

echo "启动 ros_gz_bridge..."
gnome-terminal -- bash -c "source ~/ros_gz_ws/install/setup.bash && \
ros2 run ros_gz_bridge parameter_bridge '/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'; exec bash"

# 等待几秒确保 Agent 启动
sleep 10

echo "启动 px4ctrl 控制器 (ID=1)..."
gnome-terminal -- bash -c "cd $ROS_WS && source install/setup.bash && \
    ros2 launch px4ctrl run_with_ctrl.launch.py drone_id:=1; exec bash"

echo "启动 px4ctrl 控制器 (ID=2)..."
gnome-terminal -- bash -c "cd $ROS_WS && source install/setup.bash && \
    ros2 launch px4ctrl run_with_ctrl.launch.py drone_id:=2; exec bash"

sleep 20s
#  ros2 topic pub --once /px4_1/fmu/in/vehicle_command px4_msgs/msg/VehicleCommand '{command: 400, param1: 1.0}'
#  ros2 topic pub --once /px4_1/fmu/in/vehicle_command px4_msgs/msg/VehicleCommand '{command: 176, param1: 1.0, param2: 6.0}'

# gnome-terminal -- bash -c "cd $ROS_WS && \
# ros2 topic pub --once /px4_1/fmu/in/vehicle_command px4_msgs/msg/VehicleCommand '{command: 400, param1: 1.0}' && \
# sleep 1 && \
# ros2 topic pub --once /drone_1/takeoff_land quadrotor_msgs/msg/TakeoffLand '{takeoff_land_cmd: 1}'; \
# sleep 10 && \
# ros2 topic pub --once /px4_1/fmu/in/vehicle_command px4_msgs/msg/VehicleCommand '{command: 176, param1: 1.0, param2: 6.0}'; \
# exec bash"
gnome-terminal -- bash -c "cd $ROS_WS && \
    ros2 topic pub --once /drone_1/takeoff_land quadrotor_msgs/msg/TakeoffLand '{takeoff_land_cmd: 1}'; \
    exec bash"

# gnome-terminal -- bash -c "cd $ROS_WS && \
# ros2 topic pub --once /px4_2/fmu/in/vehicle_command px4_msgs/msg/VehicleCommand '{command: 400, param1: 1.0}' && \
# sleep 1 && \
# ros2 topic pub --once /drone_2/takeoff_land quadrotor_msgs/msg/TakeoffLand '{takeoff_land_cmd: 1}'; \
# sleep 10 && \
# ros2 topic pub --once /px4_2/fmu/in/vehicle_command px4_msgs/msg/VehicleCommand '{command: 176, param1: 1.0, param2: 6.0}'; \
# exec bash"
gnome-terminal -- bash -c "cd $ROS_WS && \
    ros2 topic pub --once /drone_2/takeoff_land quadrotor_msgs/msg/TakeoffLand '{takeoff_land_cmd: 1}'; \
    exec bash"

# sleep 30s
# - -0.1081017553806305
# - -0.08060165494680405
# - -0.8015714883804321

# - 0.22863759100437164
# - 0.1027316227555275
# - -0.622618556022644

# - -0.07941730320453644
# - -0.1387253999710083
# - -0.7925573587417603

# echo "启动 ego_planner 规划器 (ID=1)..."
# gnome-terminal -- bash -c "cd $ROS_WS && source install/setup.bash && \
#     ros2 launch ego_planner swarm_gyf.launch.py drone_id:=1; exec bash"

# echo "启动 ego_planner 规划器 (ID=2)..."
# gnome-terminal -- bash -c "cd $ROS_WS && source install/setup.bash && \
#     ros2 launch ego_planner swarm_gyf.launch.py drone_id:=2; exec bash"

echo "所有终端已启动，请分别查看各个窗口的输出。"
