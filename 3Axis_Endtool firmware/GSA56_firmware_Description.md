## **GSA56 State Machine**

**기준 버전:** GSA56 펌웨어 **V4_1**  
**적용 범위:** CiA402 상태머신 + DI/DO(0x60A0/0x60A1) + CAN 타임아웃 Fault 로직


본 문서는 **GSA56 (DM 시리즈) 모터**의 상태 제어를 위해
**CiA402 (CANopen DS402)** 표준 상태 머신을 EtherCAT 환경에서 구현한 내용을 정리한다.

GSA56 모터는 내부적으로 DM 전용 CAN 프로토콜(DM_STATUS) 을 사용하므로,
이를 CiA402 상태 머신 구조로 매핑하여 상위 제어기(EtherCAT Master)와 호환되도록 구성하였다.

-------------------

### **1. CiA402 State 정의 (8개 상태)**
| CiA402 State           | 값 | 설명                  | StatusWord |
| ---------------------- | - | ------------------- | ---------- |
| NOT_READY_TO_SWITCH_ON | 0 | 드라이브 초기화 중          | 0x0000     |
| SWITCH_ON_DISABLED     | 1 | 드라이브 비활성화 (전원 OFF)  | 0x0040     |
| READY_TO_SWITCH_ON     | 2 | 스위치 ON 대기 상태        | 0x0021     |
| SWITCHED_ON            | 3 | 드라이브 ON, 동작 비활성     | 0x0023     |
| OPERATION_ENABLED      | 4 | 동작 가능 (모션 명령 수신 가능) | 0x0027     |
| QUICK_STOP_ACTIVE      | 5 | 급정지 동작 중            | 0x0007     |
| FAULT_REACTION_ACTIVE  | 6 | Fault 반응 처리 중       | 0x000F     |
| FAULT                  | 7 | Fault 상태            | 0x0008     |
---------------


### **2. GSA56 (DM) Status → CiA402 State 매핑**
| DM_STATUS (GSA56)   | 값   | 매핑된 CiA402 State       |
| ------------------- | --- | ---------------------- |
| DM_DISABLED         | 0x0 | SWITCH_ON_DISABLED     |
| DM_ENABLED          | 0x1 | OPERATION_ENABLED      |
| DM_OVER_VOLT        | 0x8 | FAULT                  |
| DM_UNDER_VOLT       | 0x9 | FAULT                  |
| DM_OVER_CURRENT     | 0xA | FAULT                  |
| DM_MOSFET_OVER_HEAT | 0xB | FAULT                  |
| DM_COIL_OVER_HEAT   | 0xC | FAULT                  |
| DM_COM_LOSS         | 0xD | FAULT                  |
| DM_OVER_LOAD        | 0xE | FAULT                  |
| 기타                  | -   | NOT_READY_TO_SWITCH_ON |

> ⚠️ DM_STATUS >= 0x08 은 모두 Fault 조건으로 처리됨

-------------

### **3. ControlWord 명령 정의**

| 명령                | ControlWord | Mask   | 비트 패턴      |
| ----------------- | ----------- | ------ | ---------- |
| Shutdown          | 0x0006      | 0x0087 | x0xx 0110  |
| Switch On         | 0x0007      | 0x008F | 0xxx 0111  |
| Disable Voltage   | 0x0000      | 0x0082 | xxxx xx0x  |
| Quick Stop        | 0x0002      | 0x0086 | xxxx x01x  |
| Disable Operation | 0x0007      | 0x008F | 0xxx 0111  |
| Enable Operation  | 0x000F      | 0x008F | 0xxx 1111  |
| Fault Reset       | 0x0080      | 0x0080 | bit7 상승 엣지 |


-------------------

### **4. 상태 전이 (State Transition Table)**

| #  | Current State          | Next State              | Trigger      | ControlWord 조건                 |
| -- | ---------------------- | --------------------- | ------------ | ------------------------------ |
| 1  | NOT_READY_TO_SWITCH_ON | SWITCH_ON_DISABLED    | Auto         | DM_STATUS = DISABLED / ENABLED |
| 2  | SWITCH_ON_DISABLED     | READY_TO_SWITCH_ON    | Shutdown     | (cw & 0x87) == 0x06            |
| 3  | READY_TO_SWITCH_ON     | SWITCHED_ON           | Switch On    | (cw & 0x8F) == 0x07            |
| 4  | SWITCHED_ON            | OPERATION_ENABLED     | Enable Op    | (cw & 0x8F) == 0x0F            |
| 5  | OPERATION_ENABLED      | SWITCHED_ON           | Disable Op   | (cw & 0x8F) == 0x07            |
| 6  | SWITCHED_ON            | READY_TO_SWITCH_ON    | Shutdown     | (cw & 0x87) == 0x06            |
| 7  | READY_TO_SWITCH_ON     | SWITCH_ON_DISABLED    | Disable Volt | (cw & 0x82) == 0x00            |
| 8  | OPERATION_ENABLED      | READY_TO_SWITCH_ON    | Shutdown     | (cw & 0x87) == 0x06            |
| 9  | OPERATION_ENABLED      | SWITCH_ON_DISABLED    | Disable Volt | (cw & 0x82) == 0x00            |
| 10 | SWITCHED_ON            | SWITCH_ON_DISABLED    | Disable Volt | (cw & 0x82) == 0x00            |
| 11 | OPERATION_ENABLED      | QUICK_STOP_ACTIVE     | Quick Stop   | (cw & 0x86) == 0x02            |
| 12 | QUICK_STOP_ACTIVE      | SWITCH_ON_DISABLED    | Disable Volt | (cw & 0x82) == 0x00            |
| 13 | Any                    | FAULT_REACTION_ACTIVE | Fault        | DM_STATUS ≥ 0x08               |
| 14 | FAULT_REACTION_ACTIVE  | FAULT                 | Auto         | 즉시 전이                          |
| 15 | FAULT                  | SWITCH_ON_DISABLED    | Fault Reset  | bit7 상승 엣지                     |
| 16 | QUICK_STOP_ACTIVE      | OPERATION_ENABLED     | Enable Op    | (cw & 0x8F) == 0x0F            |


---------------


### **5. GSA56 모터 제어 동작 (상태 전이 시)**

| 전이 방향                | 모터 동작          | 호출 함수                            |
| -------------------- | -------------- | -------------------------------- |
| → OPERATION_ENABLED  | 모터 Enable      | `enable(motor_ctrl, motor)`      |
| → SWITCHED_ON        | Zero Torque 유지 | `controlMIT(..., 0, 0, q, 0, 0)` |
| → READY_TO_SWITCH_ON | Zero Torque 유지 | `controlMIT(..., 0, 0, q, 0, 0)` |
| → SWITCH_ON_DISABLED | 모터 Disable     | `disable(motor_ctrl, motor)`     |
| → QUICK_STOP_ACTIVE  | 즉시 Disable     | `disable(motor_ctrl, motor)`     |
| → FAULT              | 모터 Disable     | `disable(motor_ctrl, motor)`     |


-------------


### **6. 코드 실행 흐름**

### 6.1 초기화

```
GSA56_SM_Init(sm, motor, ctrl)
```

- 상태 초기화

- 초기 상태: `SWITCH_ON_DISABLED`

- StatusWord: `0x0040`


### 6.2 ControlWord 처리

```
GSA56_SM_ProcessControlWord(sm, controlword)
```

- 이전 ControlWord 저장

- Fault Reset 상승 에지 검출

- 현재 상태 기준 상태 전이 수행



### 6.3 주기적 Update

```
GSA56_SM_Update(sm)
```

- DM_STATUS 읽기

- Fault 조건 검사 `(dm_status >= 0x08)`

- CAN 통신 타임아웃 Fault 검사  
  `can_rx_timeout_cnt >= CAN_RX_TIMEOUT_FAULT(200)` → FAULT 전이  
  (10ms 주기 기준 약 2초)

- 자동 상태 전이 처리

- StatusWord 갱신

-------------------

### **7. StatusWord 비트 정의**


| Bit   | 의미                      |
| ----- | ----------------------- |
| 0     | Ready to switch on      |
| 1     | Switched on             |
| 2     | Operation enabled       |
| 3     | Fault                   |
| 4     | Voltage enabled         |
| 5     | Quick stop (active low) |
| 6     | Switch on disabled      |
| 7     | Warning (온도 > 70°C)     |
| 8     | Mode specific           |
| 9     | Remote (항상 1)           |
| 10    | Target reached          |
| 11    | Internal limit active   |
| 12–13 | Mode specific           |
| 14–15 | Reserved                |


------------------------------


### **8. 일반적인 Enable / Disable 시퀀스**

**Enable Sequence**

1. `0x0006` → READY_TO_SWITCH_ON

2. `0x0007` → SWITCHED_ON

3. `0x000F` → OPERATION_ENABLED

✔ 모션 명령 수신 가능 상태


**Disable Sequence**

1. `0x0007` → SWITCHED_ON

2. `0x0006` → READY_TO_SWITCH_ON

3. `0x0000` → SWITCH_ON_DISABLED
