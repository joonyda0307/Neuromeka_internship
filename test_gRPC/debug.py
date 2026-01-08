# import grpc
# from concurrent import futures
# import time
# import threading
# from collections import deque
# from pcan_handler import PCANHandler, ServoStatus, ControlMode
# from read_gesture import GestureManager
# import hand_control_pb2
# import hand_control_pb2_grpc

# class ServerState:
#     """서버 상태 정의"""
#     MODE_SELECT_IDLE = 0
#     MOTION_MODE_INIT = 1
#     INDIVIDUAL_MODE_INIT = 2
#     LEARN_MODE_INIT = 3
#     MOTION_READY = 4
#     MOTION_COMPLETE = 5
#     INDIVIDUAL_MOVING = 6
#     LEARN_MOTION = 7
#     MOTION_SAVED = 8

# class HandControlServicer(hand_control_pb2_grpc.HandControlServiceServicer):
#     def __init__(self):
#         self.pcan = None
#         self.control_mode = ControlMode.POSITION
#         self.servo_status = ServoStatus.OFF
        
#         # Gesture Manager
#         self.gm = GestureManager('gestures.json')
#         self.gesture_list = list(self.gm.gestures.keys())
        
#         # LPF 파라미터
#         self.alpha = 0.05
#         self.threshold = 50.0
#         self.sampling_freq = 50
        
#         # 상태 변수
#         self.current_state = ServerState.MODE_SELECT_IDLE
#         self.filtered_positions = {id: [0.0, 0.0, 0.0, 0.0] for id in range(2, 6)}
#         self.target_positions = {id: [0, 0, 0, 0] for id in range(2, 6)}
#         self.current_positions = {id: [0, 0, 0, 0] for id in range(2, 6)}
#         self.converged = False
        
#         # 모션/학습 관련 임시 저장
#         self.selected_motion = None
#         self.temp_motion_name = None
#         self.temp_ready_pose = None
#         self.temp_action_pose = None
        
#         # 제어 루프 스레드
#         self.control_running = False
#         self.control_thread = None
#         self.user_input_buffer = deque(maxlen=1)
#         self.lock = threading.Lock()
#         self.emergency_stop = False
        
#     def get_state_description(self):
#         """현재 상태에 따른 안내 메시지 반환"""
#         descriptions = {
#             ServerState.MODE_SELECT_IDLE: 
#                 "모드 입력 대기 상태. 핸드 포지션을 초기 자세로 세팅함.\n"
#                 "사용 가능한 명령:\n"
#                 "  • 'motion' : Motion Mode\n"
#                 "  • 'individual' : Individual Mode\n"
#                 "  • 'learn' : Learn Mode\n"
#                 "  • 'exit' : 종료",
            
#             ServerState.MOTION_MODE_INIT:
#                 "핸드모듈 모드 설정을 Position 모드로 셋팅.\n"
#                 "저장되어 있는 모션을 클라이언트의 모션 입력에 따라 수행 모션 준비자세로 진입.\n"
#                 f"사용 가능한 모션: {'\n'.join(self.gesture_list)}\n"
#                 "모션 이름을 입력하거나 'exit'로 메인 메뉴로 복귀.",
            
#             ServerState.INDIVIDUAL_MODE_INIT:
#                 "핸드모듈 모드 설정을 Position 모드로 셋팅.\n"
#                 "조작하고자 하는 손가락의 ID 와 각도 입력받음.\n"
#                 "입력 형식: 'finger_id,angle1,angle2,angle3,angle4'\n"
#                 "예시: '2,1000,1500,2000,2500'\n"
#                 "'exit'로 메인 메뉴로 복귀.",
            
#             ServerState.LEARN_MODE_INIT:
#                 "핸드모듈 모드 설정을 Voltage 모드로 셋팅.\n"
#                 "저장하고자 하는 모션 이름 입력받고 준비자세 셋팅 후 저장.\n"
#                 "새 모션 이름을 입력하세요. (예: 'MyGrasp')\n"
#                 "'exit'로 메인 메뉴로 복귀.",
            
#             ServerState.MOTION_READY:
#                 "클라이언트가 입력한 모션의 준비자세로 셋팅.\n"
#                 "'enter'를 입력하면 동작 시작.\n"
#                 "'exit'로 Motion Mode Init으로 복귀.",
            
#             ServerState.MOTION_COMPLETE:
#                 f"준비동작에서 Action을 수행함. 수행 판단이 마친 상태이다.\n"
#                 "동일 동작을 다시 수행할지, 새로운 동작을 선택할지, 모드 선택으로 돌아갈지 선택한다.\n"
#                 "  • 'repeat' : 같은 모션 반복 (Ready로)\n"
#                 "  • 'select' : 다른 모션 선택 (Motion Mode Init으로)\n"
#                 "  • 'exit' : 메인 메뉴로",
            
#             ServerState.INDIVIDUAL_MOVING:
#                 "개별 손가락 각도 입력에 대한 동작 수행이 완료된 상태이다.\n"
#                 "다른 손가락을 선택하여 반복할지, 모드 선택으로 돌아갈지 선택한다.\n"
#                 "  • 'repeat' : 다른 손가락 제어 (Individual Init으로)\n"
#                 "  • 'exit' : 메인 메뉴로",
            
#             ServerState.LEARN_MOTION:
#                 "준비자세 셋팅 이후 동작 자세로 셋팅하여 저장.\n"
#                 "Action 자세로 손을 이동시킨 후 'enter'를 입력하세요.\n"
#                 "'exit'로 저장 취소.",
            
#             ServerState.MOTION_SAVED:
#                 "새로운 모션에 대한 저장이 완료된 상태.\n"
#                 "다른 모션을 학습할지, 모드 선택으로 돌아갈지 선택한다.\n"
#                 "  • 'repeat' : 다른 모션 학습 (Learn Mode Init으로)\n"
#                 "  • 'exit' : 메인 메뉴로"
#         }
#         return descriptions.get(self.current_state, "알 수 없는 상태")
    
#     def initialize_pcan(self):
#         """PCAN 초기화"""
#         try:
#             self.pcan = PCANHandler()
#             if not self.pcan.is_connected():
#                 raise Exception("Failed to connect to PCAN")
            
#             # 초기 상태: 서보 OFF, Position 모드
#             self.pcan.set_hand_status(ServoStatus.OFF, ControlMode.POSITION)
#             time.sleep(0.5)
            
#             print("✓ PCAN initialized successfully \n")
#             return True
            
#         except Exception as e:
#             print(f"✗ PCAN initialization failed: {e}\n")
#             return False
    
#     def clear_receive_buffer(self):
#         """수신 버퍼 클리어"""
#         if self.pcan:
#             while self.pcan.receive_frame(timeout=0.01):
#                 pass
    
#     def change_control_mode(self, new_control_mode, new_servo_status):
#         """안전한 모드 전환"""
#         try:
#             print(f"\n⚙ Mode change: → Servo={new_servo_status.name}, Mode={new_control_mode.name}")
            
#             # Step 1: 서보 OFF
#             self.pcan.set_hand_status(ServoStatus.OFF, self.control_mode)
#             time.sleep(0.1)

#             # Step 2: 모든 입력 버퍼를 0으로
#             zero_positions = [0, 0, 0, 0]
#             for can_id in range(2, 6):
#                 self.pcan.set_target_values(can_id, zero_positions)
#             time.sleep(0.1)
            
#             # Step 3: 모드 변경
#             self.control_mode = new_control_mode
#             self.pcan.set_hand_status(ServoStatus.OFF, new_control_mode)
#             time.sleep(0.1)
            
#             # Step 4: 서보 ON (요청 시)
#             if new_servo_status == ServoStatus.ON:
#                 self.pcan.set_hand_status(ServoStatus.ON, new_control_mode)
#                 self.servo_status = ServoStatus.ON
#                 time.sleep(0.1)
                
#                 # Step 5: 수신 버퍼 클리어
#                 self.clear_receive_buffer()
#             else:
#                 self.servo_status = ServoStatus.OFF
            
#             print(f"✓ Mode changed: Servo={self.servo_status.name}, Mode={self.control_mode.name}\n")
            
#         except Exception as e:
#             print(f"✗ Mode change failed: {e}")
#             raise
    
#     def apply_lpf(self):
#         """Low-Pass Filter 적용"""
#         max_error = 0
#         with self.lock:
#             for can_id in range(2, 6):
#                 for i in range(4):
#                     self.filtered_positions[can_id][i] = (
#                         self.alpha * self.target_positions[can_id][i] +
#                         (1 - self.alpha) * self.filtered_positions[can_id][i]
#                     )
#                     error = abs(self.target_positions[can_id][i] - 
#                               self.filtered_positions[can_id][i])
#                     max_error += error
            
#             self.converged = (max_error < self.threshold)
        
#         return max_error
    
#     def read_feedback(self, can_id):
#         """피드백 읽기 (set_target_values 호출 후)"""
#         response = self.pcan.receive_frame(timeout=0.01)
#         if response and 'positions' in response:
#             finger_name = {
#                 2: "Thumb",
#                 3: "Index",
#                 4: "Middle",
#                 5: "Ring/Little"
#             }[can_id]
#             print(f"\n{finger_name} (CAN ID {can_id}):")
#             for i, pos in enumerate(response['positions']):
#                 print(f"  Joint {i+1}: {pos}")
#         else:
#             print(f"\nNo response received for CAN ID {can_id}")
    
#     def time_idling(self, t_start):
#         time_during = (time.perf_counter() - t_start)
#         if time_during > 1/self.sampling_freq:
#             return
#         else:
#             dt = 1/self.sampling_freq - time_during
#             time.sleep(max(0, dt))

#     def control_loop(self):
#         """50Hz 제어 루프 - State에 따라 동작"""
#         print("▶ Control loop started (50Hz)")
#         loop_count = 0
        
#         while self.control_running and not self.emergency_stop:
#             t_start = time.perf_counter()
            
#             try:
#                 # 1. 사용자 입력 처리 (State 전환)
#                 if len(self.user_input_buffer) > 0:
#                     user_input = self.user_input_buffer.popleft()
#                     self.process_user_input(user_input)
                
#                 # 2. 현재 State에 따른 동작 수행
#                 self.execute_current_state()
                
#                 # 3. LPF 적용
#                 max_error = self.apply_lpf()
                
#                 # 4. 목표값 전송 (서보 ON 상태일 때만)
#                 if self.servo_status == ServoStatus.ON:
#                     with self.lock:
#                         for can_id in range(2, 6):
#                             if self.control_mode == ControlMode.POSITION:
#                                 cmd_values = [int(p) for p in self.filtered_positions[can_id]]
#                                 self.pcan.set_target_values(can_id, cmd_values)
#                                 time.sleep(0.01)
                            
#                             elif self.control_mode == ControlMode.VOLTAGE:
#                                 self.pcan.set_target_values(can_id, [0, 0, 0, 0])
#                                 time.sleep(0.01)

#                             self.read_feedback(can_id)
                
#                 # 디버그 출력 (1초마다)
#                 loop_count += 1
#                 if loop_count % 50 == 0:
#                     state_name = self.get_state_name(self.current_state)
#                     print(f"[Control] State: {state_name}, Error: {max_error:.1f}, Converged: {self.converged}")
                
#             except Exception as e:
#                 print(f"✗ Control loop error: {e}")
#                 self.emergency_stop = True
#                 break
            
#             # 6. 50Hz 타이밍 유지
#             self.time_idling(t_start)
        
#         print("■ Control loop stopped")
    
#     def get_state_name(self, state):
#         """상태 번호를 이름으로 변환"""
#         state_names = {
#             0: "MODE_SELECT_IDLE",
#             1: "MOTION_MODE_INIT",
#             2: "INDIVIDUAL_MODE_INIT",
#             3: "LEARN_MODE_INIT",
#             4: "MOTION_READY",
#             5: "MOTION_COMPLETE",
#             6: "INDIVIDUAL_MOVING",
#             7: "LEARN_MOTION",
#             8: "MOTION_SAVED"
#         }
#         return state_names.get(state, "UNKNOWN")
    
#     def execute_current_state(self):
#         """현재 State에 따른 동작 실행"""
#         # MODE_SELECT_IDLE: Initial 자세 유지
#         if self.current_state == ServerState.MODE_SELECT_IDLE:
#             with self.lock:
#                 self.target_positions = self.gm.gestures['Initial']['set']
        
#         # MOTION_MODE_INIT: 선택된 모션의 Ready 자세로 이동
#         elif self.current_state == ServerState.MOTION_MODE_INIT:
#             if self.selected_motion and self.selected_motion in self.gm.gestures:
#                 gesture = self.gm.gestures[self.selected_motion]
#                 if 'ready' in gesture:
#                     with self.lock:
#                         self.target_positions = gesture['ready']
                    
#                     # 수렴하면 READY 상태로 전환
#                     if self.converged:
#                         self.current_state = ServerState.MOTION_READY
#                         print(f"→ State: MOTION_READY ('{self.selected_motion}' ready pose reached)")
        
#         # MOTION_READY: Enter 대기 (목표 위치 유지)
#         elif self.current_state == ServerState.MOTION_READY:
#             if 'set' in gesture:
#                 with self.lock:
#                     self.target_positions = gesture['set']
                    
#                     # 수렴하면 Complete 상태로 전환
#                     if self.converged:
#                         self.current_state = ServerState.MOTION_COMPLETE
#                         print(f"→ State: MOTION_COMPLETE ('{self.selected_motion}' reached)")
        
#         # MOTION_COMPLETE: Repeat/Select/Exit 대기
#         elif self.current_state == ServerState.MOTION_COMPLETE:
#             pass  # 사용자 입력 대기
        
#         # INDIVIDUAL_MODE_INIT: Initial 자세 유지
#         elif self.current_state == ServerState.INDIVIDUAL_MODE_INIT:
#             with self.lock:
#                 self.target_positions = self.gm.gestures['Initial']['set']
        
#         # INDIVIDUAL_MOVING: 입력받은 손가락 위치 유지
#         elif self.current_state == ServerState.INDIVIDUAL_MOVING:
#             pass  # 위치 유지
        
#         # LEARN_MODE_INIT: Voltage 모드, 0 입력
#         elif self.current_state == ServerState.LEARN_MODE_INIT:
#             with self.lock:
#                 self.target_positions = {id: [0, 0, 0, 0] for id in range(2, 6)}
        
#         # LEARN_MOTION: Voltage 모드에서 피드백만 읽기
#         elif self.current_state == ServerState.LEARN_MOTION:
#             with self.lock:
#                 self.target_positions = {id: [0, 0, 0, 0] for id in range(2, 6)}
        
#         # MOTION_SAVED: 저장 완료 후 대기
#         elif self.current_state == ServerState.MOTION_SAVED:
#             pass
    
#     def process_user_input(self, user_input):
#         """사용자 입력에 따른 State 전환"""
#         action = user_input.action.lower().strip()
#         params = user_input.parameters
        
#         print(f"\n[User Input] Action: '{action}', Params: {dict(params)}, State: {self.get_state_name(self.current_state)}")
        
#         # === MODE_SELECT_IDLE ===
#         if self.current_state == ServerState.MODE_SELECT_IDLE:
#             if action == 'motion':
#                 self.change_control_mode(ControlMode.POSITION, ServoStatus.ON)
#                 self.current_state = ServerState.MOTION_MODE_INIT
#                 print("→ State: MOTION_MODE_INIT")
            
#             elif action == 'individual':
#                 self.change_control_mode(ControlMode.POSITION, ServoStatus.ON)
#                 self.current_state = ServerState.INDIVIDUAL_MODE_INIT
#                 print("→ State: INDIVIDUAL_MODE_INIT")
            
#             elif action == 'learn':
#                 self.change_control_mode(ControlMode.VOLTAGE, ServoStatus.OFF)
#                 self.current_state = ServerState.LEARN_MODE_INIT
#                 print("→ State: LEARN_MODE_INIT")
        
#         # === MOTION_MODE_INIT ===
#         elif self.current_state == ServerState.MOTION_MODE_INIT:
#             if action == 'exit':
#                 self.current_state = ServerState.MODE_SELECT_IDLE
#                 print("→ State: MODE_SELECT_IDLE")
            
#             # 모션 이름이 gesture_list에 있는지 확인
#             elif action in [g.lower() for g in self.gesture_list]:
#                 # 대소문자 무시하고 실제 이름 찾기
#                 for gesture_name in self.gesture_list:
#                     if gesture_name.lower() == action:
#                         self.selected_motion = gesture_name
#                         print(f"Motion '{gesture_name}' selected")
#                         # execute_current_state에서 Ready로 이동 시작
#                         break
#             else:
#                 print(f"⚠ Unknown motion: '{action}' (Available: {self.gesture_list})")
        
#         # === MOTION_READY ===
#         elif self.current_state == ServerState.MOTION_READY:
#             if action == 'enter':
#                 # Action 자세로 이동
#                 gesture = self.gm.gestures[self.selected_motion]
#                 with self.lock:
#                     self.target_positions = gesture['set']
#                     self.filtered_positions = {id: [float(p) for p in pos] 
#                                              for id, pos in gesture['set'].items()}
#                 print(f"Executing '{self.selected_motion}' action...")
                
#                 # 별도 스레드에서 수렴 체크 후 COMPLETE로 전환
#                 threading.Thread(target=self.wait_for_convergence_and_complete, daemon=True).start()
            
#             elif action == 'exit':
#                 self.current_state = ServerState.MOTION_MODE_INIT
#                 self.selected_motion = None
#                 print("→ State: MOTION_MODE_INIT")
        
#         # === MOTION_COMPLETE ===
#         elif self.current_state == ServerState.MOTION_COMPLETE:
#             if action == 'repeat':
#                 self.current_state = ServerState.MOTION_READY
#                 gesture = self.gm.gestures[self.selected_motion]
#                 if 'ready' in gesture:
#                     with self.lock:
#                         self.target_positions = gesture['ready']
#                 print("→ State: MOTION_READY (repeat)")
            
#             elif action == 'select':
#                 self.selected_motion = None
#                 self.current_state = ServerState.MOTION_MODE_INIT
#                 print("→ State: MOTION_MODE_INIT")
            
#             elif action == 'exit':
#                 self.selected_motion = None
#                 self.current_state = ServerState.MODE_SELECT_IDLE
#                 print("→ State: MODE_SELECT_IDLE")
        
#         # === INDIVIDUAL_MODE_INIT ===
#         elif self.current_state == ServerState.INDIVIDUAL_MODE_INIT:
#             if action == 'exit':
#                 self.current_state = ServerState.MODE_SELECT_IDLE
#                 print("→ State: MODE_SELECT_IDLE")
            
#             elif 'finger_id' in params and 'angles' in params:
#                 try:
#                     finger_id = int(params['finger_id'])
#                     angles = [int(x) for x in params['angles'].split(',')]
                    
#                     if 2 <= finger_id <= 5 and len(angles) == 4:
#                         with self.lock:
#                             self.target_positions[finger_id] = angles
#                             self.filtered_positions[finger_id] = [float(a) for a in angles]
                        
#                         self.current_state = ServerState.INDIVIDUAL_MOVING
#                         print(f"→ State: INDIVIDUAL_MOVING (Finger {finger_id}: {angles})")
#                 except Exception as e:
#                     print(f"Invalid finger input: {e}")
        
#         # === INDIVIDUAL_MOVING ===
#         elif self.current_state == ServerState.INDIVIDUAL_MOVING:
#             if action == 'repeat':
#                 self.current_state = ServerState.INDIVIDUAL_MODE_INIT
#                 print("→ State: INDIVIDUAL_MODE_INIT")
            
#             elif action == 'exit':
#                 self.current_state = ServerState.MODE_SELECT_IDLE
#                 print("→ State: MODE_SELECT_IDLE")
        
#         # === LEARN_MODE_INIT ===
#         elif self.current_state == ServerState.LEARN_MODE_INIT:
#             if action == 'exit':
#                 self.current_state = ServerState.MODE_SELECT_IDLE
#                 self.change_control_mode(ControlMode.POSITION, ServoStatus.ON)
#                 print("→ State: MODE_SELECT_IDLE")
            
#             elif 'motion_name' in params:
#                 self.temp_motion_name = params['motion_name']
#                 # Ready 자세 저장
#                 with self.lock:
#                     self.temp_ready_pose = self.current_positions.copy()
                
#                 self.current_state = ServerState.LEARN_MOTION
#                 print(f"Ready pose saved for '{self.temp_motion_name}'")
#                 print("→ State: LEARN_MOTION")
        
#         # === LEARN_MOTION ===
#         elif self.current_state == ServerState.LEARN_MOTION:
#             if action == 'enter':
#                 # Action 자세 저장
#                 with self.lock:
#                     self.temp_action_pose = self.current_positions.copy()
                
#                 # Gesture 저장
#                 self.gm.add_gesture(
#                     self.temp_motion_name,
#                     self.temp_action_pose,
#                     self.temp_ready_pose
#                 )
#                 self.gesture_list = list(self.gm.gestures.keys())
                
#                 print(f"✓ Motion '{self.temp_motion_name}' saved!")
#                 self.current_state = ServerState.MOTION_SAVED
#                 print("→ State: MOTION_SAVED")
            
#             elif action == 'exit':
#                 self.temp_motion_name = None
#                 self.temp_ready_pose = None
#                 self.current_state = ServerState.LEARN_MODE_INIT
#                 print("→ State: LEARN_MODE_INIT (cancelled)")
        
#         # === MOTION_SAVED ===
#         elif self.current_state == ServerState.MOTION_SAVED:
#             if action == 'repeat':
#                 self.temp_motion_name = None
#                 self.temp_ready_pose = None
#                 self.temp_action_pose = None
#                 self.current_state = ServerState.LEARN_MODE_INIT
#                 print("→ State: LEARN_MODE_INIT")
            
#             elif action == 'exit':
#                 self.temp_motion_name = None
#                 self.temp_ready_pose = None
#                 self.temp_action_pose = None
#                 self.change_control_mode(ControlMode.POSITION, ServoStatus.ON)
#                 self.current_state = ServerState.MODE_SELECT_IDLE
#                 print("→ State: MODE_SELECT_IDLE")
    
#     def wait_for_convergence_and_complete(self):
#         """수렴 대기 후 COMPLETE 상태로 전환"""
#         while not self.converged and not self.emergency_stop:
#             time.sleep(0.1)
        
#         if not self.emergency_stop:
#             self.current_state = ServerState.MOTION_COMPLETE
#             print(f"✓ Motion '{self.selected_motion}' completed")
#             print("→ State: MOTION_COMPLETE")
    
#     def start_control_loop(self):
#         """제어 루프 시작"""
#         if not self.control_running:
#             self.control_running = True
#             self.emergency_stop = False
#             self.control_thread = threading.Thread(target=self.control_loop, daemon=True)
#             self.control_thread.start()
    
#     def stop_control_loop(self):
#         """제어 루프 중지"""
#         print("Stopping control loop...")
#         self.control_running = False
#         if self.control_thread and self.control_thread.is_alive():
#             self.control_thread.join(timeout=2.0)
    
#     def ControlStream(self, request_iterator, context):
#         """GRPC 양방향 스트리밍"""
#         print("\n" + "="*50)
#         print("🤝 New client connected")
#         print("="*50)
        
#         try:
#             # 1. PCAN 초기화
#             if not self.initialize_pcan():
#                 response = hand_control_pb2.ServerResponse(
#                     current_state=self.current_state,
#                     error_message="PCAN initialization failed",
#                     emergency_stop=True
#                 )
#                 yield response
#                 return
            
#             # 2. 제어 루프 시작
#             self.start_control_loop()
            
#             # 3. 초기 상태 전송
#             with self.lock:
#                 response = hand_control_pb2.ServerResponse(
#                     current_state=self.current_state,
#                     display_message=self.get_state_description(),
#                     waiting_for_input=True,
#                     converged=self.converged,
#                     error_message="",
#                     emergency_stop=False
#                 )
#                 for can_id, positions in self.current_positions.items():
#                     motor_pos = response.current_positions[can_id]
#                     motor_pos.positions.extend(positions)
#             yield response
            
#             # 4. 사용자 입력 수신 및 피드백 전송
#             for request in request_iterator:
#                 # 사용자 입력을 버퍼에 추가
#                 self.user_input_buffer.append(request)
                
#                 # 입력 처리 대기 (State 전환 시간 확보)
#                 time.sleep(0.1)
                
#                 # 현재 상태 피드백
#                 with self.lock:
#                     response = hand_control_pb2.ServerResponse(
#                         current_state=self.current_state,
#                         display_message=self.get_state_description(),
#                         waiting_for_input=True,
#                         converged=self.converged,
#                         error_message="",
#                         emergency_stop=self.emergency_stop
#                     )
                    
#                     for can_id, positions in self.current_positions.items():
#                         motor_pos = response.current_positions[can_id]
#                         motor_pos.positions.extend(positions)
                
#                 yield response
                
#                 if self.emergency_stop:
#                     print("🚨 Emergency stop!")
#                     break
                
#         except Exception as e:
#             print(f"✗ Stream error: {e}")
#             response = hand_control_pb2.ServerResponse(
#                 error_message=str(e),
#                 emergency_stop=True
#             )
#             yield response
        
#         finally:
#             print("\n👋 Client disconnected - Cleaning up...")
#             self.stop_control_loop()
            
#             if self.pcan:
#                 try:
#                     self.pcan.set_hand_status(ServoStatus.OFF, ControlMode.POSITION)
#                     for can_id in range(2, 6):
#                         self.pcan.set_target_values(can_id, [0, 0, 0, 0])
#                     print("✓ Cleanup complete")
#                 except Exception as e:
#                     print(f"✗ Cleanup error: {e}")


# def serve(port=50051):
#     """GRPC 서버 실행"""
#     server = grpc.server(futures.ThreadPoolExecutor(max_workers=10))
#     hand_control_pb2_grpc.add_HandControlServiceServicer_to_server(
#         HandControlServicer(), server
#     )
#     server.add_insecure_port(f'[::]:{port}')
#     server.start()
    
#     print("\n" + "="*60)
#     print(f"{'🤖 Hand Control Server (State Machine)':^60}")
#     print("="*60)
#     print(f"  Port: {port}")
#     print(f"  Control Frequency: 50Hz")
#     print("="*60 + "\n")
    
#     try:
#         server.wait_for_termination()
#     except KeyboardInterrupt:
#         print("\n🛑 Server stopped")
#         server.stop(grace=2)

# if __name__ == '__main__':
#     serve()


# # ===================================================================================

# import grpc
# import hand_control_pb2
# import hand_control_pb2_grpc

# class HandControlClient:
#     def __init__(self, server_address='localhost:50051'):
#         self.server_address = server_address
#         self.channel = grpc.insecure_channel(server_address)
#         self.stub = hand_control_pb2_grpc.HandControlServiceStub(self.channel)
#         print(f"✓ Connected to server at {server_address}")
    
#     def request_generator(self):
#         """단순히 입력받은 모든 것을 서버로 전송"""
#         while True:
#             user_raw_input = input("\n입력> ").strip()
            
#             if not user_raw_input:
#                 continue
            
#             if user_raw_input.lower() == 'quit':
#                 print("클라이언트 종료 중...")
#                 break

#             # 1. 콤마(,)가 포함된 개별 제어 입력(Individual Mode) 처리
#             params = {}
#             action = user_raw_input
            
#             if ',' in user_raw_input:
#                 parts = user_raw_input.split(',')
#                 if len(parts) == 5:  # finger_id, a1, a2, a3, a4
#                     params['finger_id'] = parts[0]
#                     params['angles'] = ','.join(parts[1:])
#                     action = 'individual_input' # 서버의 process_user_input과 매칭

#             # 2. 그 외 모든 입력(motion, learn, 모션이름 등)은 
#             # 서버가 현재 상태에 맞춰 알아서 처리하도록 action에 담아 전송
#             yield hand_control_pb2.UserInput(
#                 action=action,
#                 parameters=params
#             )

#     def run(self):
#         print("\n" + "="*60)
#         print(f"{'Universal Hand Control Client':^60}")
#         print("="*60)
#         print("안내에 따라 입력하세요.")
        
#         try:
#             # 서버 응답 스트림 처리
#             for response in self.stub.ControlStream(self.request_generator()):
#                 # 서버가 보내주는 상태 메시지를 그대로 출력
#                 print("\n" + "="*70)
#                 # 상태 이름도 서버가 주는 번호를 이름으로 바꿔서 출력 가능
#                 print(f"[ 서버 응답 - 상태코드: {response.current_state} ]")
#                 print("="*70)
                
#                 # 서버가 "무엇을 입력하라"고 보낸 메시지 출력
#                 print(response.display_message)
                
#                 if response.converged:
#                     print("✓ 목표 위치 도달 (Converged)")
                
#                 if response.error_message:
#                     print(f"⚠ 에러: {response.error_message}")
                
#                 if response.emergency_stop:
#                     print("🚨 비상 정지 발생!")
#                     break
#                 print("-" * 70)
        
#         except grpc.RpcError as e:
#             print(f"\n✗ 연결 오류: {e.details()}")
#         finally:
#             self.channel.close()

# if __name__ == '__main__':
#     client = HandControlClient()
#     client.run()

import grpc
from concurrent import futures
import time
import threading
import queue
from collections import deque
from pcan_handler import PCANHandler, ServoStatus, ControlMode
from read_gesture import GestureManager
import hand_control_pb2
import hand_control_pb2_grpc



class ServerState:
    """서버 상태 정의 (Motion Mode만)"""
    IDLE = 0           # 대기 (Initial 자세)
    READY = 1          # Ready 자세로 이동 중
    ACTION = 2         # Action 자세로 이동 중
    COMPLETED = 3      # 동작 완료

class HandControlServicer(hand_control_pb2_grpc.HandControlServiceServicer):
    def __init__(self):
        self.pcan = None
        
        # Gesture Manager
        self.gm = GestureManager('gestures.json')
        self.gesture_list = list(self.gm.gestures.keys())
        
        # LPF 파라미터
        self.alpha = 0.1
        self.threshold = 3000.0
        self.sampling_freq = 100
        
        # 상태 변수
        self.current_state = ServerState.IDLE
        self.selected_motion = None
        
        # 위치 데이터
        self.filtered_positions = {id: [0.0, 0.0, 0.0, 0.0] for id in range(2, 6)}
        self.target_positions = {id: [0, 0, 0, 0] for id in range(2, 6)}
        self.current_positions = {id: [0, 0, 0, 0] for id in range(2, 6)}
        self.converged = False
        
        # 제어 루프
        self.control_running = False
        self.control_thread = None
        self.user_input_buffer = deque(maxlen=1)
        self.lock = threading.Lock()
        
    def get_state_description(self):
        """현재 상태 안내 메시지"""
        if self.current_state == ServerState.IDLE:
            return (
                "[ IDLE 상태 ]\n"
                f"사용 가능한 모션: {', '.join(self.gesture_list)}\n"
                "모션 이름을 입력하세요."
            )
        elif self.current_state == ServerState.READY:
            return (
                "[ READY 상태 ]\n"
                "  • 'A'(action) : 선택 모션 동작\n"
                "  • 'E'(exit) : IDLE로 복귀"
            )
        # elif self.current_state == ServerState.ACTION:
        #     return (
        #         f"[ ACTION 상태 ]"
        #     )
        elif self.current_state == ServerState.COMPLETED:
            return (
                f"[ COMPLETED 상태 ]\n"
                f"'{self.selected_motion}' 완료!\n"
                "  • 'R'(repeat) : 같은 모션 반복\n"
                "  • 'E'(exit) : IDLE로 복귀"
            )
        return "Unknown State"
    
    def initialize_pcan(self):
        """PCAN 초기화"""
        try:
            self.pcan = PCANHandler()
            if not self.pcan.is_connected():
                raise Exception("Failed to connect to PCAN")
            
            # Position 모드, 서보 ON
            self.pcan.set_hand_status(ServoStatus.ON, ControlMode.POSITION)
            time.sleep(2)
            
            # 수신 버퍼 클리어
            while self.pcan.receive_frame(timeout=0.01):
                pass
            
            print("✓ PCAN initialized (Position Mode, Servo ON)\n")
            return True
            
        except Exception as e:
            print(f"✗ PCAN initialization failed: {e}\n")
            return False
    
    def apply_lpf(self):
        """Low-Pass Filter 적용"""
        max_error = 0
        with self.lock:
            for can_id in range(2, 6):
                for i in range(4):
                    self.filtered_positions[can_id][i] = (
                        self.alpha * self.target_positions[can_id][i] +
                        (1 - self.alpha) * self.filtered_positions[can_id][i]
                    )
                    error = abs(self.target_positions[can_id][i] - 
                              self.current_positions[can_id][i])
                    max_error += error
            
            self.converged = (max_error < self.threshold)
        
        return max_error
    
    def read_feedback(self, can_id):
        """피드백 읽기"""
        feedback = self.pcan.receive_frame(timeout=0.001)

        if feedback and 'positions' in feedback:
            self.current_positions[can_id] = feedback['positions']
            # print(f"feedback = {self.current_positions[can_id]}")
        else:
            # 피드백 없으면 필터링된 값 사용
            print(f"No Feedback from Finger: {can_id}")
            self.current_positions[can_id] = [
                int(p) for p in self.filtered_positions[can_id]]
    
    def debug(self, max_error):
        self.loop_count += 1
        if self.loop_count % self.sampling_freq == 0:
            state_name = ["IDLE", "READY", "ACTION", "COMPLETED"][self.current_state]
            print(f"[{state_name}] Error: {max_error:.1f}, Converged: {self.converged}")
        

    def control_loop(self):
        """50Hz 제어 루프"""
        print("▶ Control loop started (50Hz)\n")
        self.loop_count = 0
        
        while self.control_running:
            t_start = time.perf_counter()
            
            try:
                # 현재 State 실행
                self.execute_current_state()
                # LPF 적용
                max_error = self.apply_lpf()

                # 목표값 전송
                with self.lock:
                    for can_id in range(2, 6):
                        cmd_values = [int(p) for p in self.filtered_positions[can_id]]
                        self.pcan.set_target_values(can_id, cmd_values)
                        # print(f"cmd = {cmd_values}")
                        time.sleep(0.001)
                        # 피드백 읽기
                        self.read_feedback(can_id)
                
                # 디버그 출력 (1초마다)
                self.debug(max_error)
                
            except Exception as e:
                print(f"✗ Control loop error: {e}")
                break
            
            # 6. 50Hz 타이밍 유지
            elapsed = time.perf_counter() - t_start
            sleep_time = max(0, (1.0 / self.sampling_freq) - elapsed)
            time.sleep(sleep_time)
            # print(f"time = {time.perf_counter()-t_start}")
        
        print("■ Control loop stopped")
        self.current_state = ServerState.IDLE

    

    def execute_current_state(self):

        # 1. IDLE State: Initial Position
        if self.current_state == ServerState.IDLE:
            with self.lock: self.target_positions = self.gm.gestures['Initial']['set']
        

        # 2. Ready State: Ready position and rest
        elif self.current_state == ServerState.READY:
            if self.selected_motion in self.gm.gestures:
                gesture = self.gm.gestures[self.selected_motion]

                if 'ready' in gesture:
                    with self.lock: self.target_positions = gesture['ready']

                else: pass


        elif self.current_state == ServerState.COMPLETED:
            gesture = self.gm.gestures[self.selected_motion]
            with self.lock:
                self.target_positions = gesture['set']

        # ACTION: Action 자세로 이동
        elif self.current_state == ServerState.ACTION:
            # 수렴하면 COMPLETED로 전환
            if self.converged:
                print(f"→ Action 완료!")
                self.current_state = ServerState.COMPLETED
    
    def process_user_input(self, user_input):
        action = user_input.action.lower().strip()
        
        # 1. IDLE State 
        if self.current_state == ServerState.IDLE:
            
            # Program Finish
            if action == 'q':
                print("프로그램 종료 'q' 수신.")
                self.control_running = False
                return

            # Update Input motion
            for gesture in self.gesture_list:
                if gesture.lower() == action:
                    self.selected_motion = gesture
                    self.current_state = ServerState.READY
                    break
            
        
        # 2. Ready State
        elif self.current_state == ServerState.READY:

            if action == 'a':
                if self.converged:
                    print(f"동작 승인: '{self.selected_motion}' Action 시작")
                    with self.lock:
                        self.current_state = ServerState.COMPLETED

                    
                    # gesture = self.gm.gestures[self.selected_motion]
                    # with self.lock:
                    #     self.current_state = ServerState.ACTION
                    #     self.target_positions = gesture['set']
                    
                else:
                    print("아직 Ready 자세에 도달하지 않았습니다.")

            if action == 'e':
                self.selected_motion = None
                self.current_state = ServerState.IDLE

        # === COMPLETED 상태 ===
        elif self.current_state == ServerState.COMPLETED:
            if action == 'r':
                self.current_state = ServerState.READY
            elif action == 'e':
                self.selected_motion = None
                self.current_state = ServerState.IDLE
            

    
    def start_control_loop(self):
        """제어 루프 시작"""
        if not self.control_running:
            self.control_running = True
            self.control_thread = threading.Thread(target=self.control_loop, daemon=True)
            self.control_thread.start()
    
    def stop_control_loop(self):
        """제어 루프 중지"""
        self.control_running = False
        if self.control_thread and self.control_thread.is_alive():
            self.control_thread.join(timeout=2.0)

    def ControlStream(self, request_iterator, context):
        print("="*50 + "\nClient connected\n" + "="*50)
        
        if not self.initialize_pcan():
            yield hand_control_pb2.ServerResponse(error_message="PCAN Fail", emergency_stop=True)
            return

        self.start_control_loop()
        
        # 1. 클라이언트 입력을 비동기로 받기 위한 스레드
        def receive_client_input():
            try:
                for request in request_iterator:
                    # self.user_input_buffer.append(request)
                    self.process_user_input(request) 
            except Exception: pass

        threading.Thread(target=receive_client_input, daemon=True).start()

        # 2. 상태 변화 감지 변수
        last_sent_state = None
        last_display_msg = ""
        last_converged_status = False

        try:
            while context.is_active():
                with self.lock:
                    current_st = self.current_state
                    current_msg = self.get_state_description()
                    current_conv = self.converged
                    
                    # [핵심] 상태가 변했거나, 메시지가 바뀌었거나, 수렴 여부가 달라졌을 때만 전송
                    should_send = (
                        current_st != last_sent_state or 
                        current_msg != last_display_msg or
                        current_conv != last_converged_status
                    )

                    if should_send:
                        response = hand_control_pb2.ServerResponse(
                            current_state=current_st,
                            display_message=current_msg,
                            converged=current_conv,
                            emergency_stop=False
                        )
                        # 위치 데이터 포함
                        for can_id, positions in self.current_positions.items():
                            response.current_positions[can_id].positions.extend(positions)
                        
                        yield response
                        
                        # 마지막 전송 상태 업데이트
                        last_sent_state = current_st
                        last_display_msg = current_msg
                        last_converged_status = current_conv
                
                # 서버 CPU 점유율을 낮추기 위해 짧은 휴식 (100Hz 감시)
                time.sleep(0.01)
                
        finally:
            self.stop_control_loop()
            print("Client disconnected")


def serve(port=50051):
    """GRPC 서버 실행"""
    server = grpc.server(futures.ThreadPoolExecutor(max_workers=10))
    hand_control_pb2_grpc.add_HandControlServiceServicer_to_server(
        HandControlServicer(), server
    )
    server.add_insecure_port(f'[::]:{port}')
    server.start()
    
    print("\n" + "="*60)
    print(f"{'Simple Motion Control Server':^60}")
    print("="*60)
    print(f"  Port: {port}")
    print(f"  Mode: Motion Only (Position Mode)")
    print("="*60 + "\n")
    
    try:
        server.wait_for_termination()
    except KeyboardInterrupt:
        print("\n\nServer stopped")
        server.stop(grace=2)

if __name__ == '__main__':
    serve()