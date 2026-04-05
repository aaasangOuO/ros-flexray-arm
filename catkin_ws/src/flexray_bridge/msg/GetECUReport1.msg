Header header

uint8  gear                 # 档位（来自 EMT1，直接取报文字节）
float32 speed_kph           # 车速 km/h（来自 EMT1）
float32 steering_deg        # 方向盘/转向角 deg（来自 MFSW1，raw * 0.1）

float32 left_rpm            # 左电机转速 rpm（来自 EMT2，raw - 10000）
float32 right_rpm           # 右电机转速 rpm（来自 EMT2，raw - 10000）
float32 steer_degree_now    #转向强度
float64 steer_direction_now
float32 left_wheel_speed_mps    # 左主动轮线速度 m/s（来自 EMT3，raw*0.001 - 25）
float32 right_wheel_speed_mps   # 右主动轮线速度 m/s（来自 EMT3，raw*0.001 - 25）
float32 left_wheel_torque_nm    # 左主动轮扭矩 N·m（来自 EMT3）
float32 right_wheel_torque_nm   # 右主动轮扭矩 N·m（来自 EMT3）
