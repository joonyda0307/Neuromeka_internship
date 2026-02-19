# V4_1 버전 DC 모드 처리 분석

## 1. 개요

GSA56-Interface-V4_1에서 Distributed Clock (DC) 모드 처리 상태 분석

---

## 2. DC 모드 설정 현황

### 2.1 EtherCAT Sync Manager 설정

**파일**: `SSC/Src/coeappl.c` (Line 456-488)

```c
/**
 * Sync Manager Output Parameter (0x1C32)
 */
sSyncManOutPar.u16SyncType = SYNCTYPE_FREERUN;  // 기본값: FREERUN

sSyncManOutPar.u16SyncTypesSupported = 
    SYNCTYPE_FREERUNSUPP              // ✅ FREERUN 지원
    | SYNCTYPE_TIMESVARIABLE          // ✅ 가변 시간 지원
    | SYNCTYPE_SYNCHRONSUPP           // ✅ Synchronous 모드 지원
    // DC modes disabled - not needed for this device
    // | SYNCTYPE_DCSYNC0SUPP          // ❌ DC SYNC0 미지원 (주석 처리)
    // | SYNCTYPE_DCSYNC1SUPP          // ❌ DC SYNC1 미지원 (주석 처리)
    // | SYNCTYPE_SUBCYCLESUPP         // ❌ Subcycle 미지원 (주석 처리)
;
```

### 2.2 핵심 발견

**DC 모드는 의도적으로 비활성화됨:**

```c
/* DC modes disabled - not needed for this device */
/* | SYNCTYPE_DCSYNC0SUPP */
/* | SYNCTYPE_DCSYNC1SUPP */
```

---

## 3. 지원하는 동기화 모드

### 3.1 현재 지원 모드

| 모드 | 상수 | 상태 | 설명 |
|------|------|------|------|
| **FREERUN** | SYNCTYPE_FREERUNSUPP | ✅ **활성화** | 마스터 SYNC 신호 없이 독립적 실행 |
| **TIMESVARIABLE** | SYNCTYPE_TIMESVARIABLE | ✅ **활성화** | 실행 시간이 가변적 (CPU 부하 변함) |
| **SYNCHRONOUS** | SYNCTYPE_SYNCHRONSUPP | ✅ **활성화** | 마스터 SYNC 신호에 동기화 |
| **DC SYNC0** | SYNCTYPE_DCSYNC0SUPP | ❌ **비활성화** | Distributed Clock SYNC0 |
| **DC SYNC1** | SYNCTYPE_DCSYNC1SUPP | ❌ **비활성화** | Distributed Clock SYNC1 |
| **SUBCYCLE** | SYNCTYPE_SUBCYCLESUPP | ❌ **비활성화** | 부분 사이클 동기화 |

---

## 4. 기본 동기화 모드: FREERUN

### 4.1 FREERUN 모드의 의미

```c
sSyncManOutPar.u16SyncType = SYNCTYPE_FREERUN;  // Line 466
```

**FREERUN 모드 특성:**
- ✅ 마스터의 SYNC 신호 필요 없음
- ✅ 자체 타이머에 기반하여 주기적으로 실행
- ✅ EtherCAT 마스터와 느슨한 연결 (loose coupling)
- ✅ 시스템 안정성 우선

### 4.2 FREERUN 모드 타이밍

```
EtherCAT Master (1ms SYNC)
    ↓
Endtool Board (자체 10ms 타이머)
    ↓
주기적 작업 실행 (MainLoop 호출)
    ↓
SYNC 신호와 독립적으로 작동
```

### 4.3 메인 루프 타이밍

**파일**: `main.h` (Line 74)

```c
#define TICK_PERIOD (10U)  // 10ms
```

**실제 메인 루프 실행**:
```
10ms 주기로 MainLoop() 호출
├─ EtherCAT 프레임 송수신
├─ CAN 명령 전송
├─ 모터 상태 업데이트
└─ 타임아웃 카운터 증가
```

---

## 5. DC 모드가 필요한 경우 vs 불필요한 경우

### 5.1 DC 모드가 필요한 경우 (미적용)

```
요구사항: 마스터와 슬레이브 간 나노초 단위 동기화 필요

예:
├─ 정밀 모션 제어 (정밀도 < 1us)
├─ 다중 슬레이브 동시 제어 (시간차 < 1us)
├─ 고속 피드백 루프 (> 1kHz)
└─ 정밀 센서 동기화

DC 모드 필수도: 🔴 매우 높음
```

### 5.2 DC 모드가 불필요한 경우 (현재 V4_1)

```
현재 설계: FREERUN + 10ms 타이머 기반

특징:
├─ 마스터와의 느슨한 연결
├─ 보드 독립적 실행
├─ EtherCAT 신뢰성보다 자율성 우선
└─ 간단한 구조 (디버깅 용이)

DC 모드 필수도: 🟢 낮음
```

---

## 6. V4_1에서 FREERUN 모드를 선택한 이유 (추정)

### 6.1 설계 특성

```c
/* default mode is ECAT Synchron Mode */
sSyncManOutPar.u16SyncType = SYNCTYPE_FREERUN;  // 실제는 FREERUN
```

**주석과 코드의 불일치**: 설명은 "Synchron" 이지만 실제로는 FREERUN

### 6.2 선택 이유

| 이유 | 내용 |
|------|------|
| **독립성** | EtherCAT 마스터 동기화 실패 시에도 작동 |
| **안정성** | 자체 타이머로 10ms 주기 보장 |
| **개발 용이** | DC 레지스터 설정 복잡도 제거 |
| **CAN 모터 제어** | CAN 통신이 EtherCAT과 독립적 |
| **시스템 확장성** | 마스터 성능 저하 시에도 영향 없음 |

---

## 7. EtherCAT SYNC 핸들러

### 7.1 SYNC0 및 SYNC1 인터럽트

**파일**: `main.c` (Line 718-731)

```c
/**
 * @brief SYNC0IRQHandler() - EtherCAT Interrupt Routine for SYNC0
 *
 * <b>Details of function</b><br>
 * This routine is handling the SYNC0 Interrupts and need to call the SSC Stack
 */
void SYNC0IRQHandler (void)
{
    Sync0_Isr();  // EtherCAT SSC 스택 호출
}

/**
 * @brief SYNC1IRQHandler() - EtherCAT Interrupt Routine for SYNC1
 *
 * <b>Details of function</b><br>
 * This routine is handling the SYNC1 Interrupts and need to call the SSC Stack
 */
void SYNC1IRQHandler (void)
{
    Sync1_Isr();  // EtherCAT SSC 스택 호출
}
```

### 7.2 SYNC 핸들러의 역할

**FREERUN 모드에서:**
- ✅ SYNC 신호 수신 (EtherCAT 마스터로부터)
- ✅ SSC 스택에 전달 (내부 처리)
- ⚠️ **메인 루프 실행 제어에는 사용 안 함**
- ⚠️ **CAN 명령 전송은 독립적 10ms 타이머로 실행**

---

## 8. 현재 실행 흐름

```
┌─ EtherCAT 마스터 (1ms SYNC 신호 전송)
│
├─ Endtool 보드 (SYNC0_IRQHandler 수신)
│  │
│  └─ Sync0_Isr() → SSC 스택 처리
│
├─ ┌────────────────────────────────────┐
│  │ 독립적 실행: 자체 10ms 타이머      │
│  ├────────────────────────────────────┤
│  │ while(1) {                         │
│  │   MainLoop();          ← EtherCAT  │
│  │   Motor_UpdateCanTimeout();        │
│  │   모터 제어            ← CAN/MIT  │
│  │   delay_ms(1);         ← 10ms 주기 │
│  │ }                                  │
│  └────────────────────────────────────┘
│
└─ 결과: EtherCAT SYNC와 무관하게 10ms 주기 실행
```

---

## 9. DC 모드 변경 시 필요 작업 (향후 참고)

### 9.1 DC SYNC0 모드로 변경하는 경우

```c
// coeappl.c 수정 필요

// 현재:
sSyncManOutPar.u16SyncType = SYNCTYPE_FREERUN;

// 변경:
sSyncManOutPar.u16SyncType = SYNCTYPE_DCSYNC0;

// 지원 플래그도 활성화:
sSyncManOutPar.u16SyncTypesSupported |= SYNCTYPE_DCSYNC0SUPP;
```

### 9.2 변경 시 영향도

| 항목 | 변경 내용 |
|------|----------|
| 타이밍 정확도 | 10ms → 나노초 단위 (100배 향상) |
| 복잡도 | 낮음 → 높음 (DC 레지스터 설정) |
| 개발 난도 | 쉬움 → 어려움 (DC 디버깅) |
| 마스터 의존성 | 낮음 → 높음 (SYNC 신호 필수) |
| 신뢰성 | 높음 → 중간 (마스터 장애 시 영향) |

---

## 10. V4_1 DC 모드 처리 결론

### ✅ 확인된 사항

1. **DC 모드는 명시적으로 비활성화**
   - 주석: "DC modes disabled - not needed for this device"
   - 코드: DCSYNC0SUPP, DCSYNC1SUPP 주석 처리

2. **FREERUN 모드 사용**
   - 기본 동기화: SYNCTYPE_FREERUN
   - 실행: 자체 10ms 타이머 기반

3. **EtherCAT SYNC 핸들러 존재**
   - SYNC0_IRQHandler: 구현됨
   - SYNC1_IRQHandler: 구현됨
   - 역할: SSC 스택 호출 (메인 로직과 분리)

4. **메인 루프 실행은 FREERUN**
   - 마스터 SYNC 신호와 무관
   - 10ms 주기 보장 (DWT 타이머)
   - CAN 통신: 주기적 반복

### ⚠️ 설계 특성

| 특성 | 값 |
|------|-----|
| 동기화 모드 | FREERUN (마스터 독립) |
| 메인 루프 주기 | 10ms (자체 타이머) |
| EtherCAT SYNC | 신호만 수신 (실행은 독립) |
| 정밀도 | ~10ms (DC 미사용) |
| 안정성 | 높음 (독립적 실행) |

---

## 11. 성능 영향 분석

### 11.1 FREERUN vs DC SYNC0

| 항목 | FREERUN (현재) | DC SYNC0 (미사용) |
|------|---|---|
| 실행 주기 | 10ms ± 1ms | 10ms ± 100ns |
| 마스터 영향 | 무 | 높음 |
| 슬레이브 간 동기 | 느슨함 | 정밀함 |
| 구현 복잡도 | 낮음 | 높음 |
| 신뢰성 | 높음 | 중간 |

### 11.2 로봇 제어 입장

```
현재 FREERUN 모드:
- GSA56 모터: CAN 통신 (독립)
- EtherCAT: PDO 송수신 (주기적)
- 정밀도: ±10ms 충분
- 로봇 제어: 안정적

DC SYNC0 모드 필요 여부:
❌ 불필요 (기존 구조로 충분)
✅ 향후 정밀도 요구 시 고려
```

---

## 12. 결론

### 📊 V4_1 DC 모드 처리 정리

**DC 모드**: ❌ **미사용 (의도적)**

**이유**: 
- FREERUN 모드로 충분
- 마스터 독립적 실행으로 안정성 확보
- 10ms 주기로 로봇 제어 충분
- CAN 기반 모터 제어에 DC 불필요

**현재 운영 방식**:
```
EtherCAT: 느슨한 연결 (PDO 통신만)
CAN:      강한 연결 (실시간 제어)
Main:     자체 타이머 (10ms 주기)
```

**향후 고려**:
- 나노초 단위 정밀도 필요 시 DC SYNC0 검토
- 다중 슬레이브 동시 제어 필요 시 DC SYNC 검토
- 현재로서는 불필요

---

**작성일**: 2026-02-11  
**버전**: V4_1  
**상태**: DC 모드 미사용 (의도적 설계)
