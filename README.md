# Intern 2025 Winter - Workspace Guide

Neuromeka 인턴십 기간 동안 진행한 Endtool Board 펌웨어 개발 및 로봇 프레임워크 작업, Robot Hand 제어 프로젝트를 모아둔 폴더입니다.

## Top-Level Summary

| 폴더 | 진행 프로젝트 성격 | 주 개발 툴/환경 | 주요 매뉴얼/문서 경로 |
|---|---|---|---|
| `3Axis_Endtool firmware` | GSA56 Endtool 펌웨어 버전별 개발/검증(V1~V4_1) | Eclipse CDT 기반 임베디드 C, Infineon DAVE IDE 생성코드, EtherCAT SSC + CAN(dmcan) | `3Axis_Endtool firmware\GSA56_FIRMWARE_VERSION_ANALYSIS.md`, `3Axis_Endtool firmware\GSA56_firmware_Description.md`, `3Axis_Endtool firmware\DAVE 개발 메뉴얼\DAVE 개발 메뉴얼.pdf` |
| `Robot_HAND` | KISTAR Hand 제어(Python CAN, gRPC 서버/클라이언트, 조이스틱 제어) | Python, `grpcio`/`protobuf`, `python-can`(PCAN), `pygame` | `Robot_HAND\README.md`, `Robot_HAND\Robot_Hand_BaisicMotion.pdf`, `Robot_HAND\통신 문서화.docx` |
| `SSER` | STEP2PLUS/NRMK 기반 EtherCAT 마스터 제어 프로젝트(v0.1, v0.2) | C++17, Eclipse CDT, CMake, NRMK PC2 toolchain, Xenomai/RTDM/EtherCAT 라이브러리 | `SSER\STEP2PLUSQuick Guide.pdf`, `SSER\SSER_v0.2_for_Eclipse\README_MAIN_GUIDE.md` |

## 1) `3Axis_Endtool firmware`

### 프로젝트 성격
- Endtool 3축 모터(GSA56) 펌웨어를 버전별로 발전시킨 작업 폴더입니다.
- `GSA56-Interface-V1`부터 `GSA56-Interface-V4_1`까지 버전별로 프로젝트가 존재합니다.
- CiA402 상태머신, MIT 제어, DI/DO PDO, CAN timeout fault 처리까지 확장된 이력이 문서화되어 있습니다.

### 개발 툴/환경 근거
- DAVE IDE를 통한 개발 환경에서 펌웨어 개발을 진행합니다.
- `SSC`, `dmcan.c`, `gsa56_state_machine.c`, `main.c`로 EtherCAT SSC + CAN 제어가 함께 구성됩니다.

### 핵심 서브폴더
- `GSA56-Interface-V4_1`: 현재 활용 중심 버전.
- `DAVE 개발 메뉴얼`: 개발 절차, 보드 자료, 제조사 자료, GSA56모터 Python 라이브러리 문서 저장소.
- `GSA56-Interface-V*`: 버전별 펌웨어 원본 + 빌드 산출물(`Debug`, `firmware`, `hex`) 보관.

### 매뉴얼/분석 문서 경로
- 버전 분석: `3Axis_Endtool firmware\GSA56_FIRMWARE_VERSION_ANALYSIS.md`
- 상태머신 설명: `3Axis_Endtool firmware\GSA56_firmware_Description.md`
- DI/DO 설명: `3Axis_Endtool firmware\Digital_IO_description.md`
- DAVE 문서: `3Axis_Endtool firmware\DAVE 개발 메뉴얼\DAVE 개발 메뉴얼.pdf`
- 보드 매뉴얼: `3Axis_Endtool firmware\DAVE 개발 메뉴얼\Endtool Board 자료\Endtool Board(Rev.E) 매뉴얼 250925.pdf`

## 2) `Robot_HAND`

### 프로젝트 성격
- KISTAR HAND를 대상으로 한 제어 실험 프로젝트입니다.
- `test_GRPC`: gRPC 기반 서버/클라이언트 제어.
- `test_Hand`: 로컬 상태머신 기반 CAN 제어.

### 개발 툴/환경 근거
- `hand_control.proto` + `*_pb2.py`/`*_pb2_grpc.py`: Protobuf/gRPC 코드 생성 흐름.
- `pcan_handler.py`: `python-can` 기반 `PCAN_USBBUS1` 사용.
- `run_joystick.py`: `pygame` 기반 입력 이벤트 처리.
- Python 중심 실험 코드 구조이며 별도 패키징 파일보다 스크립트 실행형 워크플로가 중심입니다.

### 매뉴얼/문서 경로
- 메인 안내: `Robot_HAND\README.md`
- 기본 모션 문서: `Robot_HAND\Robot_Hand_BaisicMotion.pdf`
- 통신 문서: `Robot_HAND\통신 문서화.docx`
- 설계/Q&A 자료: `Robot_HAND\Robot Hand 관련 연구 정리.pdf`, `Robot_HAND\핸드모듈 관련 질문 및 답변 사항.pdf`
- 상태도 이미지: `Robot_HAND\StateTable.png`

## 3) `SSER`

### 프로젝트 성격
- JD + GSA56 결합 제어를 위한 EtherCAT 마스터 애플리케이션 실험 폴더입니다.
- `SSER_v0.1`, `SSER_v0.2_for_Eclipse` 두 버전이 공존합니다.
- `SSER_v0.2_for_Eclipse`는 다중 `main` 테스트 엔트리(`main.cpp`, `main_state_test.cpp`, `main_gsa56_test.cpp`, `main_pdo_monitor.cpp`, `main_simple_pdo_dump.cpp`)를 포함합니다.

### 개발 툴/환경 근거
- `.project`/`.cproject`: Eclipse CDT 프로젝트.
- `CMakelists.txt`: CMake 기반 빌드 구성.
- NRMK 환경 변수와 라이브러리 의존성:
  - `NRMK_TOOLCHAIN_PC2`, `NRMK_XENO_PATH`, `NRMK_ECAT_PATH`
  - `native`, `xenomai`, `rtdm`, `ethercat_rtdm`
- i686 타깃 크로스 컴파일 옵션(`-m32`, `i686-unknown-linux-gnu-*`) 사용.

### 주요 문서 경로
- 메인 진입점 안내: `SSER\SSER_v0.2_for_Eclipse\README_MAIN_GUIDE.md`
- STEP 가이드: `SSER\STEP2PLUSQuick Guide.pdf`
- 부가 자료: `SSER\로봇 물성치 자료\260210_수술로봇_Mass Properties.pptx`

## 빠른 탐색 가이드

1. Endtool 펌웨어 버전 히스토리 확인:
`3Axis_Endtool firmware\GSA56_FIRMWARE_VERSION_ANALYSIS.md`
2. Robot Hand 실행/통신 흐름 확인:
`Robot_HAND\README.md` + `Robot_HAND\test_GRPC\hand_control.proto`
3. SSER main별 역할 확인:
`SSER\SSER_v0.2_for_Eclipse\README_MAIN_GUIDE.md`

## 관리 메모

- 일부 대용량 파일은 Git LFS 포인터로 보관되어 있어 원본 내용을 바로 열람하지 못할 수 있습니다.
- 버전별 `Debug`, `build`, `hex`, `firmware` 폴더에는 실행/빌드 산출물이 포함되어 있습니다.
- 루트 README는 "폴더 인덱스/문서 내비게이션" 용도로 유지하며, 상세 실행법은 각 폴더 README를 우선 기준으로 사용합니다.
- 개인 노트북 PC 기준 실제 작업 폴더와 셋팅된 환경은 아래와 같습니다.

  DAVE firmware 개발 폴더 : C:\Users\neuromeka\WS_GSA56_Interface  
  
  >(DAVE IDE 실행하면 워크스페스 자용연결 되어있음.)

  SSER eclipse workspace : C:\Program Files (x86)\neuromeka\NRMKPlatformPC2\example\workspace\SSER_v0.2  
  
  
  >(NRMKFoundation 개발자 권한 실행 후 eclipse 실행하면 자동 연결.)
