int32 id                # 任务ID
int32 area_type         # 1：点任务，2：区域任务
int32 uav_type          # 分辨率要求约束（0：无要求，1：旋翼，2：固定翼），反映的是分辨率需求
int32 load_type         # 载荷需求约束，0：无要求，1:光学侦察，2：光学红外
int32 temporal_type     # 优先级：1,2,3...
int32[] task_pre        # 前置任务ID列表
int32[] task_after      # 后置任务ID列表
float64[] pos           # 位置 [x, y, z],区域任务则为[x1,y1,z1,x2,y2,z2.......],东北天坐标系
float64 reward          # 基础收益
float64 duration        # 点目标：任务持续时间   区域目标：回访时长
float64 start_deadline  # 截止时间
