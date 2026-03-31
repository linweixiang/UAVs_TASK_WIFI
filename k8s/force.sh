#!/bin/bash
# 🚁 仿真网卡注入工具 (终极防弹清洗版)

BRIDGE="br-wifi"
NAMESPACE="default"

echo "正在清理旧的残留网卡..."
for i in {0..10}; do sudo ip link del veth-h$i 2>/dev/null; done

PODS=$(kubectl get pods -n $NAMESPACE -l app=drone-swarm -o jsonpath='{.items[*].metadata.name}')

i=0
for POD in $PODS; do
    echo "------------------------------------------------"
    echo "正在处理: $POD"

    # 1. 精准提取纯净的 Container ID
    CONT_ID=$(kubectl get pod $POD -n $NAMESPACE -o jsonpath='{.status.containerStatuses[0].containerID}' | sed 's/.*\/\///')
    
    if [ -z "$CONT_ID" ]; then
        echo "❌ 无法获取 $POD 的容器 ID跳过。"
        continue
    fi

    # 2. 使用 crictl 获取 PID，并通过正则表达式严格只取第一个匹配的数字
    PID=$(sudo crictl inspect "$CONT_ID" 2>/dev/null | grep -m 1 -oP '(?<="pid": )\d+')

    # 彻底清洗：强制删掉所有非数字字符（消灭隐形换行符）
    PID=$(echo "$PID" | tr -dc '0-9')

    if [ -z "$PID" ]; then
        echo "❌ 提取纯数字 PID 失败，跳过。"
        continue
    fi

    echo "✅ 锁定绝对纯净 PID: [$PID]"

    # 3. 制作网线
    VETH_HOST="veth-h$i"
    VETH_POD="veth-p$i"
    
    sudo ip link add $VETH_HOST type veth peer name $VETH_POD

    # 4. 把宿主机端插进 br-wifi
    sudo brctl addif $BRIDGE $VETH_HOST
    sudo ip link set $VETH_HOST up

    # 5. Pod 端插线 (此时 PID 绝对干净，nsenter 不会再抽风)
    sudo ip link set $VETH_POD netns $PID
    sudo nsenter -t $PID -n ip link set $VETH_POD name net1
    sudo nsenter -t $PID -n ip addr add 10.0.0.$((i+1))/24 dev net1
    sudo nsenter -t $PID -n ip link set net1 up

    echo "🚀 成功: $POD 已完美连接，内部 IP: 10.0.0.$((i+1))"
    ((i++))
done

echo "------------------------------------------------"
echo "=== 当前网桥状态 ==="
brctl show $BRIDGE