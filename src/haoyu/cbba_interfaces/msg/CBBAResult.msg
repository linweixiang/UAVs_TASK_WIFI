# 发送者的身份信息
int32 agent_id          # 无人机ID
bool  is_converge       # 算法是否收敛
#任务分配结果
cbba_interfaces/CBBATaskBid[] task_bid_list
int32[] pi              # 按执行顺序排序的任务执行队列
