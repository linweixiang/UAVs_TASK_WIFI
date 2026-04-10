FROM docker.m.daocloud.io/library/ros:humble-ros-base AS builder

WORKDIR /root/ws

# 1. 拷贝主工程
COPY ego-planner-swarm ./src
# COPY micro ./src

# 2. 安装依赖（加 git 和 colcon 扩展）


RUN rm -rf /var/lib/apt/lists/* && \
    apt-get update && \
    apt-get install -y --no-install-recommends \
    git \
    python3-colcon-common-extensions \
    libarmadillo-dev libzmq3-dev libboost-thread-dev libboost-system-dev \
    libpcl-dev libeigen3-dev libgoogle-glog-dev libdw-dev libglpk-dev \
    ros-humble-cv-bridge ros-humble-nav-msgs ros-humble-geometry-msgs \
    ros-humble-sensor-msgs ros-humble-std-msgs ros-humble-visualization-msgs \
    ros-humble-tf2 ros-humble-tf2-geometry-msgs ros-humble-tf2-ros \
    ros-humble-mavros-msgs ros-humble-image-transport ros-humble-laser-geometry \
    ros-humble-pcl-conversions ros-humble-pcl-ros \
    ros-humble-rosidl-default-generators \
    ros-humble-fastcdr \
    ros-humble-fastrtps && \
    rm -rf /var/lib/apt/lists/*

RUN rm -rf /var/lib/apt/lists/* && \
    apt-get update && \
    apt-get install -y ros-humble-domain-bridge && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /root/ws/src
 

WORKDIR /root/ws

RUN . /opt/ros/humble/setup.sh && \
    colcon build --packages-select px4_msgs && \
    . install/setup.sh && \
    colcon build --parallel-workers 2
# RUN . /opt/ros/humble/setup.sh && \
#     colcon build --parallel-workers 2

# ==========================================
# 第二阶段：运行阶段 (Runtime)
# ==========================================
 
FROM docker.m.daocloud.io/library/ros:humble-ros-base

WORKDIR /root/ws

# 安装运行依赖
RUN apt-get update && apt-get install -y --no-install-recommends \
    ros-humble-domain-bridge \
    iproute2 \
    iputils-ping \
    ros-humble-fastrtps \
    ros-humble-fastcdr \
    ros-humble-cv-bridge \
    ros-humble-pcl-ros \
    ros-humble-mavros-msgs \
    && rm -rf /var/lib/apt/lists/*

# 从 builder 拷贝编译产物
COPY --from=builder /root/ws/install ./install

# 启动脚本
COPY entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh

ENV ROS_DISTRO=humble
ENV LD_LIBRARY_PATH=/root/ws/install/lib:/opt/ros/humble/lib:$LD_LIBRARY_PATH

RUN echo "source /opt/ros/humble/setup.bash" >> ~/.bashrc && \
    echo "source /root/ws/install/setup.bash" >> ~/.bashrc

ENTRYPOINT ["/entrypoint.sh"]