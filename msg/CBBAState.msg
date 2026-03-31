# 发送者的身份信息
int32 agent_id          # 无人机ID
float64 timestamp       # 发送时的本地时钟 (用于判断消息新鲜度)

# CBBA 算法核心一致性数据
# 对应 agent_class_CBBA.py 中的核心列表
int32 [] task_id_list      # 任务id列表
int32[] z_list          # 任务分配列表 (Assign List): 记录每个任务归谁管
float64[] y_list        # 任务收益列表 (Reward List): 记录每个任务的最高出价
float64[] s_list        # 时间戳列表 (Time Stamp List): 记录对其他邻居信息的更新时间
float64[] dt_list       # 任务执行时间列表