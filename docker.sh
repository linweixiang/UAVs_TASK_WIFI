# 注意：如果本地没有 net1 网卡，记得用 -e SIM_WIFI_IFACE=eth0 覆盖过去，否则死循环等网卡
docker run -it --rm \
  -e DRONE_ID=6 \
  -e MASTER_IP=192.168.0.17 \
  -e SIM_WIFI_IFACE=eth0 \
  ego-planner-swarm:latest #镜像名称
