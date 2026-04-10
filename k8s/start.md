# 先关闭分区交换 13304640530
sudo swapoff -a

# 如果使用 containerd
sudo systemctl start containerd
sudo systemctl enable containerd
sudo systemctl status containerd
# 启动 kubelet
sudo systemctl start kubelet
sudo systemctl enable kubelet   # 确保开机自启
sudo systemctl status kubelet


## 需要启动的终端
第一个：goodfly@master1:~/swarm$ sudo nerdctl -n k8s.io build -t ego-planner-swarm:mav .
第二个：goodfly@master1:~/swarm$ | sudo swapoff -a | sudo systemctl start containerd | sudo systemctl start kubelet | helm uninstall drone-swarm | helm install drone-swarm ./project_k8s |
第二.2个 ： goodfly@master1:~/swarm/project_k8s$ | helm upgrade drone-swarm . | kubectl delete pod drone-swarm-0 drone-swarm-1 drone-swarm-2
第三个：kubectl exec -it drone-swarm-0 -- /bin/bash | export ROS_LOCALHOST_ONLY=1 |  ros2 topic pub --once /drone_1/takeoff_land quadrotor_msgs/msg/TakeoffLand "{takeoff_land_cmd: 1}"
	kubectl exec -it drone-swarm-1 -- /bin/bash | export ROS_LOCALHOST_ONLY=1 |  ros2 topic pub --once /drone_2/takeoff_land quadrotor_msgs/msg/TakeoffLand "{takeoff_land_cmd: 1}"
	kubectl exec -it drone-swarm-2 -- /bin/bash | export ROS_LOCALHOST_ONLY=1 |  ros2 topic pub --once /drone_3/takeoff_land quadrotor_msgs/msg/TakeoffLand "{takeoff_land_cmd: 1}"
	
# 等待组件就绪（仅 master 节点）
## 检查所有节点状态
### 如果你之前已经为 goodfly 这个用户配置过权限，直接去掉 sudo 运行：
kubectl get nodes

### 如果能输出结果，说明配置文件在 /home/goodfly/.kube/config，以后跑 kubectl 都别加 sudo 就行。
 
## 查看 Pod 状态
kubectl get pods -n kube-system
$$
NAME                              READY   STATUS    RESTARTS       AGE
coredns-66f779496c-jpn27          1/1     Running   46 (30d ago)   61d
coredns-66f779496c-n7679          1/1     Running   46 (30d ago)   61d
etcd-master1                      1/1     Running   13 (30d ago)   61d
kube-apiserver-master1            1/1     Running   13 (30d ago)   61d
kube-controller-manager-master1   1/1     Running   6 (30d ago)    61d
kube-proxy-zjtg8                  1/1     Running   2 (30d ago)    61d
kube-scheduler-master1            1/1     Running   6 (30d ago)    61d
$$
$$
核心管理层（运行在你的 master1 节点上）
    kube-apiserver-master1（前台大堂经理 / 总司令）：
    这是 K8s 的大脑和唯一入口。无论是你敲击的 kubectl 命令，还是集群内部组件的互相通信，都必须先向它汇报。它负责接收你的 StatefulSet.yaml 文件。
    etcd-master1（公司顶级保险柜 / 核心数据库）：
    这是集群的记忆中枢。它保存了集群所有的状态数据（比如：你有多少架无人机、它们的 IP 是什么、现在是死是活）。如果它坏了，K8s 就会瞬间“失忆”。
    kube-scheduler-master1（HR 兼 调度员）：
    当 apiserver 接收到你要启动 10 架无人机的命令时，scheduler 就会去考察哪台机器（Node）的 CPU 和内存还够用，然后把无人机 Pod 分配过去。
    kube-controller-manager-master1（包工头 / 监工）：
    它是一个死循环控制器，永远在对比“理想状态”和“现实状态”。如果你在 YAML 里写了需要 3 架无人机（Replicas: 3），但突然有一架崩溃了，监工就会立刻发现现实变成了 2，并赶紧命令系统再拉起一架新的补上。
基础设施服务
    kube-proxy-zjtg8（交通警察 / 路由器）：
    它运行在每一个节点上。它负责维护网络规则，确保你的无人机 Pod 之间能够互相 PING 通，或者把外部的网络请求精准转发到对应的 Pod 里面。
    coredns-*（内部通讯录 / DNS 局）：
    在集群里，Pod 的 IP 经常变来变去（比如崩溃重启后 IP 就变了）。coredns 允许你的程序直接通过“名字”（比如 drone-swarm-svc）来互相访问，而不需要记住会变的 IP 地址。
$$


# 运行 StatefulSet YAML 文件
kubectl apply -f StatefulSet.yaml

# 验证 StatefulSet 创建
kubectl get statefulset         # 查看 StatefulSet 列表
kubectl get pods -w             # 观察 Pod 启动过程

# 构筑镜像
## nerdctl没有打包的能力，需要启动buildkitd

sudo nohup buildkitd > /tmp/buildkit.log 2>&1 &

sudo nerdctl -n k8s.io build -t ego-planner-swarm:latest .

# 打入k8s构筑空间
### K8s 的 command 覆盖的是 Docker 的 ENTRYPOINT（也就是容器启动时执行的主程序）。

### K8s 的 args 覆盖的是 Docker 的 CMD（也就是传给主程序的默认参数）。

## 方法一：构建时直接指定 K8s 的命名空间
sudo nerdctl --namespace k8s.io build -t ego-planner-swarm:latest .

## 方法二：如果镜像已经存在，可以打标签并导入
sudo nerdctl --namespace k8s.io tag ego-planner-swarm:latest ego-planner-swarm:latest

### 通常是针对已经编译后的文件，打包为镜像的时候需要去掉编译文件，与dockerfile同级别：
nano ~/swarm/.dockerignore

#### 忽略 ROS 2 的本地编译产物
build/
install/
log/
.vscode/
###### 或者
ego-planner-swarm/build/
ego-planner-swarm/install/
ego-planner-swarm/log/


## 注：部署 StatefulSet 时，在 Pod 的 imagePullPolicy 字段设置为 Never，让K8s优先使用本地构建的镜像而不是远程仓库拉取。
spec:
  containers:
  - name: ego-planner-swarm
    image: ego-planner-swarm:latest
    imagePullPolicy: Never
    
## 运行StatefulSet
kubectl apply -f StatefulSet.yaml

## 运行网卡注册表networkconfig
kubectl apply -f network-config.yaml

## 开启更新configmap
kubectl apply -f ConfigMap.yaml
kubectl rollout restart statefulset/drone-swarm

# 单独启动
见docker.sh
#### 注意：如果本地没有 net1 网卡，记得用 -e SIM_WIFI_IFACE=eth0 覆盖过去，否则死循环等网卡
docker run -it --rm \
  -e DRONE_ID=6 \
  -e MASTER_IP=192.168.0.17 \
  -e SIM_WIFI_IFACE=eth0 \
  ego-planner-swarm:latest #镜像名称

# 关闭pod
kubectl scale statefulset uav-controller --replicas=0 # uav-controller替换为drone-swarm

# 查看pod日志：
kubectl get pods -w 

kubectl logs -f <pod_name>
kubectl logs <pod_name>
kubectl exec -it <pod_name> -- /bin/bash

helm upgrade drone-swarm .

export ROS_DOMAIN_ID=101


# 镜像加载
sudo nerdctl images
sudo nerdctl save -o /home/goodfly/my-image.tar my-image:latest
sudo nerdctl save -o /home/goodfly/all-images.tar image1:tag1 image2:tag2



#mavlink
mavlink start -u 14541 -o 15541 -t 127.0.0.1 -m onboard
| 方向                | 端口         |
| ----------------- | ---------- |
| Pod → 主机 setpoint | 20000 + id |
| 主机 → PX4          | 15540 + id |
| PX4 → 主机          | 14540 + id |
| 主机 → Pod odom     | 21000 + id |

source install/setup.bash
ros2 launch mav_bridge bridge.launch.py drone_id:=1

