import grpc
import sys
import hand_control_pb2
import hand_control_pb2_grpc

class HandControlClient:
    def __init__(self, server_address='localhost:50051'):
        self.channel = grpc.insecure_channel(server_address)
        self.stub = hand_control_pb2_grpc.HandControlServiceStub(self.channel)
        print(f"✓ Connected to {server_address}\n")
    
    def request_generator(self):
        # Send user input to Server
        while True:
            user_input = input("입력> ").strip()
            
            # Ignore Blank
            if not user_input:
                continue
            
            # Program End
            if user_input.lower() in ['q', 'quit', 'exit']:
                print("종료 중...\n")
                self.channel.close()
                # 2. 프로세스 즉시 종료
                sys.exit(0)
            
            # 서버로 전송
            yield hand_control_pb2.UserInput(action=user_input)
    
    def run(self):
        """메인 루프"""
        print("="*60)
        print(f"{'Simple Motion Control Client':^60}")
        print("="*60)
        print("서버 안내에 따라 입력하세요.\n")
        
        try:
            # 서버 스트림 수신
            for response in self.stub.ControlStream(self.request_generator()):
                
                # 수렴 상태
                if response.converged:
                    print("\n ✓ Convergenced Target Position")
                    
                    print("="*70)
                    print(response.display_message)
                    print("="*70)
                
                # 에러
                if response.error_message:
                    print(f"\nError: {response.error_message}")
                
                if response.emergency_stop:
                    print("\nEmergency Stop")
                    break
                
        
        except grpc.RpcError as e:
            print(f"\n✗ 연결 오류: {e.details()}")
        except KeyboardInterrupt:
            print("\n\n사용자 중단")
        finally:
            self.channel.close()
            print("연결 종료\n")


if __name__ == '__main__':
    try:
        client = HandControlClient()
        client.run()
    except Exception as e:
        print(f"✗ 오류: {e}")