# import math
# from dmcan import *
# import serial
# import time

# # 创建两个电机对象
# Motor1 = Motor(DM_Motor_Type.DM4310, 0x01, 0x99)
# Motor2 = Motor(DM_Motor_Type.DM4310, 0x05, 0x15)

# # 初始化串口通信
# serial_device = serial.Serial('COM3', 921600, timeout=0.5)

# # 创建电机控制对象
# MotorControl1 = MotorControl(serial_device)

# # 添加电机到控制对象
# MotorControl1.addMotor(Motor1)
# MotorControl1.addMotor(Motor2)

# # 切换电机控制模式
# if MotorControl1.switchControlMode(Motor1, Control_Type.POS_VEL):
#     print("切换到位置速度控制模式成功")
# if MotorControl1.switchControlMode(Motor2, Control_Type.VEL):
#     print("切换到速度控制模式成功")

# # 读取电机参数
# print("子版本号:", MotorControl1.read_motor_param(Motor1, DM_variable.sub_ver))
# print("减速比:", MotorControl1.read_motor_param(Motor1, DM_variable.Gr))

# # 读取Motor1参数
# print("最大位置:", MotorControl1.read_motor_param(Motor1, DM_variable.PMAX))
# print("主机ID:", MotorControl1.read_motor_param(Motor1, DM_variable.MST_ID))
# print("最大速度:", MotorControl1.read_motor_param(Motor1, DM_variable.VMAX))
# print("最大扭矩:", MotorControl1.read_motor_param(Motor1, DM_variable.TMAX))

# # 读取Motor2参数
# print("Motor2:")
# print("最大位置:", MotorControl1.read_motor_param(Motor2, DM_variable.PMAX))
# print("主机ID:", MotorControl1.read_motor_param(Motor2, DM_variable.MST_ID))
# print("最大速度:", MotorControl1.read_motor_param(Motor2, DM_variable.VMAX))
# print("最大扭矩:", MotorControl1.read_motor_param(Motor2, DM_variable.TMAX))

# # 保存电机参数
# MotorControl1.save_motor_param(Motor1)
# MotorControl1.save_motor_param(Motor2)

# # 使能电机
# MotorControl1.enable(Motor1)
# MotorControl1.enable(Motor2)

# # 控制循环
# i = 0
# while i < 10000:
#     q = math.sin(time.time())
#     i = i + 1

#     # 控制Motor1的位置和速度
#     MotorControl1.control_Pos_Vel(Motor1, q*8, 30)

#     # 控制Motor2的速度
#     MotorControl1.control_Vel(Motor2, 8*q)

#     time.sleep(0.001)

# # 关闭串口
# serial_device.close()


import math
from dmcan import *
import serial
import time

# 모터 객체 생성 (DM4310 타입, SlaveID=0x01, MasterID=0x99)
# Motor1 = Motor(DM_Motor_Type.DM4310, 0x017, 0x11)
# Motor2 = Motor(DM_Motor_Type.DM4310, 0x07, 0x11)


# 시리얼 포트 초기화 (포트명과 보드레이트는 환경에 맞게 수정)
serial_device = serial.Serial('COM5', 921600, timeout=0.5)

# 모터 제어 객체 생성         
MotorControl1 = MotorControl(serial_device)


m = Motor(DM_Motor_Type.DM4310_48V, 0x03, 0x11)
MotorControl1.addMotor(m)


MotorControl1.switchControlMode(m, Control_Type.MIT)
MotorControl1.enable(m)  # 가능하면 old 말고 최신 enable 사용

# 모터 추가
# MotorControl1.addMotor(Motor1)
# MotorControl1.addMotor(Motor2)

print("=== MIT 모드 테스트 시작 ===")

# MIT 모드로 전환 (필요시)
if MotorControl1.switchControlMode(m, Control_Type.MIT):
    print("MIT 모드 전환 성공")
else:
    print("MIT 모드 전환 실패 또는 이미 MIT 모드")



# 모터 활성화
print("모터 활성화 중...")
# MotorControl1.enable(Motor1)
# MotorControl1.enable_old(Motor1,Control_Type.MIT)
time.sleep(0.5)

# 제어 파라미터 설정
kp = 2.0      # 위치 게인
kd = 1.0       # 속도 게인
test_duration = 20  # 테스트 시간(초)

print(f"\n=== {test_duration}초간 MIT 제어 시작 ===")
print("Time(s) | 목표위치 | 현재위치 | 현재속도 | 현재토크")
print("-" * 60)

start_time = time.time()
loop_count = 0

try:
    while time.time() - start_time < test_duration:
        # 사인파 목표 위치 생성 (진폭: 2 라디안, 주기: 2초)
        q_desired = 0.0 #2.0 * math.sin(2 * math.pi * 0.5 * time.time())
        dq_desired = 0.0  # 목표 속도
        tau_desired = 0.0  # 목표 토크
        
        # MIT 제어 명령 전송
        MotorControl1.controlMIT(m, kp, kd, q_desired, dq_desired, tau_desired)
       
        MotorControl1.refresh_motor_status(m) 
        print("위치:", m.getPosition(), "속도:", m.getVelocity(), "토크:", m.getTorque()) 
        # 피드백 값 읽기 (controlMIT 내부에서 recv()가 호출됨)
        # current_pos = Motor1.getPosition()
        # current_vel = Motor1.getVelocity()
        # current_tau = Motor1.getTorque()
        
        # # 0.1초마다 출력
        # if loop_count % 100 == 0:
        #     elapsed = time.time() - start_time
        #     print(f"{elapsed:6.2f}  | {q_desired:8.3f} | {current_pos:8.3f} | "
        #           f"{current_vel:8.3f} | {current_tau:8.3f}")
        
        loop_count += 1
        time.sleep(0.001)  # 1ms 주기

except KeyboardInterrupt:
    print("\n사용자에 의해 중단됨")

finally:
    # 모터 비활성화
    print("\n모터 비활성화 중...")
    MotorControl1.disable(m)
    time.sleep(0.1)
    
    # 시리얼 포트 닫기
    serial_device.close()
    print("테스트 종료")