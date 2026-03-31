int32 id                # 任务ID
int32 type              # 1:侦察, 2:打击
int32[] task_pre        # 前置任务ID列表
int32[] task_after      # 后置任务ID列表
float64[] pos           # 位置 [x, y, z]
float64 reward          # 基础收益
float64 duration        # 执行时长
float64 start_deadline  # 截止时间

