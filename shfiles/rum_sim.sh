#!/bin/bash

# 给这个 tmux 会话起个名字
SESSION_NAME="px4_swarm"

# 如果之前有同名的会话没关干净，先杀掉它
tmux kill-session -t $SESSION_NAME 2>/dev/null


# 1. 创建一个新会话（后台运行）
tmux new-session -d -s $SESSION_NAME

# ==================== 窗口划分与命令分发 ====================

# 【左上窗】: 启动 Micro-XRCE-DDS Agent
tmux send-keys -t $SESSION_NAME "MicroXRCEAgent udp4 -p 8888" C-m

# 【右上窗】: 左右对半分屏，启动 PX4 SITL + Gazebo
tmux split-window -h

tmux send-keys -t $SESSION_NAME "killall -9 px4" C-m
tmux send-keys -t $SESSION_NAME "cd ~/PX4-Autopilot && make px4_sitl gz_x500" C-m

# 【左下窗】: 在左边上下对半分屏，启动 ros_gz_bridge (提供 Odom)
tmux select-pane -t 0
tmux split-window -v
tmux send-keys -t $SESSION_NAME "source /opt/ros/humble/setup.bash" C-m
# 把 Gazebo 的上帝视角里程计桥接到 ROS 2 的 nav_msgs/Odometry
tmux send-keys -t $SESSION_NAME "source ~/swarm/ego-planner-swarm/install/setup.bash" C-m
tmux send-keys -t $SESSION_NAME "ros2 launch ego_planner single_run_in_sim.launch.py" C-m

# 【右下窗】: 在右边上下对半分屏，启动你的 px4ctrl
tmux select-pane -t 2
tmux split-window -v
tmux send-keys -t $SESSION_NAME "cd /home/goodfly/swarm/ego-planner-swarm" C-m
tmux send-keys -t $SESSION_NAME "source install/setup.bash" C-m
# 等待 5 秒，让 Gazebo 先把模型建好，再拉起控制节点
tmux send-keys -t $SESSION_NAME "sleep 5 && ros2 launch px4ctrl run_with_ctrl.launch.py" C-m

# ============================================================

# 2. 切换到写好的 tmux 会话，展示到屏幕上
tmux attach-session -t $SESSION_NAME
