instance_$i 目录：这是 PX4 SITL 区分多机的核心。每个实例 -i $i 都会去找对应的 instance_N 文件夹。我们在里面写入 config.txt，PX4 启动时就会像读取真实 SD 卡配置文件一样修改 UXRCE_DDS_PRT 参数。

    坐标自动计算 (Y_POSE)：脚本中使用 bc 命令简单计算了 Y 轴坐标，防止所有无人机重叠在 (0,0,0) 点导致 Gazebo 物理引擎炸裂。

    PX4_GZ_STANDALONE=1：只有第一架飞机负责启动 Gazebo 渲染引擎。后续飞机只是把自己的模型插入到已经存在的 Gazebo 场景中，这样可以极大地节省主机的 CPU/GPU 资源。

    端口匹配：

        主机端：PX4 往 8880 + i 发送数据。

        K8s 端：StatefulSet 的 Pod 监听 8880 + i 接收数据。

        由于 Pod 使用了 hostNetwork: true，它们完全可以通过 localhost 或主机 IP 实现一对一的通信。

现在的完整工作流：

    修改脚本：将主机脚本的 NUM_DRONES 和 K8s YAML 的 replicas 都设为相同的值（如 5）。

    启动物理层：在主机运行 ./start_px4_swarm.sh。

    启动大脑层：执行 kubectl apply -f drone-swarm-auto.yaml。

    一键起飞：执行起飞的 Job。

这样，你就拥有了一个可以随时通过修改一个数字来扩缩容的无人机集群仿真平台了。你会需要我帮你把“起飞 Job”的代码也改成这种根据环境变量自动循环发布的模式吗？
A. 安装 Multus CNI

在你的 K8s 节点上执行（以常见的 kubeadm 环境为例）：
Bash

kubectl apply -f https://github.com/k8snetworkplumbingwg/multus-cni/raw/master/deployments/multus-daemonset-thick.yml

别忘了在 192.168.0.17 宿主机上执行 sudo ip route add 10.0.0.0/24 dev br-wifi。如果没有这一步，宿主机上的 PX4 发出的包找不到路去 Pod 里的 Agent。


kubectl logs -f drone-brain-0

g++ -g -std=c++17 src/hightuopu.cpp -o odom_bridge
