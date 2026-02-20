# GSA56 / Endtool 펌웨어 버전 분석 보고서

작성일: 2026-02-11  
분석 대상: WS_GSA56_Interface 폴더의 펌웨어 개발 프로젝트들

---

## 📊 버전별 요약 표

| 버전 | 릴리스 상태 | 대상 | 주요 특징 | 코드량 | 평가 |
|------|----------|------|---------|--------|------|
| **V1** | 레거시 | NRMK Indy | N/P 그리퍼 제어 | 4,147 줄 | ⚫ 레거시 |
| **V2** | 레거시 | NRMK Indy | N/P 그리퍼 제어 | 4,224 줄 | ⚫ 레거시 |
| **V2_1** | 개념 | NRMK Indy | CiA402 상태머신 추가 | 4,529 줄 | 🔵 개념단계 |
| **V2_2** | 초기 | NRMK Indy | 경량화 | 3,880 줄 | 🟢 초기개발 |
| **V3** | 안정 | Endtool 3축 | CiA402 상태머신, MIT 제어 | 4,544 줄 | 🟡 안정화 |
| **V3_1** | 안정 | Endtool 3축 | V3 개선/최적화 | 4,563 줄 | 🟡 안정화 |
| **V4** | 직전 | Endtool 3축 | CiA402 표준화, PDO 정렬 | 4,456 줄 | 🟠 직전 |
| **V4_1** | 현재 | Endtool 3축 | DI/DO 통합, 표준 완성 | 4,502 줄 | 🔴 현재활용 |

---

## 🔍 버전별 상세 분석

### 1️⃣ **V1 & V2: 레거시**

**특징:**
- PDO 기반 통신만 지원 (CAN 메시지 기반)
- CiA402 상태머신 없음
- 간단한 제어 로직

**파일 구조:**
```
main.c (831줄)
├─ NRMK_Indy_ToolObjects.h (SSC 생성)
├─ 직접 PDO 처리
└─ 상태관리 X
```

**기능:**
- N 그리퍼 제어 (폐쇄형)
- P 그리퍼 제어 (개방형)
- 기본적인 위치/토크 제어

**평가:** ⚫ **레거시** - 더 이상 유지보수 안 함

---

### 2️⃣ **V2_1: CiA402 상태머신 도입 (개념 검증)**

**특징:**
- **첫 번째로 CiA402 상태머신 도입**
- gsa56_state_machine.c/h 새로 작성
- NRMK Indy 플랫폼 유지
- 코드 분리 시작

**파일 구조:**
```
main.c (737줄)
├─ gsa56_state_machine.c (NEW)
├─ gsa56_state_machine.h (NEW)
└─ 상태머신 로직 분리
```

**주요 추가 기능:**
- 상태머신 기반 제어 (NOT_READY → SWITCH_ON → ENABLED 등)
- ControlWord/StatusWord 처리
- 자동 상태 전환

**평가:** 🔵 **개념단계** - 상태머신 도입 초기, 검증 완료

---

### 3️⃣ **V2_2: 경량화 버전 (초기 개발)**

**특징:**
- V2.1의 경량화 버전
- **NRMK Indy 최종 버전**
- 코드 최소화 (3,880줄 - 가장 작음)
- 불필요한 기능 제거

**파일 구조:**
```
main.c (696줄)  ← 가장 짧음
└─ 필수 기능만 포함
```

**제거된 기능:**
- 고급 진단 기능
- 복잡한 상태 처리

**평가:** 🟢 **초기개발** - Endtool 전환 전 마지막 NRMK 버전

---

### 4️⃣ **V3 & V3_1: Endtool 3축 전환 (안정화)**

**특징:**
- **NRMK Indy → Endtool 3축 전환**
- 3개 모터 독립 제어
- MIT 제어 (위치+속도+토크 동시)
- 완전한 CiA402 상태머신

**파일 구조:**
```
main.c (746줄)
├─ gsa56_state_machine.c (개선)
├─ Endtool-3axisObjects.h (SSC 생성)
├─ 3축 MIT 제어 로직
└─ CAN 통신 (3 모터)
```

**V3_1 개선사항:**
- V3 대비 미세한 최적화
- 코드 정리 및 주석 보강
- 안정성 개선

**주요 기능:**
```cpp
// 3축 MIT 제어
MIT_COMMAND ctrl_cmd[NUM_OF_MOTOR];
// ├─ q (위치)
// ├─ v (속도)
// ├─ t (토크)
// ├─ kp (비례 게인)
// └─ kd (미분 게인)

// CiA402 상태머신 (축별)
AXIS_CIA402 axis_cia402[NUM_OF_AXIS];
```

**평가:** 🟡 **안정화** - 제품 초기 버전, 충분한 안정성

---

### 5️⃣ **V4: 표준화 및 정렬 (직전)**

**특징:**
- **CiA402 표준 완전 준수**
- PDO 구조 재설계
- Object Index 표준화 (0x6040, 0x607A, 등)
- 코드 정렬 및 최적화

**파일 구조:**
```
main.c (661줄)  ← 가장 짧음 (최적화)
├─ gsa56_state_machine.c (표준화)
├─ Endtool-3axisObjects.h (CiA402 표준)
└─ update_RxPDO() / update_TxPDO() 함수화
```

**주요 변화:**
- **RxPDO (PC → Board) 표준화**
  ```
  Motor 1 (0x60XX)
  ├─ 0x6040: ControlWord1
  ├─ 0x607A: TargetPosition1
  ├─ 0x60FF: TargetVelocity1
  ├─ 0x6071: TargetTorque1
  ├─ 0x6060: ModesOfOperation1
  ├─ 0x60FE:1: Kp1
  └─ 0x60FE:2: Kd1
  
  Motor 2 (0x64XX)  ← 동일 패턴
  Motor 3 (0x68XX)  ← 동일 패턴
  ```

**개선:**
- SSER 마스터와의 호환성 향상
- 펌웨어 업데이트 용이
- 다른 EtherCAT 마스터와도 호환 가능

**평가:** 🟠 **직전버전** - 표준화 완료, 프로덕션 준비 완료

---

### 6️⃣ **V4_1: 최종 완성 (현재 활용)**

**특징:**
- **V4 기반 DI/DO 통합**
- Digital Input/Output PDO 추가
- 펌웨어 완성도 최고
- **SSER_v0.2 프로젝트와 호환**
- CAN 통신 time out 시 fault 상태 전환

**파일 구조:**
```
main.c (732줄)
├─ gsa56_state_machine.c (완성)
├─ Endtool-3axisObjects.h (DI/DO 추가)
├─ update_RxPDO() (DO 처리)
└─ update_TxPDO() (DI 처리)
```

**새로운 기능:**

**RxPDO 추가:**
```cpp
int32_t DO;  // 0x60A1:1 - Digital Output (LED)
```

**TxPDO 추가:**
```cpp
int32_t DI;  // 0x60A0:1 - Digital Input (Button)
```

**update_RxPDO() 함수:**
```cpp
// DO 비트별 처리
if(DO_rx & 0x01) CN1_DO1_ON();  // LED1
if(DO_rx & 0x02) CN1_DO2_ON();  // LED2
if(DO_rx & 0x04) CN2_DO1_ON();  // LED3
if(DO_rx & 0x08) CN2_DO2_ON();  // LED4
```

**update_TxPDO() 함수:**
```cpp
// DI 비트별 수집
digital_input = 0;
if (XMC_GPIO_GetInput(CN1_DI1_Pin)) sbi(digital_input, 0);
if (XMC_GPIO_GetInput(CN1_DI2_Pin)) sbi(digital_input, 1);
if (XMC_GPIO_GetInput(CN2_DI1_Pin)) sbi(digital_input, 2);
if (XMC_GPIO_GetInput(CN2_DI2_Pin)) sbi(digital_input, 3);
```

**평가:** 🔴 **현재활용** - SSER 프로젝트 기반 버전, 적극 권장

---

## 개발 과정

```
V1/V2 (dmcan을 통한 모터 제어 검증)
    ↓
V2_1 (CiA402 상태머신 도입)
    ↓
V2_2 (경량화)
    ↓
V3/V3_1 (Endtool 3축 전환, 안정화)
    ↓
V4 (CiA402 표준 완전 준수)
    ↓
V4_1 (DI/DO 통합, CAN time out 상태 검증, 최종 완성)
```

---

## 🎯 개발 정도 분류

### ⚫ **레거시 (V1, V2)**
- **상태:** 유지보수 중단
- **대상:** NRMK Indy
- **특징:** CiA402 없음, 단순 PDO
- **사용:** 권장하지 않음

### 🔵 **개념단계 (V2_1)**
- **상태:** 개념 검증 완료
- **특징:** CiA402 상태머신 초도 도입
- **평가:** 작동 가능하나 최적화 필요
- **사용:** 초기개발용

### 🟢 **초기개발 (V2_2)**
- **상태:** 초기 개발 완료
- **특징:** 경량화.
- **평가:** 안정적이나 제한적
- **사용:** state 검증용

### 🟡 **안정화 (V3, V3_1)**
- **상태:** 안정 단계
- **대상:** Endtool 3축 초기 버전
- **특징:** 완전한 CiA402, MIT 제어
- **평가:** 제품 수준
- **사용:** 프로덕션 가능

### 🟠 **최신버전 (V4)**
- **상태:** 최신 개발 완료
- **특징:** 표준화, 최적화
- **평가:** 고품질
- **사용:** 권장

### 🔴 **현재활용 (V4_1)**
- **상태:** 현재 활용 중
- **특징:** DI/DO 통합, CAN 통신 Time Out Fault 구현.
- **평가:** 최종 완성본
- **사용:** **강력 권장** 

---

## 주의사항
- GSA56 모터 자체 CAN 통신 단에서 **피드백 출력 단위는 Rad, Rad/s, Nm** 이다.
- 해당 피드백에 대해서 이더캣 pdo로 파싱하는 과정에서 가장 최신 수정 버전은 8.0으로 **10^5 Rad , 10^5 Rad/s, 10^3 Nm 로 스케일링되어 출력**되기 때문에 이를 이더캣으로 받은 직후 **/10^5 과 /10^3을 통해 단위 변환**을 확실하게 수행해야 한다.
- 위 사항은 현재 QDD의 Endtool Board에 심겨져 있는 펌웨어 기준이며 현재 폴더 내부 V4_1의 경우 **10^4 Rad , 10^4 Rad/s, 10^3 Nm 로 스케일링되어 출력**되도록 되어있으니 해당 부분 꼭 확인하여 개발 진행 바람.
