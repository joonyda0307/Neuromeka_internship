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

//Indy7 data saving
#define SDO_EEPROM_ECAT_STATE STATE_SAFEOP		//only in this state, data saving is accepted

///*
// * HRI_OUT0x7000 is used for read/write data
// * ILed: 			used as CSn signal 1->0
// * IGripper:		used WRD signal, 0: READ, 1: WRITE
// * LED_Mode:		used for data type (~ address)
// * FT_ConfigParam:	used as 32bit data (little-endian in cause of string - serial number)
// */
//
//#define SDO_CSn		(HRI_OUT0x7000.ILed)				// ~ CS signal
//#define SDO_WRDn	(HRI_OUT0x7000.IGripper)			// ~ Read (0) / Write (1) signal
//#define SDO_DATA	(HRI_OUT0x7000.FT_ConfigParam)		// ~ Data
//#define SDO_ADDR	(HRI_OUT0x7000.LED_Mode)			// ~ Address or data type
//#define SDO_INDEX	(HRI_OUT0x7000.LED_G)				// ~ Sub-index in case of long data (like serial number string)
//
//#define SDO_STATUS	(HRI_IN0x6000.IStatus)

#define WR_STATUS_INIT	0
#define WR_STATUS_FAIL	0xFF

//READ/WRITE mode
#define EEPROM_READ		0
#define EEPROM_WRITE	1

//data type, address
#define INDY7_SNUM_LEN_ADDR		1
#define INDY7_SNUM_DATA_ADDR	2
#define INDY7_SNUM_4B0_ADDR		3
#define INDY7_SNUM_4B1_ADDR		4
#define INDY7_SNUM_4B2_ADDR		5
#define INDY7_SNUM_4B3_ADDR		6

#define INDY7_CORE_NUM_ADDR		10
#define INDY7_CORE_ZPOS_ADDR	11
#define INDY7_CORE_CPOS0_ADDR	12
#define INDY7_CORE_CPOS1_ADDR	13
#define INDY7_CORE_CPOS2_ADDR	14
#define INDY7_CORE_CPOS3_ADDR	15
#define INDY7_CORE_CPOS4_ADDR	16
#define INDY7_CORE_CPOS5_ADDR	17
#define INDY7_CORE_CPOS6_ADDR	18

void sdo_eeprom_data_read_loop(uint8_t sdo_cmd);
void sdo_eeprom_data_write_loop(uint8_t sdo_cmd);

extern uint8_t pdo_in_process;

extern uint8_t rserial_len;
extern uint8_t indy7_serial_number[INDY7_SERIAL_LEN_MAX];

extern uint32_t rcore_num;
extern int32_t indy7_zero_pos[INDY7_CORE_NUM_MAX];

extern uint8_t wserial_len;
extern uint8_t w_indy7_serial_number[INDY7_SERIAL_LEN_MAX];

extern uint32_t wcore_num;
extern int32_t w_indy7_zero_pos[INDY7_CORE_NUM_MAX];

extern uint8_t test;

/****************************************************************
* MACROS AND DEFINES
***************************************************************/

#define MAP2LEVEL(x) ((x==0)?XMC_GPIO_OUTPUT_LEVEL_HIGH:XMC_GPIO_OUTPUT_LEVEL_LOW)

#define U_G_LED		P5_9	//User green LED
#define U_R_LED		P5_8	//User red LED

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

#define AIN_1		P14_0
#define AIN_2		P14_1

#define AOUT_1		P14_9
#define AOUT_2		P14_8

#define LED1 U_G_LED
#define LED2 U_R_LED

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

//#define IN_SYNC_Pin		P1_9	//toggle when PDI in
//#define OUT_SYNC_Pin	P1_10	//toggle when PDI out

//#define IN_SYNC_Pin		P1_9	//toggle when PDI in
//#define OUT_SYNC_Pin		P2_11	//toggle when PDI out

//#define IN_SYNC_Pin		P15_4	//toggle when PDI in
//#define OUT_SYNC_Pin	P15_5	//toggle when PDI out

#define TEST_Pin		P1_0
#define IN_TEST_Pin		P3_7

//tool changer
#ifdef _BOARD_Rev_C //board revision C and above
#define GIMATIC_GRIPPER_P_Pin		P1_11		//NPN Gripper, default
#define GIMATIC_GRIPPER_N_Pin		P1_12		//PNP Gripper, default

#define GRIPPER_N_ON()				{XMC_GPIO_SetOutputLow(GIMATIC_GRIPPER_P_Pin); \
									XMC_GPIO_SetOutputHigh(GIMATIC_GRIPPER_N_Pin);}

#define GRIPPER_P_ON()				{XMC_GPIO_SetOutputLow(GIMATIC_GRIPPER_N_Pin); \
									XMC_GPIO_SetOutputHigh(GIMATIC_GRIPPER_P_Pin);}

#define GRIPPER_OFF()				{XMC_GPIO_SetOutputLow(GIMATIC_GRIPPER_N_Pin); \
									XMC_GPIO_SetOutputLow(GIMATIC_GRIPPER_P_Pin);}

#else
#define GIMATIC_GRIPPER_Pin		P1_12
#define GIMATIC_EQC_Pin			P1_11
#endif

//LED ring
#define PERIOD_OF_1R				39
#define PERIOD_OF_1G				16
//#define PERIOD_OF_1B				31
#define PERIOD_OF_1B				39

#define LED_Ring_Set_R(lev_of_255)	PWM_CCU8_SetDutyCycleSymmetric(&PWM_CCU8_R, XMC_CCU8_SLICE_COMPARE_CHANNEL_1, lev_of_255*PERIOD_OF_1R)
#define LED_Ring_Set_G(lev_of_255)	PWM_CCU8_SetDutyCycleSymmetric(&PWM_CCU8_G, XMC_CCU8_SLICE_COMPARE_CHANNEL_1, lev_of_255*PERIOD_OF_1G)
#define LED_Ring_Set_B(lev_of_255)	PWM_CCU8_SetDutyCycleSymmetric(&PWM_CCU8_B, XMC_CCU8_SLICE_COMPARE_CHANNEL_1, lev_of_255*PERIOD_OF_1B)

#define	LED_Ring_Reset()		LED_Ring_Set_R(0); \
								LED_Ring_Set_G(0); \
								LED_Ring_Set_B(0);

//#define	LED_Ring_Reset()		XMC_GPIO_SetOutputLow(INDY7_LED_Ring_Pin); \ delay_us(200);

typedef struct _LEDRing_Data
{
	uint8_t g;
	uint8_t r;
	uint8_t b;
} LEDRing_Data;

//#define LED_MODE_RED_BLINK			0x00
//#define LED_MODE_RED_SOLID			0x01
//#define LED_MODE_GREEN_BLINK			0x02
//#define LED_MODE_GREEN_SOLID			0x03
//#define LED_MODE_BLUE_BLINK			0x04
//#define LED_MODE_BLUE_SOLID			0x05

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

void LED_Ring_Set(LEDRing_Data LEDColor);

void adc_config();

//eMoDi
enum eMoDi_CMD_LIST{
	RESET_CURANGLE_CMD=99,		//reset the currentt angle
};

//FT sensor
//protocol V3: byte#1 is used for command
#define ROBOTOUS_NEW

#define FT_DEFAULT_ID			100
#define FT_DEFAULT_MSG_ID1		1
#define FT_DEFAULT_MSG_ID2		2

enum FT_CMD_LIST{
	GET_NAME_CMD=1,		//read product name
	GET_SN_CMD=2,		//read serial number
	GET_FW_CMD=3,		//read firmware version
	SET_ID_CMD=4, 		//change product ID, Message ID
	GET_ID_CMD=5,	 	//Read all current IDs
	SET_BITRATE_CMD=6,	//set new bit rate
	GET_BITRATE_CMD=7,	//get current bit rate
	SET_FILTYPE_CMD=8,	//set filter type
	GET_FILTYPE_CMD=9,	//get current filter type
	GET_DATA_CMD=10,	//read current sensor data
	START_CONT_CMD=11,	//start continuous reading
	STOP_CONT_CMD=12,	//stop continuous reading
	SET_FREQ_CMD=15,	//set cycle frequency divider
	GET_FREQ_CMD=16,	//read current cycle frequency divider
	SETUP_BIAS_CMD=17,	//apply offset
	GET_OVERLOAD_CNT_CMD=18,	//read overload count
};

typedef union _FT_Config{
	uint32_t ConfigParam;
	struct {
		uint8_t cmd;
		uint8_t param[3];
	};
} FT_Config;

typedef union _FT_RawData{
	int16_t i16Data;
	struct {
		uint8_t byteL;
		uint8_t byteH;
	};
} FT_RawData;

// 전역 객체 선언
#define NUM_OF_MOTOR 	3

extern MotorControl* motor_ctrl;
extern Motor*        motor[NUM_OF_MOTOR];

// 시스템 초기화 및 메인 루프
void SystemInit(void);
void AppLoop(void);
//bool delay20ms(void);

//#pragma pack(push, 1)
typedef struct //__attribute__((packed))
{
    uint16_t ctrl_mode;
    float q;
    float v;
    float t;
    float kp;
    float kd;
} CTRL_COMMAND;

typedef struct //__attribute__((packed))
{
    CTRL_COMMAND ctrl_cmd[3];
    uint16_t     d_output;
    uint32_t     G_input;
} RxPDO;
//#pragma pack(pop)

extern RxPDO rx_pdo;

//#pragma pack(push, 1)
typedef struct //__attribute__((packed))
{
	uint16_t status;
	float q;
	float v;
	float t;
	float temp;
}MOTOR_FEEDBACK;

typedef struct //__attribute__((packed))
{
	uint16_t		board_status;
	MOTOR_FEEDBACK	feedback[3];
	float			sensor_val[2];
	uint16_t		d_input;
	uint32_t		G_output;
} TxPDO;
//#pragma pack(pop)

extern TxPDO tx_pdo;


#endif
