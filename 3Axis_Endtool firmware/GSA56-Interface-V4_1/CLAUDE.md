# CLAUDE.md

이 파일은 Claude Code (claude.ai/code)가 이 저장소의 코드를 다룰 때 참고하는 가이드입니다.

## 프로젝트 개요

**XMC4800 ARM Cortex-M4** 마이크로컨트롤러용 임베디드 C 펌웨어로, CAN 버스를 통해 3축 GSA56 로봇 엔드이펙터를 제어하는 **EtherCAT 슬레이브 인터페이스**를 구현합니다. Beckhoff EtherCAT SSC v5.11과 Infineon DAVE IDE HAL을 사용합니다.

## 빌드 명령어

```bash
# 빌드 (저장소 루트에서)
cd Debug && make all
# 출력: GSA56-Interface-V4_1.elf, firmware.bin, GSA56-Interface-V4_1.lst

# 클린 빌드
cd Debug && make clean
```

- **툴체인**: ARM-GCC (arm-none-eabi-gcc), Infineon DAVE IDE 4.5.0
- **컴파일러 플래그**: `-Os` (크기 최적화), FPU `fpv4-sp-d16`, `-gdwarf-2`
- **링커 스크립트**: `linker_script_IAP.ld` (IAP: In-Application Programming 지원)
- **플래시/디버그**: J-Link 디버거; SEGGER_RTT (Real-Time Terminal)를 통한 디버그 출력

별도의 유닛 테스트 프레임워크나 린트/포맷 도구는 설정되어 있지 않습니다. 테스트는 하드웨어 인더루프 방식으로 수행합니다.

## 아키텍처

### 부팅 및 실행 흐름

```
startup_XMC4800.S → SystemInit() → main()
  → init_hardware(): DAVE_Init() + init_motor() + 인터럽트 활성화
  → while(1) 메인 루프 (10ms / 100Hz 주기)
    → MainLoop()              # EtherCAT PDO 교환
    → Motor_UpdateCanTimeout() # CAN 워치독
    → 모터 제어 (MIT/Position/Velocity 모드)
    → CiA402 상태 머신 업데이트
    → SEGGER_RTT 디버그 출력 (~3초마다)
```

### 핵심 모듈

| 모듈 | 파일 | 역할 |
|------|------|------|
| **메인 애플리케이션** | `main.c/h` | 진입점, 10ms 메인 루프, 모터 초기화, 제어 디스패치 |
| **CAN 모터 제어** | `dmcan.c/h` | GSA56 모터 통신 (MIT 임피던스, 위치/속도, 토크 모드) |
| **CiA402 상태 머신** | `gsa56_state_machine.c/h` | 드라이브 상태 머신: NOT_READY → SWITCH_ON_DISABLED → READY → SWITCHED_ON → OPERATION_ENABLED |
| **EtherCAT PDO 매핑** | `SSC/Src/Endtool-3axis.c/h` | RxPDO (마스터→슬레이브 명령) 및 TxPDO (슬레이브→마스터 피드백) |
| **오브젝트 딕셔너리** | `SSC/Src/Endtool-3axisObjects.h` | EtherCAT 오브젝트 딕셔너리 (43KB, ET9300 도구로 자동 생성) |
| **하드웨어 설정** | `hw_config.c/h` | GPIO, ADC, DAC, RS485 핀 할당 |
| **EEPROM 드라이버** | `m95m02_eeprom.c/h` | 외장 M95M02 SPI EEPROM (256KB) |
| **펌웨어 업데이트** | `firmwareupdate_SSC.c/h`, `flashprog.c/h` | FoE (Firmware over EtherCAT) 원격 업데이트 |

### 레이어 분리

- **EtherCAT 레이어** (`SSC/Src/`): Beckhoff 표준 슬레이브 스택 — `ecatslv.c`, `ecatappl.c`, `ecatcoe.c`, `mailbox.c`, `sdoserv.c`. SSC 버전 업데이트 시에만 수정할 것.
- **모터 제어 레이어** (`dmcan.c/h`): DM 시리즈 모터용 CAN 프로토콜 (DM4310, DM4340, DM6006, DM8006, DM8009, DM10010L, DM10010).
- **애플리케이션 로직** (`main.c`, `gsa56_state_machine.c`): EtherCAT 명령을 모터 동작으로 연결.
- **HAL** (`Dave/Generated/`): DAVE IDE에서 자동 생성 — 직접 수정 금지. DAVE GUI를 통해 재설정할 것.

### 주요 인터럽트

- `PDI_Isr()` — EtherCAT 임베디드 포트 인터럽트
- `Sync0_Isr()` / `Sync1_Isr()` — EtherCAT 분산 클럭 동기화 (현재 미사용; FREERUN 모드)
- `CAN_Rx_callback()` — 모터 피드백용 CAN 수신 인터럽트
- 10ms TIMER 인터럽트 — 메인 루프 타이밍 구동

### 주요 설정 상수 (main.h)

```c
#define NUM_OF_MOTOR 2        // 활성 모터 수 (1-3)
#define TICK_PERIOD  10U      // 메인 루프 주기 (ms)
#define CAN_SEND_DELAY 300    // CAN 메시지 간 지연 (µs)
```

### EtherCAT 동기화 모드

시스템은 **FREERUN** 모드(마스터 독립 타이밍)로 동작합니다. DC SYNC0/SYNC1 모드는 의도적으로 비활성화되어 있습니다. 근거는 `md/DC_MODE_ANALYSIS.md` 참조.

### CAN 타임아웃 감지

CAN 타임아웃 임계값은 200 카운터 증가 × 10ms = 2초입니다. 모터가 응답을 중단하면 상태 머신이 폴트 상태로 전환됩니다. 자세한 내용은 `md/CAN_TIMEOUT_LOGIC_VALIDATION.md` 참조.

## 직접 수정하지 말아야 할 디렉터리

- `Dave/Generated/` — DAVE IDE에서 재생성됨
- `Libraries/` — CMSIS, XMCLib, Newlib (벤더 제공)
- `Debug/` — 빌드 출력 (자동 생성된 Makefile 및 오브젝트 파일)
- `SSC/Src/ecatslv.c`, `objdef.c`, `mailbox.c`, `sdoserv.c` — Beckhoff SSC 핵심 파일
