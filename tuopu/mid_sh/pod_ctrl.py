import subprocess
import sys

def run_in_pod(drone_id, ros_cmd):
    """通过 kubectl exec 在对应 Pod 中执行 ROS 2 命令"""
    # 假设 Pod 命名规则是 drone-swarm-0, drone-swarm-1 ...
    # INDEX = ID - 1
    pod_name = f"drone-swarm-{drone_id - 1}"
    
    # 构建完整的 kubectl 命令
    # 注意：使用 ROS_LOCALHOST_ONLY=1 穿透隔离
    kubectl_cmd = [
        "kubectl", "exec", pod_name, "--", "bash", "-c",
        f"source /opt/ros/humble/setup.bash && export ROS_LOCALHOST_ONLY=1 && {ros_cmd}"
    ]
    
    print(f">> 正在转发至 Pod: {pod_name} (ID: {drone_id})")
    try:
        subprocess.run(kubectl_cmd, check=True)
    except subprocess.CalledProcessError as e:
        print(f"执行失败，请检查 Pod {pod_name} 是否存在或状态正常。")

def main():
    print("=== UAV Swarm Python 控制终端 ===")
    print("输入格式: [ID] [指令/坐标] (例如: '1 tkf' 或 '1 20,30,10')")
    print("输入 'exit' 退出")

    while True:
        try:
            user_input = input("\n指令 > ").strip()
            if user_input.lower() == 'exit':
                break
            
            parts = user_input.split()
            if len(parts) < 2:
                print("格式错误！请确保输入了 ID 和 指令。")
                continue

            drone_id = int(parts[0])
            action = parts[1]

            if action == "tkf":
                # 1. 处理起飞指令
                ros_cmd = (
                    f"ros2 topic pub --once /drone_{drone_id}/takeoff_land "
                    f"quadrotor_msgs/msg/TakeoffLand '{{takeoff_land_cmd: 1}}'"
                )
                run_in_pod(drone_id, ros_cmd)

            elif "," in action:
                # 2. 处理坐标指令 (x,y,z)
                try:
                    coords = action.split(",")
                    if len(coords) != 3:
                        raise ValueError
                    x, y, z = coords
                    
                    topic_name = f"/drone_{drone_id}/planning/pos_cmd"
                    # 构建 PointStamped 消息
                    ros_cmd = (
                        f"ros2 topic pub --once {topic_name} geometry_msgs/msg/PointStamped "
                        f"'{{header: {{stamp: {{sec: 0, nanosec: 0}}, frame_id: \"world\"}}, "
                        f"point: {{x: {x}, y: {y}, z: {z}}}}}'"
                    )
                    run_in_pod(drone_id, ros_cmd)
                except ValueError:
                    print("坐标格式错误！请使用 x,y,z 格式（如 20,30,10）。")
            
            else:
                print(f"未知指令类型: {action}")

        except ValueError:
            print("ID 必须是整数。")
        except KeyboardInterrupt:
            break

if __name__ == "__main__":
    main()