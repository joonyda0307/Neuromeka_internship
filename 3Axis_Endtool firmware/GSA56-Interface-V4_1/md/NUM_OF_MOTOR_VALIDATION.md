# NUM_OF_MOTOR 설정에 따른 PDO 피드백 및 오류 검증

## 1. 개요

GSA56-Interface-V4_1 펌웨어의 NUM_OF_MOTOR 설정에 따른:
- PDO 피드백 데이터 동작
- 배열 접근 안전성
- 초기화 오류 가능성
- 타임아웃 감지 동작

---

## 2. 현재 설정

**파일**: `main.h` (Line 117)

```c
#define NUM_OF_MOTOR 	2
```

**현재 상태**: 2개 모터 운영 (포항지사 테스트 환경 고려. 기존 사용표준은 3개)

---

## 3. NUM_OF_MOTOR에 따른 PDO 피드백 분석

### 3.1 모터 배열 선언 및 크기

**파일**: `main.h` (Line 120-121)

```c
extern Motor*        motor[NUM_OF_MOTOR];
extern GSA56_StateMachine_t axis_sm[NUM_OF_MOTOR];
```

**현재 메모리 할당** (NUM_OF_MOTOR = 2):
```
motor[]        : [motor[0], motor[1]]        // 2개 포인터 (크기: 16 bytes)
axis_sm[]      : [axis_sm[0], axis_sm[1]]    // 2개 구조체 (크기: 2 × 128 bytes ≈ 256 bytes)
ctrl_cmd[]     : [ctrl_cmd[0], ctrl_cmd[1]]  // 2개 명령어 (크기: 2 × 20 bytes = 40 bytes)
axis_state[]   : [없음]                        // 전역 배열 아님
```

### 3.2 TxPDO 피드백 데이터 매핑

**파일**: `main.c` (Line 563-635)

#### NUM_OF_MOTOR = 2일 때 TxPDO 동작

| 모터 | 조건 | 실행 | 결과 |
|------|------|------|------|
| Motor 1 | `if(NUM_OF_MOTOR >= 1)` ✓ | 실행 | 실제 값 전송 |
| Motor 2 | `if(NUM_OF_MOTOR >= 2)` ✓ | 실행 | 실제 값 전송 |
| Motor 3 | `if(NUM_OF_MOTOR >= 3)` ✗ | 스킵 | 기본값 0x0040 전송 |

**코드 흐름** (NUM_OF_MOTOR = 2):

```c
void update_TxPDO(void)
{
    // Motor 1
    if(NUM_OF_MOTOR >= 1)  // 2 >= 1 ✓ TRUE
    {
        StatusWord0x6041.StatusWord = GSA56_SM_GetStatusWord(&axis_sm[0]);  ✓
        PositionActualValue0x6064.PositionActualValue = (int32_t)(Motor_getPosition(motor[0]) * 10000.0f);  ✓
        // ... 나머지 데이터 ...
    }
    
    // Motor 2
    if(NUM_OF_MOTOR >= 2)  // 2 >= 2 ✓ TRUE
    {
        StatusWord0x6441.StatusWord = GSA56_SM_GetStatusWord(&axis_sm[1]);  ✓
        PositionActualValue0x6464.PositionActualValue = (int32_t)(Motor_getPosition(motor[1]) * 10000.0f);  ✓
        // ... 나머지 데이터 ...
    }
    
    // Motor 3
    if(NUM_OF_MOTOR >= 3)  // 2 >= 3 ✗ FALSE
    {
        // 코드 전혀 실행 안 됨
    }
    else
    {
        StatusWord0x6841.StatusWord = SW_SWITCH_ON_DISABLED;  // 0x0040
        PositionActualValue0x6864.PositionActualValue = 0;
        // ... 모두 기본값 (0 또는 0x0040) ...
    }
}
```

**결론**: ✅ **NUM_OF_MOTOR = 2일 때 Motor 1, 2만 실제 값 전송, Motor 3은 기본값**

---

### 3.3 RxPDO 명령어 처리

**파일**: `main.c` (Line 470-550)

#### NUM_OF_MOTOR = 2일 때 RxPDO 동작

| 모터 | 조건 | 실행 | 결과 |
|------|------|------|------|
| Motor 1 | `if(NUM_OF_MOTOR >= 1)` ✓ | 실행 | 명령어 처리 |
| Motor 2 | `if(NUM_OF_MOTOR >= 2)` ✓ | 실행 | 명령어 처리 |
| Motor 3 | `if(NUM_OF_MOTOR >= 3)` ✗ | 스킵 | 명령어 무시 |

```c
void update_RxPDO(void)
{
    // Motor 1 처리
    if(NUM_OF_MOTOR >= 1)  // TRUE
    {
        GSA56_SM_ProcessControlWord(&axis_sm[0], ControlWord0x6040.ControlWord);  ✓
        ctrl_cmd[0].q  = (float)(TargetPosition0x607A.TargetPosition / 10000.0f);  ✓
        // ...
    }
    
    // Motor 2 처리
    if(NUM_OF_MOTOR >= 2)  // TRUE
    {
        GSA56_SM_ProcessControlWord(&axis_sm[1], ControlWord0x6440.ControlWord);  ✓
        ctrl_cmd[1].q  = (float)TargetPosition0x647A.TargetPosition / 10000.0f;  ✓
        // ...
    }
    
    // Motor 3 처리
    if(NUM_OF_MOTOR >= 3)  // FALSE
    {
        // 코드 실행 안 됨 - Motor 3 명령어 무시
    }
}
```

**결론**: ✅ **NUM_OF_MOTOR = 2일 때 Motor 1, 2 명령어만 처리, Motor 3 무시**

---

## 4. 배열 접근 안전성 분석

### 4.1 현재 코드의 안전성

#### Motor 초기화 (안전함)

**파일**: `main.c` (Line 411-415)

```c
for(int i=0; i<NUM_OF_MOTOR; i++)  // 0, 1만 루프
{
    motor[i] = Motor_init(DM4310_48V, /*SlaveID=*/0x01+i, /*MasterID=*/0x11);
    //         motor[0], motor[1]만 할당
    MotorControl_addMotor(motor_ctrl, motor[i]);
}
```

**접근 범위**: `motor[0]`, `motor[1]` ✅

#### State Machine 초기화 (안전함)

**파일**: `main.c` (Line 421-424)

```c
for(int i=0; i<NUM_OF_MOTOR; i++)  // 0, 1만 루프
{
    GSA56_SM_Init(&axis_sm[i], motor[i], motor_ctrl);
    //              axis_sm[0], axis_sm[1]만 초기화
}
```

**접근 범위**: `axis_sm[0]`, `axis_sm[1]` ✅

#### 메인 루프 - 타임아웃 증가 (안전함)

**파일**: `main.c` (Line 441-447)

```c
void Motor_UpdateCanTimeout(void)
{
    for(int id = 0; id < NUM_OF_MOTOR; id++)  // 0, 1만 루프
    {
        if(motor[id] != NULL)
        {
            motor[id]->can_rx_timeout_cnt++;  // motor[0], motor[1]만 접근
        }
    }
}
```

**접근 범위**: `motor[0]`, `motor[1]` ✅

#### State Machine 업데이트 (안전함)

**파일**: `main.c` (Line 566-569)

```c
for(int id = 0; id < NUM_OF_MOTOR; id++)  // 0, 1만 루프
{
    GSA56_SM_Update(&axis_sm[id]);  // axis_sm[0], axis_sm[1]만 업데이트
}
```

**접근 범위**: `axis_sm[0]`, `axis_sm[1]` ✅

#### 메인 루프 - 모터 제어 (안전함)

**파일**: `main.c` (Line 265-281)

```c
for(int id=0; id<NUM_OF_MOTOR; id++)  // 0, 1만 루프
{
    if(GSA56_SM_IsOperationEnabled(&axis_sm[id]))  // axis_sm[0], axis_sm[1]만 확인
    {
        controlMIT(motor_ctrl, motor[id], ...);  // motor[0], motor[1]만 제어
    }
    else
    {
        refresh_motor_status(motor_ctrl, motor[id]);  // motor[0], motor[1]만 업데이트
    }
}
```

**접근 범위**: `axis_sm[0-1]`, `motor[0-1]` ✅

### 4.2 잠재적 위험

#### ❌ 위험 1: Global 배열 초기화 누락

**파일**: `main.c` (Line 106-110)

```c
CONTROL_MODE ctrl_mode[NUM_OF_MOTOR] ={CM_DISABLED,CM_DISABLED,CM_DISABLED},
            rx_ctrl_mode[NUM_OF_MOTOR] ={CM_DISABLED,CM_DISABLED,CM_DISABLED};

MIT_COMMAND ctrl_cmd[NUM_OF_MOTOR];
```

**문제 분석**:

NUM_OF_MOTOR 변경 시:
- NUM_OF_MOTOR = 1: `ctrl_mode[0], ctrl_mode[1], ctrl_mode[2]` 초기화 (오버플로우!)
- NUM_OF_MOTOR = 2: `ctrl_mode[0], ctrl_mode[1], ctrl_mode[2]` 초기화 (오버플로우!)
- NUM_OF_MOTOR = 3: `ctrl_mode[0], ctrl_mode[1], ctrl_mode[2]` 초기화 ✓ 정상

**위험도**: 🔴 **중대** - 버퍼 오버플로우 가능

**해결 방안**:

```c
// 현재 (위험)
CONTROL_MODE ctrl_mode[NUM_OF_MOTOR] ={CM_DISABLED,CM_DISABLED,CM_DISABLED};

// 수정 필요
CONTROL_MODE ctrl_mode[NUM_OF_MOTOR];
for(int i = 0; i < NUM_OF_MOTOR; i++) {
    ctrl_mode[i] = CM_DISABLED;
}
```

---

#### ❌ 위험 2: ctrl_cmd 배열 초기화

**파일**: `main.c` (Line 110)

```c
MIT_COMMAND ctrl_cmd[NUM_OF_MOTOR];
```

**현재**: `memset` 또는 명시적 초기화 없음
**문제**: 쓰레기 값으로 시작할 가능성

**위험도**: 🟡 **중간** - 첫 루프 사이클에서 비정상 명령어 가능

---

#### ⚠️ 위험 3: Debug 출력에서 하드코딩된 모터 수

**파일**: `main.c` (Line 313-328)

```c
#else  // NUM_OF_MOTOR >= 3
    SEGGER_RTT_printf(0,"[%06d]q[%6d %6d %6d]...",
        cnt,
        (int32_t)(Motor_getPosition(motor[0]) * 10000.0f),
        (int32_t)(Motor_getPosition(motor[1]) * 10000.0f),
        (int32_t)(Motor_getPosition(motor[2]) * 10000.0f),  // ← motor[2] 강제 접근!
        ...
    );
#endif
```

**문제**: NUM_OF_MOTOR = 2일 때도 `motor[2]` 접근 시도
**결과**: 초기화되지 않은 포인터 역참조 → **크래시 가능**

**위험도**: 🔴 **중대** - 실행 시 크래시

---

## 5. NUM_OF_MOTOR 값별 동작 분석

### 5.1 NUM_OF_MOTOR = 1

| 항목 | 동작 |
|------|------|
| 모터 초기화 | motor[0]만 초기화 ✓ |
| TxPDO | Motor 1만 전송, Motor 2, 3은 기본값 ✓ |
| RxPDO | Motor 1만 처리, Motor 2, 3 무시 ✓ |
| 타임아웃 | motor[0]만 감시 ✓ |
| **Debug 출력** | **motor[1], motor[2] 접근 시도 → 크래시** ❌ |
| ctrl_mode[] | 초기화 범위 초과 (3개 초기화) ❌ |

### 5.2 NUM_OF_MOTOR = 2 (현재 설정)

| 항목 | 동작 |
|------|------|
| 모터 초기화 | motor[0], motor[1] 초기화 ✓ |
| TxPDO | Motor 1, 2 전송, Motor 3은 기본값 ✓ |
| RxPDO | Motor 1, 2 처리, Motor 3 무시 ✓ |
| 타임아웃 | motor[0], motor[1] 감시 ✓ |
| **Debug 출력** | **motor[2] 접근 시도 → 크래시** ❌ |
| ctrl_mode[] | 초기화 범위 초과 (3개 초기화) ❌ |

### 5.3 NUM_OF_MOTOR = 3

| 항목 | 동작 |
|------|------|
| 모터 초기화 | motor[0], motor[1], motor[2] 초기화 ✓ |
| TxPDO | Motor 1, 2, 3 전송 ✓ |
| RxPDO | Motor 1, 2, 3 처리 ✓ |
| 타임아웃 | motor[0], motor[1], motor[2] 감시 ✓ |
| Debug 출력 | 정상 작동 ✓ |
| ctrl_mode[] | 초기화 범위 정확 ✓ |

---

## 6. 오류 분석 및 심각도 평가

### 🔴 심각한 오류

#### 오류 1: Debug 출력 버퍼 오버플로우

**파일**: `main.c` (Line 313-328)

**발생 조건**: NUM_OF_MOTOR < 3일 때 실행

**증상**:
```
motor[2]은 초기화되지 않은 포인터
Motor_getPosition(motor[2])는 NULL 포인터 역참조
→ 시스템 크래시 (Hard Fault)
```

**심각도**: 🔴 **즉시 수정 필요**

**수정 방법**:

```c
// 현재 (위험)
#else  // NUM_OF_MOTOR >= 3
    SEGGER_RTT_printf(0,"[%06d]q[%6d %6d %6d]...",
        (int32_t)(Motor_getPosition(motor[0]) * 10000.0f),
        (int32_t)(Motor_getPosition(motor[1]) * 10000.0f),
        (int32_t)(Motor_getPosition(motor[2]) * 10000.0f),  // ❌ 위험
        ...
    );
#endif

// 수정 필요
#elif NUM_OF_MOTOR == 2
    SEGGER_RTT_printf(0,"[%06d]q[%6d %6d]dq[%6d %6d]t[%6d %6d]"
                        "T[%4d %4d]s[%2d %2d]to[%3d %3d]t_l:%5d\n",
        cnt,
        (int32_t)(Motor_getPosition(motor[0]) * 10000.0f),
        (int32_t)(Motor_getPosition(motor[1]) * 10000.0f),
        (int32_t)(Motor_getVelocity(motor[0]) * 10000.0f),
        (int32_t)(Motor_getVelocity(motor[1]) * 10000.0f),
        (int32_t)(Motor_getTorque(motor[0]) * 1000.0f),
        (int32_t)(Motor_getTorque(motor[1]) * 1000.0f),
        (int)(motor[0]->temp),
        (int)(motor[1]->temp),
        motor[0]->status,
        motor[1]->status,
        (int)(motor[0]->can_rx_timeout_cnt),
        (int)(motor[1]->can_rx_timeout_cnt),
        (int)(time));
#endif
```

---

#### 오류 2: ctrl_mode[] 배열 초기화 오버플로우

**파일**: `main.c` (Line 106-107)

**발생 조건**: 컴파일 시점

```c
// NUM_OF_MOTOR = 1일 때
CONTROL_MODE ctrl_mode[1] = {CM_DISABLED, CM_DISABLED, CM_DISABLED};
//           [0]          [1]불법!     [2]불법!
```

**증상**:
- 컴파일 경고: "excess elements in array initializer"
- 스택 메모리 오염 (인접 변수 덮어쓰기)

**심각도**: 🔴 **중대** (컴파일 타임 검출 가능)

**수정 방법**:

```c
// 수정 필요
CONTROL_MODE ctrl_mode[NUM_OF_MOTOR];
CONTROL_MODE rx_ctrl_mode[NUM_OF_MOTOR];

// init_motor()에서 초기화
for(int i = 0; i < NUM_OF_MOTOR; i++) {
    ctrl_mode[i] = CM_DISABLED;
    rx_ctrl_mode[i] = CM_DISABLED;
}
```

---

### 🟡 중간 오류

#### 오류 3: ctrl_cmd[] 미초기화

**파일**: `main.c` (Line 110)

**발생 조건**: 부팅 직후 첫 루프

**증상**:
```
ctrl_cmd[0], ctrl_cmd[1]에 쓰레기 값
첫 사이클에 이상한 명령어 전송 가능
```

**심각도**: 🟡 **중간** (초기화 후 정상화)

**수정 방법**:

```c
// init_motor()에서 추가
for(int i = 0; i < NUM_OF_MOTOR; i++) {
    ctrl_cmd[i].q = 0.0f;
    ctrl_cmd[i].v = 0.0f;
    ctrl_cmd[i].t = 0.0f;
    ctrl_cmd[i].kp = 0.0f;
    ctrl_cmd[i].kd = 0.0f;
}
```

---

## 7. 안전성 결론

### ✅ 잘 구현된 부분

1. **NUM_OF_MOTOR 기반 조건부 처리** ✓
   - TxPDO, RxPDO에서 `if(NUM_OF_MOTOR >= n)` 사용
   - 미사용 모터는 기본값으로 설정

2. **초기화 루프** ✓
   - Motor 초기화: `for(i < NUM_OF_MOTOR)`
   - State Machine 초기화: `for(i < NUM_OF_MOTOR)`
   - 타임아웃 증가: `for(i < NUM_OF_MOTOR)`

3. **State Machine 업데이트** ✓
   - `for(id < NUM_OF_MOTOR)` 사용
   - 배열 접근 범위 안전

---

### ❌ 수정 필요한 부분

| 우선순위 | 문제 | 심각도 | 위치 |
|---------|------|--------|------|
| 1 | Debug 출력 버퍼 오버플로우 | 🔴 크래시 | main.c:313-328 |
| 2 | ctrl_mode[] 초기화 오버플로우 | 🔴 메모리 오염 | main.c:106-107 |
| 3 | ctrl_cmd[] 미초기화 | 🟡 쓰레기 값 | main.c:110 |

---

## 8. 권장사항

### 단기 (긴급)

```c
// 현재 (NUM_OF_MOTOR = 2) 사용 시
// 1. Debug 출력에서 #else → #elif NUM_OF_MOTOR == 2 변경
// 2. motor[2] 접근 제거
```

### 중기 (개선)

```c
// main.c init_motor()에 추가
void init_motor(void)
{
    // ... 기존 코드 ...
    
    // Array 초기화
    for(int i = 0; i < NUM_OF_MOTOR; i++) {
        ctrl_mode[i] = CM_DISABLED;
        rx_ctrl_mode[i] = CM_DISABLED;
        ctrl_cmd[i].q = 0.0f;
        ctrl_cmd[i].v = 0.0f;
        ctrl_cmd[i].t = 0.0f;
        ctrl_cmd[i].kp = 0.0f;
        ctrl_cmd[i].kd = 0.0f;
    }
}
```

### 장기 (구조 개선)

```c
// Debug 출력 동적화
#if NUM_OF_MOTOR == 1
    // 1개 모터 포맷
#elif NUM_OF_MOTOR == 2
    // 2개 모터 포맷
#else  // NUM_OF_MOTOR >= 3
    // 3개 모터 포맷
#endif
```

---

## 9. 현재 상태 (NUM_OF_MOTOR = 2)

### ✅ 정상 작동

- Motor 1, 2 초기화 ✓
- TxPDO에서 Motor 1, 2 값 전송 ✓
- RxPDO에서 Motor 1, 2 명령 처리 ✓
- 타임아웃 감지 (Motor 1, 2) ✓

### ⚠️ 주의사항

- **Debug 출력 비활성화 권장** (또는 motor[2] 접근 제거)
- ctrl_mode[], ctrl_cmd[] 초기화 권장

---

**작성일**: 2026-02-11  
**버전**: V4_1  
**현재 설정**: NUM_OF_MOTOR = 2
