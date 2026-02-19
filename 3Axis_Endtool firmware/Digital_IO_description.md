## V4_1 펌웨어 DI/DO 처리 흐름
**기준 버전:** GSA56-Interface-V4_1
 **개요**
- **Digital Input (DI)**: 보드의 버튼/스위치 상태를 PC로 전송
- **Digital Output (DO)**: PC에서 보드의 LED를 제어

| 방향 | Object Index | 크기 | 설명 |
|------|--------------|------|------|
| Board → PC | 0x60A0:1 | 32bit | Digital Input (버튼 상태) |
| PC → Board | 0x60A1:1 | 32bit | Digital Output (LED 제어) |
---
### 1. Digital Output (DO) - PC → Board

**비트 매핑**

| 비트 | 마스크 | 커넥터 | 핀 이름 | GPIO |
|------|--------|--------|---------|------|
| Bit 0 | 0x01 | CN1 | DO1 | DOUTB_1N |
| Bit 1 | 0x02 | CN1 | DO2 | DOUTB_2N |
| Bit 2 | 0x04 | CN2 | DO1 | DOUTA_1P |
| Bit 3 | 0x08 | CN2 | DO2 | DOUTA_2P |

**펌웨어 처리 코드**

```c
// main.c - update_RxPDO()
DO_rx = DigitalOutput0x60A1.DO;
if(DO_rx & 0x01) CN1_DO1_ON();  else CN1_DO1_OFF();
if(DO_rx & 0x02) CN1_DO2_ON();  else CN1_DO2_OFF();
if(DO_rx & 0x04) CN2_DO1_ON();  else CN2_DO1_OFF();
if(DO_rx & 0x08) CN2_DO2_ON();  else CN2_DO2_OFF();
```

**PC 애플리케이션 사용 예시**
```c
ecs_et.rx_pdo.DO = 0x01;  // CN1_DO1 ON
ecs_et.rx_pdo.DO = 0x02;  // CN1_DO2 ON
ecs_et.rx_pdo.DO = 0x03;  // CN1_DO1 + CN1_DO2 ON
ecs_et.rx_pdo.DO = 0x00;  // 전체 OFF
```


### 2. Digital Input (DI) - Board → PC

**비트 매핑**

| 비트 | 마스크 | 커넥터 | 핀 이름 | GPIO |
|------|--------|--------|---------|------|
| Bit 0 | 0x01 | CN1 | DI1 | DINB_1P |
| Bit 1 | 0x02 | CN1 | DI2 | DINB_2P |
| Bit 2 | 0x04 | CN2 | DI1 | DINA_1P |
| Bit 3 | 0x08 | CN2 | DI2 | DINA_2P |

**펌웨어 처리 코드**

```c
// main.c - update_TxPDO()
digital_input = 0;
if (XMC_GPIO_GetInput(CN1_DI1_Pin)) sbi(digital_input, 0);
if (XMC_GPIO_GetInput(CN1_DI2_Pin)) sbi(digital_input, 1);
if (XMC_GPIO_GetInput(CN2_DI1_Pin)) sbi(digital_input, 2);
if (XMC_GPIO_GetInput(CN2_DI2_Pin)) sbi(digital_input, 3);
DigitalInput0x60A0.DI = digital_input;
```

**PC 애플리케이션 사용 예시**
```c
uint32_t switch_input = ecs_et.tx_pdo.DI;
if (switch_input & 0x01) { /* CN1_DI1 버튼 눌림 */ }
if (switch_input & 0x02) { /* CN1_DI2 버튼 눌림 */ }
if (switch_input & 0x04) { /* CN2_DI1 버튼 눌림 */ }
if (switch_input & 0x08) { /* CN2_DI2 버튼 눌림 */ }
```

---
### 3. SSER_v0.2 적용 예시

**버튼으로 FREE/STOP 모드 전환**
```c
// main.cpp - while 루프 내부
// DI 읽기
switch_input = ecs_et.tx_pdo.DI;
if (switch_input != switch_input_pre)
{
    if (switch_input & 0x04)       // CN2_DI1 → FREE 모드
    {
        free_to_move = true;
        is_mode_changed = true;
    }
    else if (switch_input & 0x08)  // CN2_DI2 → STOP 모드
    {
        free_to_move = false;
        is_mode_changed = true;
    }
    else if (switch_input & 0x01)  // CN1_DI1 → 리셋
    {
        // 서보 리셋 처리
    }
}
switch_input_pre = switch_input;
// 모드에 따른 LED 출력
if (free_to_move)
    ecs_et.rx_pdo.DO = 0x01;  // CN1_DO1 ON (FREE 표시)
else
    ecs_et.rx_pdo.DO = 0x02;  // CN1_DO2 ON (STOP 표시)
