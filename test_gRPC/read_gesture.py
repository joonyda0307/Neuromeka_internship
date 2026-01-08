import json
import os

class GestureManager:
    def __init__(self, file_path='gestures.json'):
        self.file_path = file_path
        self.gestures = self.load_gestures()

    def load_gestures(self):
        # 파일에서 제스처 로드 및 Key를 Int로 변환
        if not os.path.exists(self.file_path):
            print(f"Error: {self.file_path} not found.")
            return {}

        with open(self.file_path, 'r', encoding='utf-8') as f:
            data = json.load(f)
        
        # JSON의 문자열 키("2")를 파이썬의 정수 키(2)로 변환
        processed_data = {}
        for gesture_name, poses in data.items():
            processed_data[gesture_name] = {}
            for pose_type, ids in poses.items(): # ready, set
                processed_data[gesture_name][pose_type] = {int(k): v for k, v in ids.items()}
        
        return processed_data

    def save_gestures(self):
        # 현재 메모리의 제스처를 파일로 저장
        with open(self.file_path, 'w', encoding='utf-8') as f:
            # 저장할 때는 다시 문자열 키로 저장되도록 json.dump 사용
            json.dump(self.gestures, f, indent=4, ensure_ascii=False)

    def add_gesture(self, name, set_pose, ready_pose=None):
        # 새로운 모션 추가 또는 수정
        self.gestures[name] = {'set': set_pose}
        if ready_pose:
            self.gestures[name]['ready'] = ready_pose
        self.save_gestures()
        print(f"Gesture '{name}' saved.")

    def delete_gesture(self, name):
        # 모션 삭제
        if name in self.gestures:
            del self.gestures[name]
            self.save_gestures()
            print(f"Gesture '{name}' deleted.")


if __name__ == "__main__":
    # 1. 매니저 초기화 및 기존 데이터 출력
    gm = GestureManager('gestures.json')
    print("--- 초기 로드된 제스처 목록 ---")
    print(list(gm.gestures.keys()))

    # 2. 새로운 모션 추가 테스트 (Teaching 모드 가정)
    # 가상의 피드백 포지션 데이터 (ID 2~5)
    new_motion_name = "Teaching_Test_Grasp"
    # new_set_pose = {
    #     2: [1000, 1000, 1000, 1000],
    #     3: [2000, 2000, 2000, 2000],
    #     4: [3000, 3000, 3000, 3000],
    #     5: [4000, 4000, 4000, 4000]
    # }
    # new_ready_pose = {
    #     2: [0, 0, 0, 0], 3: [0, 0, 0, 0], 4: [0, 0, 0, 0], 5: [0, 0, 0, 0]
    # }

    # print(f"\n[테스트 1] 새로운 모션 '{new_motion_name}' 추가 중...")
    # # gm.add_gesture(new_motion_name, set_pose=new_set_pose, ready_pose=new_ready_pose)

    # # 3. 파일에서 다시 로드하여 데이터가 물리적으로 저장되었는지 확인
    # gm_reload = GestureManager('gestures.json')
    # if new_motion_name in gm_reload.gestures:
    #     print(f"성공: '{new_motion_name}'이 파일에 정상 저장되었습니다.")
    #     print(f"데이터 확인: {gm_reload.gestures[new_motion_name]['set'][2]}") # ID 2번 값 확인
    # else:
    #     print("실패: 데이터가 저장되지 않았습니다.")

    # 4. 모션 삭제 테스트
    print(f"\n[테스트 2] 모션 '{new_motion_name}' 삭제 중...")
    gm.delete_gesture(new_motion_name)

    # 5. 삭제 결과 확인
    if new_motion_name not in gm.load_gestures():
        print(f"성공: '{new_motion_name}'이 정상적으로 삭제되었습니다.")
    else:
        print("실패: 삭제 후에도 데이터가 남아있습니다.")

    # 6. 최종 목록 출력
    print("\n--- 최종 제스처 목록 ---")
    print(list(gm.gestures.keys()))
