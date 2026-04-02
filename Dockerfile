# # ==========================================
# # 第一阶段：构建阶段 (Builder)
# # ==========================================
# FROM docker.m.daocloud.io/library/ros:humble-ros-base AS builder

# WORKDIR /root/ws
# COPY ego-planner-swarm ./src
# # 1. 先安装 rosdep 工具本身（及其依赖）
# RUN apt-get update && apt-get install -y --no-install-recommends \
#     # 系统基础库
#     libarmadillo-dev libzmq3-dev libboost-thread-dev libboost-system-dev \
#     libpcl-dev libeigen3-dev libgoogle-glog-dev libdw-dev libglpk-dev \
#     # ROS 2 核心消息与工具
#     ros-humble-cv-bridge \
#     ros-humble-nav-msgs \
#     ros-humble-geometry-msgs \
#     ros-humble-sensor-msgs \
#     ros-humble-std-msgs \
#     ros-humble-visualization-msgs \
#     ros-humble-tf2 \
#     ros-humble-tf2-geometry-msgs \
#     ros-humble-tf2-ros \
#     ros-humble-mavros-msgs \
#     ros-humble-image-transport \
#     ros-humble-laser-geometry \
#     ros-humble-pcl-conversions \
#     ros-humble-pcl-ros \
#     # 自定义消息生成工具 (必须)
#     ros-humble-rosidl-default-generators \
#     && rm -rf /var/lib/apt/lists/*
# # 1. 安装编译所需的系统库和 ROS 插件
# # RUN apt-get update && apt-get install -y \
# #     rosdep install --from-paths src --ignore-src -y --rosdistro humble && \
# #     rm -rf /var/lib/apt/lists/*
#     # libboost-all-dev \
#     # libeigen3-dev \
#     # libboost-thread-dev \
#     # libpcl-dev \
#     # libarmadillo-dev \
#     # libzmq3-dev \   
#     # ros-humble-pcl-conversions \
#     # ros-humble-laser-geometry \  
#     # ros-humble-mavros-msgs \
#     # && rm -rf /var/lib/apt/lists/*
 
# # 2. 编译项目 (修正了 colcon 参数)
# RUN . /opt/ros/humble/setup.sh && \
#     colcon build --symlink-install --packages-select px4_msgs && \
#     . install/setup.sh && \
#     # colcon build --symlink-install \
#     # --executor parallel \
#     # --parallel-workers 2 \
#     # --event-handlers console_direct+
#     colcon build --parallel-workers 2
# # ==========================================
# # 第二阶段：运行阶段 (Runtime)
# # ==========================================
# FROM docker.m.daocloud.io/library/ros:humble-ros-base

# WORKDIR /root/ws

# # 1. 安装运行时必须的工具 (删除了不需要的编译工具，减小体积)
# RUN apt-get update && apt-get install -y \
#     iproute2 \
#     ros-humble-cv-bridge \
#     ros-humble-pcl-ros \
#     ros-humble-mavros-msgs \
#     && rm -rf /var/lib/apt/lists/*

# # 2. 关键修改：从本地上下文目录拷贝 Agent
# # 确保你执行过上面的 mkdir 和 cp 命令
# COPY ./agent_bins/MicroXRCEAgent /usr/local/bin/
# COPY ./agent_bins/*.so* /usr/local/lib/
# RUN ldconfig

# # 3. 从 builder 阶段拷贝编译好的产物
# COPY --from=builder /root/ws/install ./install

# # 4. 拷贝并配置 entrypoint.sh
# COPY entrypoint.sh /entrypoint.sh
# RUN chmod +x /entrypoint.sh

# # 5. 设置环境变量
# ENV ROS_DISTRO=humble
# RUN echo "source /opt/ros/humble/setup.bash" >> ~/.bashrc && \
#     echo "source /root/ws/install/setup.bash" >> ~/.bashrc

# ENV LD_LIBRARY_PATH=/root/ws/install/lib:/usr/local/lib:$LD_LIBRARY_PATH

# ENTRYPOINT ["/entrypoint.sh"]
# ==========================================
# 第一阶段：构建阶段 (Builder)
# ==========================================
FROM docker.m.daocloud.io/library/ros:humble-ros-base AS builder

WORKDIR /root/ws
# 1. 拷贝源码
COPY ego-planner-swarm ./src

# 2. 安装编译所需的系统库和 ROS 依赖包
RUN apt-get update && apt-get install -y --no-install-recommends \
    libarmadillo-dev libzmq3-dev libboost-thread-dev libboost-system-dev \
    libpcl-dev libeigen3-dev libgoogle-glog-dev libdw-dev libglpk-dev \
    ros-humble-cv-bridge ros-humble-nav-msgs ros-humble-geometry-msgs \
    ros-humble-sensor-msgs ros-humble-std-msgs ros-humble-visualization-msgs \
    ros-humble-tf2 ros-humble-tf2-geometry-msgs ros-humble-tf2-ros \
    ros-humble-mavros-msgs ros-humble-image-transport ros-humble-laser-geometry \
    ros-humble-pcl-conversions ros-humble-pcl-ros \
    ros-humble-domain-bridge \
    ros-humble-rosidl-default-generators \
    && rm -rf /var/lib/apt/lists/*

# 3. 编译项目 
# ⚠️ 致命修复：彻底删除了 --symlink-install，确保生成真实文件，否则第二阶段会报 not found
RUN . /opt/ros/humble/setup.sh && \
    colcon build --packages-select px4_msgs && \
    . install/setup.sh && \
    colcon build --parallel-workers 2

# ==========================================
# 第二阶段：运行阶段 (Runtime)
# ==========================================
FROM docker.m.daocloud.io/library/ros:humble-ros-base

WORKDIR /root/ws

# 1. 安装运行时必备工具和依赖
RUN apt-get update && apt-get install -y --no-install-recommends \
    iproute2 \
    iputils-ping \
    ros-humble-fastrtps ros-humble-fastcdr \
    # ROS 2 运行时基础消息支持
    
    ros-humble-cv-bridge ros-humble-pcl-ros ros-humble-mavros-msgs \
    && rm -rf /var/lib/apt/lists/*

COPY ./Micro-XRCE-DDS-Agent /tmp/Micro-XRCE-DDS-Agent

# 直接进入目录开始编译（彻底绕过网络下载！）
RUN cd /tmp/Micro-XRCE-DDS-Agent && \
    mkdir build && cd build && \
    cmake .. && \
    make -j$(nproc) && \
    make install && \
    ldconfig /usr/local/lib/ && \
    rm -rf /tmp/Micro-XRCE-DDS-Agent

# 3. 从 builder 阶段拷贝编译好的实体产物
COPY --from=builder /root/ws/install ./install

# 4. 拷贝并配置启动脚本
COPY entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh

# 5. 设置环境变量 (将 ROS 和 /usr/local/lib 统一加入库搜索路径)
ENV ROS_DISTRO=humble
ENV LD_LIBRARY_PATH=/root/ws/install/lib:/usr/local/lib:/opt/ros/humble/lib:$LD_LIBRARY_PATH

RUN echo "source /opt/ros/humble/setup.bash" >> ~/.bashrc && \
    echo "source /root/ws/install/setup.bash" >> ~/.bashrc

ENTRYPOINT ["/entrypoint.sh"]