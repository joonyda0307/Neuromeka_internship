import grpc
from concurrent import futures
import time
import threading
from collections import deque
from pcan_handler import PCANHandler, ServoStatus, ControlMode
from read_gesture import GestureManager
import hand_control_pb2
import hand_control_pb2_grpc



class ServerState:
    IDLE = 0           # 대기 (Initial 자세)
    READY = 1          # Ready 자세로 이동 중
    COMPLETED = 2      # 동작 완료

class HandControlServicer(hand_control_pb2_grpc.HandControlServiceServicer):
    def __init__(self):
        self.pcan = None
        
        # Gesture Manager
        self.gm = GestureManager('gestures.json')
        self.gesture_list = list(self.gm.gestures.keys())
        
        # LPF 파라미터
        self.alpha = 0.1
        self.threshold = 1000.0
        self.sampling_freq = 100
        
        # 상태 변수
        self.current_state = ServerState.IDLE
        self.selected_gesture = None
        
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
        # Current State notice message
        if self.converged:

            if self.current_state == ServerState.IDLE:
                motion_menu = ", ".join([f"{i+1}. {name}" for i, name in enumerate(self.gesture_list)])
                return (
                    "[ IDLE 상태 ]\n"
                    f"사용 가능한 모션:\n{motion_menu}\n"
                    "모션 이름 또는 번호를 입력하세요."
                )
            elif self.current_state == ServerState.READY:
                return (
                    "[ READY 상태 ]\n"
                    "  • 'A'(action) : 선택 모션 동작\n"
                    "  • 'E'(exit) : IDLE로 복귀"
                )

            elif self.current_state == ServerState.COMPLETED:
                return (
                    f"[ COMPLETED 상태 ]\n"
                    f"'{self.selected_gesture}' 완료!\n"
                    "  • 'R'(repeat) : 같은 모션 반복\n"
                    "  • 'E'(exit) : IDLE로 복귀"
                )
        


    def initialize_pcan(self):
        try:
            self.pcan = PCANHandler()
            if not self.pcan.is_connected():
                raise Exception("Failed to connect to PCAN")
            
            # Position 모드, 서보 ON
            self.pcan.set_hand_status(ServoStatus.ON, ControlMode.POSITION)
            time.sleep(2)

            self.target_positions = self.gm.gestures['Initial']['set']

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
        with self.lock:
            for can_id in range(2, 6):
                for i in range(4):
                    self.filtered_positions[can_id][i] = (
                        self.alpha * self.target_positions[can_id][i] +
                        (1 - self.alpha) * self.filtered_positions[can_id][i]
                    )
                    error = abs(self.target_positions[can_id][i] - 
                              self.current_positions[can_id][i])
                    # error = abs(self.target_positions[can_id][i] - 
                    #           self.filtered_positions[can_id][i])

                    total_error += error
            
            self.converged = (total_error < self.threshold)
        
        return total_error
    


    def read_feedback(self, can_id):
        feedback = self.pcan.receive_frame(timeout=0.001)

        if feedback and 'positions' in feedback:
            self.current_positions[can_id] = feedback['positions']
            # print(f"feedback = {self.current_positions[can_id]}") # for debug
        else:
            # 피드백 없으면 필터링된 값 사용
            print(f"No Feedback from Finger: {can_id}")
            self.current_positions[can_id] = [
                int(p) for p in self.filtered_positions[can_id]]
    


    def debug(self, total_error):
        self.loop_count += 1
        if self.loop_count % self.sampling_freq == 0:
            state_name = ["IDLE", "READY", "ACTION", "COMPLETED"][self.current_state]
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
                        cmd_values = [int(p) for p in self.filtered_positions[can_id]]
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
        self.current_state = ServerState.IDLE



    def process_user_input(self, user_input):
        action = user_input.action.lower().strip()
        
        with self.lock:

            # 1. IDLE State 
            if self.current_state == ServerState.IDLE:

                # Program Finish
                if action == 'q':
                    print("프로그램 종료 'q' 수신.")
                    self.control_running = False
                    return

                # Update Input motion
                for i, gesture in enumerate(self.gesture_list):
                    if (gesture.lower() == action) or (str(i + 1) == action):
                        self.selected_gesture = gesture
                        self.current_state = ServerState.READY

                        # Update target positions
                        if 'ready' in self.gm.gestures[self.selected_gesture]:
                            self.target_positions = self.gm.gestures[self.selected_gesture]['ready']

                        else:
                            # if not exist 'ready', skip 'Ready State'
                            self.current_state = ServerState.IDLE
                            self.target_positions = self.gm.gestures['Initial']['set']
            
            # 2. Ready State
            elif self.current_state == ServerState.READY:
                
                if self.converged:
                    # Action Flag
                    if action == 'a':
                        print(f"동작 승인: '{self.selected_gesture}' Action 시작")
                        # Update State and Gesture
                        self.current_state = ServerState.COMPLETED
                        # Update target positions
                        self.target_positions = self.gm.gestures[self.selected_gesture]['set']

                    elif action == 'e':
                        self.selected_gesture = None
                        # Update State
                        self.current_state = ServerState.IDLE
                        # Update target positions
                        self.target_positions = self.gm.gestures['Initial']['set']

            # 3. COMPLETED State
            elif self.current_state == ServerState.COMPLETED:
                
                if self.converged:
                    if action == 'r':
                        # Update State
                        self.current_state = ServerState.READY
                        # Update target positions
                        self.target_positions = self.gm.gestures[self.selected_gesture]['ready']
                        
                    elif action == 'e':
                        self.selected_gesture = None
                        # Update State
                        self.current_state = ServerState.IDLE
                        # Update target positions
                        self.target_positions = self.gm.gestures['Initial']['set']
            

    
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
                    self.process_user_input(request) 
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