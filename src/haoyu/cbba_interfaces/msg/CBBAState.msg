# 发送者的身份信息
int32 agent_id          # 无人机ID
float64 timestamp       # 发送时的本地时钟 (用于判断消息新鲜度)
bool is_converged       # 当前结果是否收敛

cbba_interfaces/CBBATaskBid[] task_bid_list
cbba_interfaces/CBBATimeStamp[] uav_timestamp_list
