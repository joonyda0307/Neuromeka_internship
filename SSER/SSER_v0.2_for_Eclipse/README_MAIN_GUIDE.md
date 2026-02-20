# SSER Main Entry Guide

## 개요
이 문서는 `SSER_v0.2_for_Eclipse` 폴더 내 여러 `main` 진입점의 용도와 사용 상황을 정리한 가이드입니다.

## 현재 기본 빌드 타깃 (CMake 기준)
- 활성 프로젝트명: `GSA56_PDO_MONITOR`
- 활성 소스: `main_pdo_monitor.cpp`
- 기준 파일: `CMakelists.txt`

## 1) `main.cpp`
- 목적: JD10(1~3축) + GSA56(4~6축) 통합 운용 메인
- 핵심 동작:
- `FREE_TO_MOVE` / `STOP_TO_MOVE` 모드 전환
- 키보드 입력(`f/s/r/q`) 및 하드웨어 DI 스위치로 운용 제어
- JD 서보 상태 감시 및 비정상 정지 시 LED 경고
- 슬레이브 구성:
- `set_first_slave_position(1)`
- JD x3 + GSA56 x1
- 추천 사용 상황: 통합 시스템 동작 및 운용 로직 확인

## 2) `main_state_test.cpp`
- 목적: 6축(JD10 + GSA56) CiA402 상태머신 수동 검증
- 핵심 동작:
- ControlWord 직접 적용(0x00/0x06/0x07/0x0F/0x02/0x80)
- Servo ON/OFF 자동 시퀀스 제공
- JD만 / GSA만 / 전체 축 대상 선택 테스트
- 추천 사용 상황: 상태 전이, Fault Reset, 축별 상태머신 검증

## 3) `main_gsa56_test.cpp`
- 목적: GSA56 3축 전용 CiA402 테스트
- 핵심 동작:
- AUTO / MANUAL 모드 전환
- MANUAL 모드에서 ControlWord 직접 제어
- 축별 Servo On/Off 토글 및 전체 Enable/Disable
- 슬레이브 구성:
- `set_first_slave_position(0)`
- NRMK IO(더미) + GSA56
- 추천 사용 상황: 엔드툴 단독 상태머신 검증

## 4) `main_pdo_monitor.cpp`
- 목적: GSA56 PDO 맵 실시간 모니터링
- 핵심 동작:
- TxPDO / RxPDO 전체 필드 출력
- 표시 모드 전환(Tx only / Rx only / Both)
- 테스트 명령 송신 토글, 갱신 주기 조절
- 슬레이브 구성:
- `set_first_slave_position(0)`
- NRMK IO(더미) + GSA56
- 추천 사용 상황: PDO 매핑/통신 데이터 확인, 디버깅

## 5) `main_simple_pdo_dump.cpp`
- 목적: 간단한 PDO 덤프(경량 모니터)
- 핵심 동작:
- TxPDO / RxPDO 값을 주기적으로 표 형태 출력
- 최소 제어 로직으로 빠른 관찰에 적합
- 슬레이브 구성:
- `set_first_slave_position(0)`
- NRMK IO + GSA56
- 추천 사용 상황: 빠른 로그 확인, 기본 링크 상태 점검

---
## 주의사항
- main.cpp 외에 pdo 테스트나 GSA state 테스트의 경우 로봇하단 이더캣 포트와 엔트툴 보드로 바로 연결되어 실행되는 파일이다. 따라서 실제 하드웨어 구성 순서가 다르기 때문에 **main 코드 실행과 그 외 테스트 코드 실행에 대해서는 하드웨어 구성에 주의가 필요하다.**
- main 코드는 SSER 구동을 위한 정지, 중력보상까지 버튼으로 조작할 수 있도록 구성된 전체적인 구동 코드.
- 나머지 코드는 `로봇 이더캣 포트 - Endtool Board 를 바로 연결`하여 Slave 구조가 아래와 같이 구성될 때 실행되는 코드이다. 

    0  0:0  PREOP  +  NRMK IO Module 


    1  0:0  PREOP  +  Endtool_3Axis



