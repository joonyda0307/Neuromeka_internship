import grpc
from concurrent import futures
import time
import threading
import copy
from collections import deque
from pcan_handler import PCANHandler, ServoStatus, ControlMode
from read_gesture import GestureManager
import hand_control_pb2
import hand_control_pb2_grpc

class ServerState:
    MODE_SELECT         = 0           # 대기 (Initial 자세)

    MOTION_IDLE         = 1
    MOTION_READY        = 2         # Ready 자세로 이동 중
    MOTION_COMPLETED    = 3         # 동작 완료

    MANUAL_READY    = 4
    MANUAL_COMPLETE = 5


class HandControlServicer(hand_control_pb2_grpc.HandControlServiceServicer):
    def __init__(self):
        self.pcan = None
        
        # Gesture Manager
        self.gm = GestureManager('gestures.json')
        self.gesture_list = list(self.gm.gestures.keys())
        
        # 파라미터
        self.alpha = 0.03
        self.threshold = 1200.0
        self.sampling_freq = 100
        self.joint_limit = 7000

        # 상태 변수
        self.current_state = ServerState.MODE_SELECT
        self.selected_gesture = None
        
        #  변수 버퍼
        self.filtered_positions = {id: [0.0, 0.0, 0.0, 0.0] for id in range(2, 6)}
        self.target_positions = {id: [0, 0, 0, 0] for id in range(2, 6)}
        self.current_positions = {id: [0, 0, 0, 0] for id in range(2, 6)}
        self.converged = False

        self.target_voltage = {id: [0.0, 0.0, 0.0, 0.0] for id in range(2, 6)}
        self.filtered_voltage = {id: [0.0, 0.0, 0.0, 0.0] for id in range(2, 6)}
        
        
        # 제어 루프
        self.control_running = False
        self.control_thread = None
        self.user_input_buffer = deque(maxlen=1)
        self.lock = threading.Lock()
        
    def get_state_description(self):
        # Current State notice message
        if self.converged:

            if self.current_state == ServerState.MODE_SELECT:
                return (
                    "[ MODE SELECT ]\n"
                    "  • MOTION MODE [1] : Action Saved Motion\n"
                    "  • MANUAL MODE [2]: Set Individual finger by CMD value"
                )

            elif self.current_state == ServerState.MOTION_IDLE:
                motion_menu = ", ".join([f"{i+1}. {name}" for i, name in enumerate(self.gesture_list)])
                return (
                    "[ MOTION MODE ]\n"
                    f"사용 가능한 모션:\n{motion_menu}\n"
                    "모션 이름 또는 번호를 입력하세요."
                )
            
            elif self.current_state == ServerState.MOTION_READY:
                return (
                    "[ MOTION_READY ]\n"
                    "  • 'A'(action) : 선택 모션 동작\n"
                    "  • 'E'(exit) : Back to 'MODE SELECT' "
                )

            elif self.current_state == ServerState.MOTION_COMPLETED:
                return (
                    f"[ MOTION_COMPLETED ]\n"
                    f"'{self.selected_gesture}' 완료!\n"
                    "  • 'R'(repeat) : Repeat Same Motion\n"
                    "  • 'C'(Choice) : Select another Motion\n"
                    "  • 'E'(exit) : Back to 'MODE SELECT' "
                )
            
            elif self.current_state == ServerState.MANUAL_READY:
                return (
                    f"[ MANUAL_READY ]\n"
                    " Command structure: ' Finger ID, joint_1, joint_2, joint_3, joint_4 ' \n"
                    " Finger ID : [2~5] ,  joint : [-8100, 8100] \n"
                    "  • Command   : Set selected finger CMD value\n"
                    "  • 'E'(exit) : Back to 'MODE SELECT' "
                ) 
            
            elif self.current_state == ServerState.MANUAL_COMPLETE:
                return (
                    f"[ MANUAL_COMPLETE ]\n"
                    "  • 'R'(repeat)\n"
                    "  • 'E'(exit) : Back to 'MODE SELECT' "
                )
        


    def initialize_pcan(self):
        try:
            self.pcan = PCANHandler()
            if not self.pcan.is_connected():
                raise Exception("Failed to connect to PCAN")
            
            # Position 모드, 서보 ON
            self.pcan.set_hand_status(ServoStatus.ON, ControlMode.VOLTAGE)
            for can_id in range(2, 6):
                # voltage 0 보내기
                self.pcan.set_target_values(can_id, [0, 0, 0, 0])
                time.sleep(0.1)

            time.sleep(2)

            self.target_positions = copy.deepcopy(self.gm.gestures['Initial']['set'])

            # Clear Buffer
            while self.pcan.receive_frame(timeout=0.01):
                pass
            
            print("✓ PCAN initialized (Position Mode, Servo ON)\n")
            return True
            
        except Exception as e:
            print(f"✗ PCAN initialization failed: {e}\n")
            return False
    


    def apply_lpf(self):
        # Calculate Low Pass Filtered Values and Total error
        total_error = 0
        KP = 1.2
        MAX_VOLT = 600
        
        with self.lock:
            for can_id in range(2, 6):
                for i in range(4):

                    error = self.target_positions[can_id][i] - self.current_positions[can_id][i]
                    
                    if can_id == 2 and i == 0:
                        error = -error
                    
                    self.target_voltage[can_id][i] = int( (4 - i ) * (- 0.25 ) * error * KP)
                    self.target_voltage[can_id][i] = max(-MAX_VOLT, min(MAX_VOLT, self.target_voltage[can_id][i]))

                    # error = abs(self.target_positions[can_id][i] - 
                    #           self.filtered_positions[can_id][i])

                    # if error > 2000:
                    #     self.alpha = 0.1
                    # else:
                    #     self.alpha = 0.05

                    self.filtered_voltage[can_id][i] = (
                        self.alpha * self.target_voltage[can_id][i] +
                        (1 - self.alpha) * self.target_voltage[can_id][i]
                    )
                    

                    total_error += abs(error)
            
            self.converged = (total_error < self.threshold)
        
        return total_error
    


    def read_feedback(self, can_id):
        feedback = self.pcan.receive_frame(timeout=0.001)

        if feedback and 'positions' in feedback:
            self.current_positions[can_id] = feedback['positions']
            # print(f"feedback = {self.current_positions[can_id]}") # for debug
        else:
            # # 피드백 없으면 필터링된 값 사용
            print(f"No Feedback from Finger: {can_id}")
            # self.current_positions[can_id] = [
            #     int(p) for p in self.filtered_positions[can_id]]
    


    def debug(self, total_error):
        self.loop_count += 1
        if self.loop_count % self.sampling_freq == 0:
            state_names = {
                ServerState.MODE_SELECT: "MODE_SELECT",
                ServerState.MOTION_IDLE: "MOTION_IDLE",
                ServerState.MOTION_READY: "MOTION_READY",
                ServerState.MOTION_COMPLETED: "MOTION_COMPLETED",
                ServerState.MANUAL_READY: "MANUAL_READY",
                ServerState.MANUAL_COMPLETE: "MANUAL_COMPLETE"
            }
            state_name = state_names.get(self.current_state, "UNKNOWN")
            print(f"[{state_name}] Error: {total_error:.1f}, Converged: {self.converged}")
    


    def time_idling(self, t_start):
        elapsed = time.perf_counter() - t_start
        sleep_time = max(0, (1.0 / self.sampling_freq) - elapsed)
        time.sleep(sleep_time)



    def control_loop(self):
        print(f"▶ Control loop started ({self.sampling_freq} [Hz])\n")
        self.loop_count = 0
        
        while self.control_running:
            t_start = time.perf_counter()
            
            try:
                # LPF
                total_error = self.apply_lpf()

                # CAN I/O
                with self.lock:
                    for can_id in range(2, 6):
                        cmd_values = [int(p) for p in self.target_voltage[can_id]]
                        self.pcan.set_target_values(can_id, cmd_values)
                        time.sleep(0.001) # for bus stable
                        # print(f"cmd = {cmd_values}")
                                                
                        self.read_feedback(can_id)
                
                # Debug print / [1s]
                self.debug(total_error)
                
            except Exception as e:
                print(f"✗ Control loop error: {e}")
                break
            
            # time ideling
            self.time_idling(t_start)
            # print(f"time = {time.perf_counter()-t_start}")
        
        print("■ Control loop stopped")
        self.current_state = ServerState.MODE_SELECT



    def Update_state(self, user_input):
        cmd = user_input.action.lower().strip()
        
        with self.lock:
        
            if self.current_state == ServerState.MODE_SELECT:

                if self.converged:
                    
                    # Program Finish
                    if cmd == 'q':
                        print("프로그램 종료 'q' 수신.")
                        self.control_running = False
                        return
                    
                    elif cmd == '1':
                        self.current_state = ServerState.MOTION_IDLE
                    
                    elif cmd == '2':
                        self.current_state = ServerState.MANUAL_READY


            # MOTION IDLE State 
            elif self.current_state == ServerState.MOTION_IDLE:

                if self.converged:
                    # Update Input motion
                    if cmd == 'e':
                        self.selected_gesture = None
                        # Update State
                        self.current_state = ServerState.MODE_SELECT
                        # Update target positions
                        self.target_positions = copy.deepcopy(self.gm.gestures['Initial']['set'])
                    
                    else:
                        for i, gesture in enumerate(self.gesture_list):
                            if (gesture.lower() == cmd) or (str(i + 1) == cmd):
                                self.selected_gesture = gesture
                                self.current_state = ServerState.MOTION_READY

                                # Update target positions
                                if 'ready' in self.gm.gestures[self.selected_gesture]:
                                    self.target_positions = copy.deepcopy(self.gm.gestures[self.selected_gesture]['ready'])

                                else:
                                    # if not exist 'ready', maintain initial motion
                                    print("Not exist 'ready motion'")
                    
            
            # MOTION Ready State
            elif self.current_state == ServerState.MOTION_READY:
                
                if self.converged:
                    # cmd Flag
                    if cmd == 'a':
                        print(f"동작 승인: '{self.selected_gesture}' Action 시작")
                        # Update State and Gesture
                        self.current_state = ServerState.MOTION_COMPLETED
                        # Update target positions
                        self.target_positions = copy.deepcopy(self.gm.gestures[self.selected_gesture]['set'])

                    elif cmd == 'e':
                        self.selected_gesture = None
                        # Update State
                        self.current_state = ServerState.MODE_SELECT
                        # Update target positions
                        self.target_positions = copy.deepcopy(self.gm.gestures['Initial']['set'])

            # MOTION COMPLETED State
            elif self.current_state == ServerState.MOTION_COMPLETED:
                
                if self.converged:
                    if cmd == 'r':
                        # Update State
                        self.current_state = ServerState.MOTION_READY
                        # Update target positions
                        self.target_positions = copy.deepcopy(self.gm.gestures[self.selected_gesture]['ready'])
                    
                    elif cmd == 'c':
                        # Update State
                        self.current_state = ServerState.MOTION_IDLE
                        # Update target positions
                        self.target_positions = copy.deepcopy(self.gm.gestures['Initial']['set'])

                    elif cmd == 'e':
                        self.selected_gesture = None
                        # Update State
                        self.current_state = ServerState.MODE_SELECT
                        # Update target positions
                        self.target_positions = copy.deepcopy(self.gm.gestures['Initial']['set'])
        

            elif self.current_state == ServerState.MANUAL_READY:

                if ',' in cmd:
                    parts = cmd.split(',')

                    if len(parts) == 5: # check CMD lenght
                        self.current_state = ServerState.MANUAL_COMPLETE

                        joints = [max(-self.joint_limit, min(self.joint_limit, int(parts[i]))) for i in range(1, 5)]
                        
                        if int(parts[0]) in range(2,6):
                            self.target_positions[int(parts[0])] = joints
                            print(f"target value  = {self.target_positions}")
                        else:
                            print("[Error] Input finger ID is wrong!")
                                
                    else:
                        print("[Error] Command Structure ID is wrong!")
                
                elif cmd == 'e':
                        self.selected_gesture = None
                        # Update State
                        self.current_state = ServerState.MODE_SELECT
                        # Update target positions
                        self.target_positions = copy.deepcopy(self.gm.gestures['Initial']['set'])


            elif self.current_state == ServerState.MANUAL_COMPLETE:

                if self.converged:

                    if cmd == 'r':
                        # Update State
                        self.current_state = ServerState.MANUAL_READY

                    elif cmd == 'e':
                        self.selected_gesture = None
                        # Update State
                        self.current_state = ServerState.MODE_SELECT
                        # Update target positions
                        self.target_positions = copy.deepcopy(self.gm.gestures['Initial']['set'])
            

    
    def start_control_loop(self):
        if not self.control_running:
            self.control_running = True
            self.control_thread = threading.Thread(target=self.control_loop, daemon=True)
            self.control_thread.start()
    


    def stop_control_loop(self):
        self.control_running = False
        if self.control_thread and self.control_thread.is_alive():
            self.control_thread.join(timeout=2.0)



    def ControlStream(self, request_iterator, context):
        print("="*50 + "\nClient connected\n" + "="*50)
        
        if not self.initialize_pcan():
            yield hand_control_pb2.ServerResponse(error_message="PCAN Fail", emergency_stop=True)
            return

        self.start_control_loop()
        
        # Thread for Client input
        def receive_client_input():
            try:
                for request in request_iterator:
                    # self.user_input_buffer.append(request)
                    self.Update_state(request) 
                    self.converged = False
            except Exception: pass

        threading.Thread(target=receive_client_input, daemon=True).start()

        last_sent_state = None

        try:
            while context.is_active():
                with self.lock:
                    current_st = self.current_state
    
                    
                    # Only state Changed & Converged
                    Send_Flag = (current_st != last_sent_state 
                                 and self.converged)

                    if Send_Flag:
                        # Send state info to Client
                        response = hand_control_pb2.ServerResponse(
                            current_state   = self.current_state,
                            display_message = self.get_state_description(),
                            converged       = self.converged,
                            emergency_stop  = False
                        )
                        # Position Feedback
                        for can_id, positions in self.current_positions.items():
                            response.current_positions[can_id].positions.extend(positions)
                        
                        yield response
                        
                        # Update last state
                        last_sent_state = current_st
                
                # Rest time for CPU Over run
                time.sleep(0.01)
                
        finally:
            self.stop_control_loop()
            print("Client disconnected")


def serve(port=50051):
    # GRPC Server ON
    server = grpc.server(futures.ThreadPoolExecutor(max_workers=10))
    hand_control_pb2_grpc.add_HandControlServiceServicer_to_server(HandControlServicer(), server)
    
    server.add_insecure_port(f'[::]:{port}')
    server.start()
    
    print("\n" + "="*60)
    print(f"{'Motion Control Server':^60}")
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