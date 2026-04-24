# 关闭 swap（K8s 要求）
sudo swapoff -a
# 永久关闭：注释 /etc/fstab 中的 swap 行

# 关闭防火墙（或放行所需端口）
sudo systemctl stop firewalld   # CentOS
sudo systemctl disable firewalld

# 设置主机名
sudo hostnamectl set-hostname k8s-master   # master 节点
sudo hostnamectl set-hostname k8s-worker1   # worker 节点

# 配置 hosts 文件
cat <<EOF | sudo tee -a /etc/hosts
192.168.1.10 k8s-master
192.168.1.11 k8s-worker1
EOF

# 加载内核模块（overlay 和 br_netfilter）
cat <<EOF | sudo tee /etc/modules-load.d/k8s.conf
overlay
br_netfilter
EOF

sudo modprobe overlay
sudo modprobe br_netfilter

# 设置内核参数（允许 iptables 看到桥接流量）
cat <<EOF | sudo tee /etc/sysctl.d/k8s.conf
net.bridge.bridge-nf-call-iptables  = 1
net.bridge.bridge-nf-call-ip6tables = 1
net.ipv4.ip_forward                 = 1
EOF

sudo sysctl --system


# 安装 containerd
sudo apt update && sudo apt install -y containerd   # Ubuntu
sudo yum install -y containerd                      # CentOS

# 生成默认配置
sudo mkdir -p /etc/containerd
containerd config default | sudo tee /etc/containerd/config.toml

# 修改 cgroup 驱动为 systemd
sudo sed -i 's/SystemdCgroup = false/SystemdCgroup = true/' /etc/containerd/config.toml

# 重启 containerd
sudo systemctl restart containerd
sudo systemctl enable containerd

sudo apt update
sudo apt install -y apt-transport-https ca-certificates curl

curl -fsSL https://pkgs.k8s.io/core:/stable:/v1.29/deb/Release.key | sudo gpg --dearmor -o /etc/apt/keyrings/kubernetes-apt-keyring.gpg
echo 'deb [signed-by=/etc/apt/keyrings/kubernetes-apt-keyring.gpg] https://pkgs.k8s.io/core:/stable:/v1.29/deb/ /' | sudo tee /etc/apt/sources.list.d/kubernetes.list

sudo apt update
sudo apt install -y kubelet kubeadm kubectl
sudo apt-mark hold kubelet kubeadm kubectl   # 禁止自动升级

# 初始化容易出错的步骤，通常是3.9版本的设定问题
sudo kubeadm init --pod-network-cidr=10.244.0.0/16   # Flannel 网络使用该网段

四、安装 Pod 网络插件（CNI）

只有安装网络插件后，节点之间才能通信。

以 Flannel 为例：
bash

kubectl apply -f https://github.com/flannel-io/flannel/releases/latest/download/kube-flannel.yml

# nerdctl安装
wget https://github.com/containerd/nerdctl/releases/download/v2.2.1/nerdctl-2.2.1-linux-amd64.tar.gz
sudo tar Cxzvf /usr/local/bin nerdctl-2.2.1-linux-amd64.tar.gz

## 下载 BuildKit
wget https://github.com/moby/buildkit/releases/download/v0.20.2/buildkit-v0.20.2.linux-amd64.tar.gz
sudo tar Cxzvf /usr/local buildkit-v0.20.2.linux-amd64.tar.gz

# 创建 systemd 服务并启动
sudo cat <<EOF > /etc/systemd/system/buildkitd.service
[Unit]
Description=BuildKit Daemon

[Service]
ExecStart=/usr/local/bin/buildkitd

[Install]
WantedBy=multi-user.target
EOF

sudo systemctl daemon-reload
sudo systemctl start buildkitd
sudo systemctl enable buildkitd


# 新的结构：
project_k8s/
├── Chart.yaml
├── values.yaml
└── templates/
    ├── configmap.yaml
    ├── service.yaml
    ├── statefulset.yaml
   
## 先删旧 release：
helm uninstall drone-swarm

## 安装注册：
helm install <release-name> <chart-path>
cd ~/swarm/project_k8s
helm install drone-swarm ./drone-swarm

## 更新
helm upgrade drone-swarm .

### 注释
kubectl get all
kubectl get cm
kubectl get svc
kubectl get statefulset

kubectl delete statefulset drone-swarm #清理单体注册的
kubectl delete svc drone-swarm-svc
kubectl delete cm drone-entry-script

kubectl delete pod drone-swarm-0 drone-swarm-1 drone-swarm-2
kubectl delete pods -l app=drone-swarm

# 内存清理用
cd ~/PX4-Autopilot
rm -rf build/
rm -rf ~/.gazebo
rm -rf ~/.ignition
rm -rf ~/.cache/*

# mininet看数据：宿主机
 ps -ef | grep 'mininet:sta0' | grep -v grep
：：：：：：root     2143005 2142746  0 20:21 pts/21   00:00:00 bash --norc --noediting -is mininet:sta0
sudo nsenter -t 2143005 -n tcpdump -i veth-h0 -n host 239.192.1.1 -v




