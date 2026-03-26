#!/bin/bash
# 启动姿态控制

# # 发布 OffboardControlMode 心跳
# ros2 topic pub /fmu/in/offboard_control_mode px4_msgs/msg/OffboardControlMode \
# "{timestamp: 0, position: false, velocity: false, acceleration: false, attitude: true, body_rate: false}" \
# --rate 10 &
# PID1=$!

# # 发布姿态设定点
# ros2 topic pub /fmu/in/vehicle_attitude_setpoint px4_msgs/msg/VehicleAttitudeSetpoint \
# "{timestamp: 0, q_d: [1.0, 0.0, 0.0, 0.0], thrust_body: [0.0, 0.0, -0.5]}" \
# --rate 10 &
# PID2=$!

# sleep 3
# 解锁
ros2 topic pub --once /px4_2/fmu/in/vehicle_command px4_msgs/msg/VehicleCommand \
"{command: 400, param1: 1.0}"

sleep 1
# 切换到 Offboard 模式
ros2 topic pub --once /px4_2/fmu/in/vehicle_command px4_msgs/msg/VehicleCommand \
"{command: 176, param1: 1.0, param2: 6.0}"

echo "Press Ctrl+C to stop all publishers"
wait $PID1 $PID2
