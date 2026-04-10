#!/bin/bash

if [ -z "$DRONE_ID" ] && [ -n "$POD_NAME" ]; then
    INDEX=${POD_NAME##*-}
    DRONE_ID=$((INDEX + 1))
else
    DRONE_ID=${DRONE_ID:-1}
fi

AGENT_PORT=$((8880 + DRONE_ID))
MASTER_IP=${MASTER_IP:-"192.168.0.17"}


echo "Waiting for net1 interface..."
while ! ip addr show net1 > /dev/null 2>&1; do sleep 1; done
WIFI_IP=$(ip -4 addr show net1 | grep -oP '(?<=inet\s)\d+(\.\d+){3}')
export ROS_IP=$WIFI_IP


export CYCLONEDDS_URI="<CycloneDDS><Domain><General><NetworkInterfaceAddress>eth0</NetworkInterfaceAddress></General></Domain></CycloneDDS>"

export ROS_DOMAIN_ID=$((100 + DRONE_ID))  
export ROS_LOCALHOST_ONLY=0
# export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp

echo "------------------------------------------------"
echo "Drone ID: $DRONE_ID"
echo "ZMQ Data IP (net1): $WIFI_IP"
echo "Master IP: $MASTER_IP"
echo "MicroXRCEAgent Port: $AGENT_PORT"
echo "ROS_DOMAIN_ID: $ROS_DOMAIN_ID"
echo "-----------------------------"

source /opt/ros/humble/setup.bash
cd /root/ws
source install/setup.bash


# MicroXRCEAgent udp4 -p $AGENT_PORT &
# AGENT_PID=$!
# sleep 3


until ping -c 1 $MASTER_IP > /dev/null 2>&1; do
    echo "Waiting for master $MASTER_IP ..."
    sleep 2
done
sleep 5  


ros2 launch px4ctrl run_with_ctrl.launch.py \
    drone_id:=${DRONE_ID}  &
sleep 5

until ros2 topic echo /drone_${DRONE_ID}/fmu/out/vehicle_status --once > /dev/null 2>&1; do
    echo "Still waiting for PX4 Heartbeat (vehicle_status)..."
    sleep 1
done


until ros2 topic echo /drone_${DRONE_ID}/odom --once > /dev/null 2>&1; do
    echo "Waiting for px4ctrl to process odom..."
    sleep 1
done


ros2 topic pub -r 1 -t 5 /drone_${DRONE_ID}/takeoff_land quadrotor_msgs/msg/TakeoffLand "{takeoff_land_cmd: 1}" &
sleep 5


echo "Starting planner..."
exec ros2 launch ego_planner swarm_gyf.launch.py drone_id:=${DRONE_ID} net_interface:=${WIFI_IP}


 
