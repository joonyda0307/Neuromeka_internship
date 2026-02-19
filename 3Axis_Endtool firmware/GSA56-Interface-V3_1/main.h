#ifndef _MAIN_H_
#define _MAIN_H_

#include "xmc_uart.h"
#include "xmc_gpio.h"
#include "xmc_usic.h"
#include <xmc_vadc.h>
#include <xmc_scu.h>
#include "dmcan.h"

#include "m95m02_eeprom.h"
#include "SSC/Src/Endtool-3axis.h"
#include "SSC/Src/Endtool-3axisObjects.h"
#include "gsa56_state_machine.h"


/****************************************************************
* MACROS AND DEFINES
***************************************************************/

#define U_G_LED		P5_9	//User green LED
#define U_R_LED		P5_8	//User red LED

#define LED1 U_G_LED
#define LED2 U_R_LED

#define DINB_1P		P8_0
#define DINB_1N		P8_1
#define DINB_2P		P8_2
#define DINB_2N		P8_3

#define DOUTB_1P	P8_4
#define DOUTB_1N	P8_5
#define DOUTB_2P	P8_6
#define DOUTB_2N	P8_7

#define DINA_1P		P9_0
#define DINA_1N		P9_1
#define DINA_2P		P9_2
#define DINA_2N		P9_3

#define DOUTA_1P	P9_6
#define DOUTA_1N	P9_7
#define DOUTA_2P	P9_8
#define DOUTA_2N	P9_9



#define CN1_DI1_Pin		DINB_1P
#define CN1_DI2_Pin		DINB_2P
#define CN2_DI1_Pin		DINA_1P
#define CN2_DI2_Pin		DINA_2P

#define CN1_DO1_Pin		DOUTB_1N
#define CN1_DO2_Pin		DOUTB_2N
#define CN2_DO1_Pin		DOUTA_1P
#define CN2_DO2_Pin		DOUTA_2P


#define AIN_1		P14_0
#define AIN_2		P14_1

#define AOUT_1		P14_9
#define AOUT_2		P14_8

/* Pin P14.1 is measured and converted */
#define CHANNEL_NUMBER    (1U)
#define VADC_GROUP_PTR    (VADC_G0)

/* Register result */
#define RES_REG_NUMBER    (0)

/* ADC Conversion rate (ms) */
#define TICK_PERIOD (10U)

#define RS485_CTRL_Pin	P3_7
#define RS485_Out()		XMC_GPIO_SetOutputHigh(RS485_CTRL_Pin)
#define RS485_In()		XMC_GPIO_SetOutputLow(RS485_CTRL_Pin)


//Digital Output
//CN1
#define CN1_DO1_ON()						XMC_GPIO_SetOutputHigh(CN1_DO1_Pin)
#define CN1_DO2_ON()						XMC_GPIO_SetOutputHigh(CN1_DO2_Pin)
#define CN1_DO1_OFF()						XMC_GPIO_SetOutputLow(CN1_DO1_Pin)
#define CN1_DO2_OFF()						XMC_GPIO_SetOutputLow(CN1_DO2_Pin)
//CN2
#define CN2_DO1_ON()						XMC_GPIO_SetOutputHigh(CN2_DO1_Pin)
#define CN2_DO2_ON()						XMC_GPIO_SetOutputHigh(CN2_DO2_Pin)
#define CN2_DO1_OFF()						XMC_GPIO_SetOutputLow(CN2_DO1_Pin)
#define CN2_DO2_OFF()						XMC_GPIO_SetOutputLow(CN2_DO2_Pin)



#define TEST_Pin		P1_0
#define IN_TEST_Pin		P3_7

#define LED_MODE_NONE				0x00
#define LED_MODE_RED_BLINK			0x01
#define LED_MODE_RED_SOLID			0x02
#define LED_MODE_GREEN_BLINK		0x03
#define LED_MODE_GREEN_SOLID		0x04
#define LED_MODE_BLUE_BLINK			0x05
#define LED_MODE_BLUE_SOLID			0x06
#define LED_MODE_YELLOW_BLINK		0x07
#define LED_MODE_YELLOW_SOLID		0x08

#define LED_MODE_USER_DEF			0xAA	//user specify each color part

#define LED_DEFAULT_BRIGHTNESS		30
#define LED_DEFAULT_BLINK_DELAY		20

#define LED_MODE_DEFAULT			LED_MODE_RED_BLINK

void process_app(TOBJ7000 *OUT_GENERIC, TOBJ6000 *IN_GENERIC);


#define NUM_OF_MOTOR 	3

extern MotorControl* motor_ctrl;
extern Motor*        motor[NUM_OF_MOTOR];
extern GSA56_StateMachine_t axis_sm[NUM_OF_MOTOR];

// 시스템 초기화 및 메인 루프
void SystemInit(void);
void AppLoop(void);


#endif
