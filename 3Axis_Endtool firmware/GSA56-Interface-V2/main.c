/******************************************************************************
* Software License Agreement
*
* Copyright (c) 2016, Infineon Technologies AG
* All rights reserved.
*
* Redistribution and use in source and binary forms, with or without
* modification, are permitted provided that the following conditions are met:
*
* Redistributions of source code must retain the above copyright notice,
* this list of conditions and the following disclaimer.
*
* Redistributions in binary form must reproduce the above copyright notice,
* this list of conditions and the following disclaimer in the documentation
* and/or other materials provided with the distribution.
*
* Neither the name of the copyright holders nor the names of its contributors
* may be used to endorse or promote products derived from this software
* without specific prior written permission

* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
* AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
* IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
* ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
* LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
* CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
* SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
* INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
* CONTRACT, STRICT LIABILITY,OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
* ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
* POSSIBILITY OF SUCH DAMAGE.
*
* To improve the quality of the software, users are encouraged to share
* modifications, enhancements or bug fixes with Infineon Technologies AG
* (dave@infineon.com).
*
*****************************************************************************/

/****************************************************************
* HEADER FILES
***************************************************************/
#include <DAVE.h>               //Declarations from DAVE Code Generation (includes SFR declaration)

#ifdef INITIALISE_MONITOR_HANDLES
#include <xmc_common.h>
extern void initialise_monitor_handles(void);
#endif

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "SSC/Src/Endtool-3axisObjects.h"
#include "flashprog.h"
#include "firmwareupdate_SSC.h"
#include <command_def.h>

#include "math.h"
#include "main.h"
#include "simplestring.h"
#include "hw_config.h"
#include "m95m02_eeprom.h"
#include "dmcan.h"
#include "SEGGER_RTT.h"
#include <xmc_scu.h> 


uint16_t g_status;

typedef struct
{
	float q;		// actual motor angle (home calibrated) in rad
	float q_raw;	// actual motor angle (raw angle from motor)
	float v;		// actual motor angular vel. in rad/s
	float t;		// actual motor torque in Nm

	float q_d;		// desired motor angle in rad
	float v_d;		// desired motor angular vel. in rad/s (absolute value)
	float t_d;		// desired motor torque in Nm (absolute value)

	float q_err;	// position control error : q_d - q

	float t_comp;	// feed-forward torque for compensating friction and etc.

	bool cmd_updated;
} MotorState;
MotorState motor_state[NUM_OF_MOTOR];

uint16_t digital_input;

float g_time;

typedef struct
{
	float kp;
	float kd;
	float ki;
} PIDGain;
PIDGain pid_gain;

// motor parameters
float friction_torque= 0.1; 	// in Nm

const float max_torqe = 100.0f;

// for ethercat communication
uint32_t rs485_tx_word1_pre=0;
uint32_t rs485_tx_word2_pre=0;

// for debug
// uint32_t dd = 0;

//#include "interrupt.h"

//ethercat
uint8_t pdo_in_process=0;
TxPDO tx_pdo;
RxPDO rx_pdo;

//Motor
MotorControl* motor_ctrl  	= NULL;
Motor*        motor[NUM_OF_MOTOR] ;

//***********Indy7 data saving****************************************
//data reading from eeprom
uint8_t rserial_len=0;
uint8_t indy7_serial_number[INDY7_SERIAL_LEN_MAX]={0};

uint32_t rcore_num=0;
int32_t indy7_zero_pos[INDY7_CORE_NUM_MAX]={0};

//data from master, will be written to eeprom
uint8_t wserial_len=0;
uint8_t w_indy7_serial_number[INDY7_SERIAL_LEN_MAX]={0};

uint32_t wcore_num=0;
int32_t w_indy7_zero_pos[INDY7_CORE_NUM_MAX]={0};

int CSn=0, CSn_pre=0;
uint8_t sdo_command=0;

TOBJ7000 HRI_OUT0x7000_Backup;

//*********************************************************************
uint32_t 	sysTimeOut_cnt=0;
uint32_t	dc_sync_err_cnt=0;
uint32_t	pre_dc_sync_err_cnt=0xffffffff;
uint8_t 	pre_wd_count_pdata=0;



int16_t adc_val_0, adc_val_1;
int16_t dac_val_0, dac_val_1;

//float current_tor = 0.2f;
//float kd;
//float vel_des;
//float tor_des;
//
//float force;


uint8_t cmd;

//LED Ring
int led_ring_loop_cnt=0;
int led_state=0;
int static_test_val=0;
int led_changed_timeout=0;
int rs485_ready_to_send=0;

int led_ring_blink_loop_cnt=0;
int led_ring_blink_state=0;



void init_motor(void);

#define LED_RING_NUM	8
LEDRing_Data			LED_Color;
LEDRing_Data			tmp_LED_Color={0,0,0};

void LED_Ring_Set(LEDRing_Data LEDColor)
{
	LED_Ring_Set_R(LEDColor.r);
	LED_Ring_Set_G(LEDColor.g);
	LED_Ring_Set_B(LEDColor.b);
}

//CAN for FT
void CAN5_Rx(void);

uint64_t gIndex=0;

int frame_idx=0;
int CAN5_Read(int32_t timeout);

uint32_t print_loop_cnt=0;
uint32_t ctrl_loop_cnt=0;

extern XMC_CAN_MO_t  CAN_NODE_5_LMO_01;
extern const CAN_NODE_LMO_t CAN_NODE_5_LMO_01_Config;

/* New Function to transmit the can MO frame with updating.  */
CAN_NODE_STATUS_t CAN_NODE_MO_Transmit_Update(const CAN_NODE_LMO_t *lmo_ptr)
{
  CAN_NODE_STATUS_t status = CAN_NODE_STATUS_SUCCESS;
  XMC_ASSERT("CAN_NODE_MO_Transmit: lmo_ptr null", lmo_ptr != NULL);

  XMC_CAN_MO_UpdateData(lmo_ptr->mo_ptr);	//must call update before
  status = (CAN_NODE_STATUS_t)XMC_CAN_MO_Transmit(lmo_ptr->mo_ptr);
  return (status);
}

FT_Config ft_config;
int config_request=0, stop_request=0;
uint8_t sensorErrorFlag=0;
uint8_t OverloadStatus=0;
uint8_t response_cmd=0;

#define FT_RUN_STATUS_BIT	7	//indicate that the sensor is running

int can_rx_loop_cnt=0;
int sensor_status_loop_cnt=0;
int timer_loop_cnt=0;


float sign(float v)
{
	return v > 0.0f ? 1.0f : -1.0f;
}

static inline uint32_t float_to_uint32(float x)
{
	uint32_t u;
	memcpy(&u, &x, sizeof u);
	return u;
}

static inline float uint32_to_float(uint32_t u)
{
	float x;
	memcpy(&x, &u, sizeof x);
	return x;
}
static inline void DWT_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;   // DWT/ITM enable
    DWT->CYCCNT = 0;                                  // reset counter
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;              // start counter
}

void init_hardware(void)
{
	#ifdef INITIALISE_MONITOR_HANDLES
		initialise_monitor_handles();
	#endif

	if(DAVE_Init() == DAVE_STATUS_FAILURE)
	{
		/* Placeholder for error handler code.*/
		XMC_DEBUG(("DAVE APPs initialization failed\n"));
		while(1U)
		{
		  /* do nothing */
		}
	}
	NVIC_EnableIRQ(INTERRUPT_10MS.node);
	NVIC_EnableIRQ(INTERRUPT_CAN5_Rx.node);

	// DWT initialize
	DWT_Init();
	init_motor();

//	//led RING
//	PWM_CCU8_SetDutyCycleSymmetric(&PWM_CCU8_R, XMC_CCU8_SLICE_COMPARE_CHANNEL_1, 0);
//	PWM_CCU8_SetDutyCycleSymmetric(&PWM_CCU8_G, XMC_CCU8_SLICE_COMPARE_CHANNEL_1, 0);
//	PWM_CCU8_SetDutyCycleSymmetric(&PWM_CCU8_B, XMC_CCU8_SLICE_COMPARE_CHANNEL_1, 0);

	//GRIPPER, GPIO

	// Digital Output Pins Definition

	XMC_GPIO_SetMode(DOUTA_1P, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
	XMC_GPIO_SetMode(DOUTA_1N, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
	XMC_GPIO_SetMode(DOUTA_2P, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
	XMC_GPIO_SetMode(DOUTA_2N, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
	XMC_GPIO_SetMode(DOUTB_1P, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
	XMC_GPIO_SetMode(DOUTB_1N, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
	XMC_GPIO_SetMode(DOUTB_2P, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
	XMC_GPIO_SetMode(DOUTB_2N, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
	XMC_GPIO_SetOutputLow(DOUTA_1P);
	XMC_GPIO_SetOutputLow(DOUTA_1N);
	XMC_GPIO_SetOutputLow(DOUTA_2P);
	XMC_GPIO_SetOutputLow(DOUTA_2N);
	XMC_GPIO_SetOutputLow(DOUTB_1P);
	XMC_GPIO_SetOutputLow(DOUTB_1N);
	XMC_GPIO_SetOutputLow(DOUTB_2P);
	XMC_GPIO_SetOutputLow(DOUTB_2N);


	XMC_GPIO_SetMode(DINA_1P, XMC_GPIO_MODE_INPUT_TRISTATE);
	XMC_GPIO_SetMode(DINA_1N, XMC_GPIO_MODE_INPUT_TRISTATE);
	XMC_GPIO_SetMode(DINA_2P, XMC_GPIO_MODE_INPUT_TRISTATE);
	XMC_GPIO_SetMode(DINA_2N, XMC_GPIO_MODE_INPUT_TRISTATE);
	XMC_GPIO_SetMode(DINB_1P, XMC_GPIO_MODE_INPUT_TRISTATE);
	XMC_GPIO_SetMode(DINB_1N, XMC_GPIO_MODE_INPUT_TRISTATE);
	XMC_GPIO_SetMode(DINB_2P, XMC_GPIO_MODE_INPUT_TRISTATE);
	XMC_GPIO_SetMode(DINB_2N, XMC_GPIO_MODE_INPUT_TRISTATE);

	// Analog IO Pins Definition
	XMC_GPIO_SetMode(LED1, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
	XMC_GPIO_SetMode(LED2, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);

	//---------------------Initialize EEPROM -------------------------------------------------------
	m95m02_init();
	rserial_len=eeprom_indy7_read_serial_number(indy7_serial_number, INDY7_SERIAL_LEN);
	//this process to avoid later wrong reading data-
	delay_ms(100);
	rserial_len=eeprom_indy7_read_serial_number(indy7_serial_number, INDY7_SERIAL_LEN);

	rcore_num=eeprom_indy7_read_zero_pos(indy7_zero_pos, INDY7_CORE_NUM_MAX);

}


//void update_state(void)
//{
//	motor_state.q_raw = Motor_getPosition(motor);
//	motor_state.q = motor_state.q_raw - motor_state.q_home;			// 현재 모터 위치(rad)
//	motor_state.v = Motor_getVelocity(motor);						// 현재 모터 속도(rad/s)
//	motor_state.t = Motor_getTorque(motor);
//}

//void gripper_control(float pos_d, float vel_d, float force_d) // in mm, mm/s, N
//{
//	static int move_state_cnt = 0;
//
//	float pos_d_check_bound = 2.0f;
//
//	bool command_sent = false;
//
//	//update state
//	update_state();
//
//	motor_state.pos_d = pos_d;
//	motor_state.vel_d = fabs(vel_d);
//	motor_state.force_d = fabs(force_d);
//
//	if( motor_state.cmd_updated  )// new position command
//	{
//
//		motor_state.angle_d  = motor_dir*motor_state.pos_d/pinion_dia + motor_state.angle_home;
//		motor_state.avel_d   = motor_state.vel_d/pinion_dia;
//
//		// calculate compensating torque;
//		motor_state.torque_comp = friction_torque;
//		motor_state.torque_d = motor_state.force_d*pinion_dia/1000.0f + motor_state.torque_comp;
//
//		control_angle_and_avel_with_max_torque(motor_state.angle_d, motor_state.avel_d, motor_state.torque_d);
//		motor_state.phase = PHASE_MOVE;
//		motor_state.cmd_updated = false;
//		move_state_cnt = 0;
//		command_sent = true;
//	}
//
//	if(motor_state.phase == PHASE_MOVE)
//	{
//		float torque_diff = motor_state.torque_d  - fabs(motor_state.torque);
//
//		if(move_state_cnt > 50) // waiting for start
//		if( (torque_diff < (motor_state.torque_d*0.2f)) && (motor_state.vel <3.0f) )// grip torque 80%
//		{
//			motor_state.phase = PHASE_GRIP;
//		}
//		move_state_cnt ++;
//	}
//	else if (motor_state.phase == PHASE_GRIP)
//	{
//
//	}
//
//	// no grip
//	if( (fabs(motor_state.pos - motor_state.pos_d)< pos_d_check_bound ) &&
//		((motor_state.phase == PHASE_MOVE)||(motor_state.phase == PHASE_GRIP)) 	)
//	{
//		motor_state.phase = PHASE_STOP;
//	}
//
//	if(!command_sent)
//		refresh_motor_status(motor_ctrl, motor);
//
//	delay_ms(3);
//}

//void activate_gripper(void)
//{
//	gripper_state.activated = false;
//	motor_state.phase = PHASE_IN_ACTIVATING;
//
//	motor_state.cmd_updated = true;
//	do
//	{
//		gripper_control(-200, 30, 15.0);
//		MainLoop();
//		delay_ms(2);
//	}while(motor_state.phase != PHASE_GRIP);
//
//	motor_state.angle_home = motor_state.angle_raw;
//
//	motor_state.cmd_updated = true;
//	do{
//		gripper_control(200, 30, 15.0);
//		MainLoop();
//		delay_ms(2);
//	}while(motor_state.phase != PHASE_GRIP);
//	gripper_span = motor_state.pos-3.0;
//
//	// Close Gripper
//	motor_state.cmd_updated = true;
//	do{
//		gripper_control(0, 40, 15.0);
//		MainLoop();
//		delay_ms(2);
//	}while((motor_state.phase != PHASE_GRIP)&&(motor_state.phase != PHASE_STOP));
//
//	start_gripper_activating = false;
//	motor_state.activated = true;
//	motor_state.phase = PHASE_STOP;
//}

//void uwr_gripper_command_process(uint32_t TxWord1, uint32_t TxWord2)
//{
//	uint8_t func_code = (TxWord1 >> 24) & 0xFF;
//	static uint8_t func_code_pre = 0xFF;
//	static int cnt = 0;
//
//	if (func_code == FC_EXT_AUTO_DETECT) //re-scan for gripper type
//	{
//	}
//	else if (func_code == FC_EXT_SET_TYPE)  //force the type
//	{
//	}
//	else if (func_code > 43)
//	{
//			switch (func_code)
//			{
////			case FC_EXT_ACTIVATE: //activate gripper - find home and range
//				if(func_code_pre != FC_EXT_ACTIVATE)
//					start_gripper_activating = true;
//				break;
//			case FC_EXT_RESET: //reset gripper, FIXME
//				//activate_gripper();
//				break;
//
//			case FC_EXT_SET_POS: //set position only
//				gripper_state.pos_d = (float)(TxWord2 & 0xFF)/255.0*gripper_span;
//				pos_echo = TxWord2 & 0xFF ;
//				break;
//
//			case FC_EXT_SET_VEL: //set speed only
//				motor_state.vel_d = (float)(TxWord2 & 0xFF)/255.0*max_grip_speed;
//
//				break;
//			case FC_EXT_SET_TOR: //set closing torque
//				gripper_state.force_d = (float)(TxWord2 & 0xFF)/255.0*max_grip_force;
//
//				break;
//			case FC_EXT_SET_PVT: //set position velocity and torque
//
//				if(gripper_state.activated)
//				{
//					gripper_state.pos_d =   (float)((TxWord2 & 0x00FF0000) >> 16)/255.0*gripper_span;
//					pos_echo = (TxWord2 >> 16) & 0xFF;
//
//					gripper_state.vel_d =   (float)((TxWord2 & 0x0000FF00) >>  8)/255.0*max_grip_speed;
//					gripper_state.force_d = (float)( TxWord2 & 0xFF             )/255.0*max_grip_force;
//
//					cnt++;
//
//					gripper_state.cmd_updated = true;
//				}
//				break;
//
//				//read commands
//			case FC_EXT_GET_STATE:
//			case FC_EXT_GET_INIT_STATE:
//			case FC_EXT_GET_POS:
//			case FC_EXT_GET_DATA: //read all data
//				{
//
//				}
//				break;
//
//			default:
//				break;
//
//			}
//	}
//	func_code_pre = func_code;
//}

uint32_t float_to_raw_uint32(float v)
{
	uint32_t result;
	memcpy(&result, &v, 4);
	return result;
}
float raw_uint32_to_float(uint32_t d)
{
	float result;
	memcpy(&result, &d, 4);
	return result;
}
void update_TxPDO(TOBJ6000 *tx)
{
	tx->Status = g_status;

	tx->Axis1_status 	 =  motor[0]->status;
	tx->Axis1_actual_pos = raw_uint32_to_float(Motor_getPosition(motor[0]));
	tx->Axis1_actual_vel = raw_uint32_to_float(Motor_getVelocity(motor[0]));
	tx->Axis1_actual_vel = raw_uint32_to_float(Motor_getTorque(motor[0]));
	tx->Axis1_temp 		 = raw_uint32_to_float(Motor_getTorque(motor[0]));

	tx->Axis2_status 	 =  motor[1]->status;
	tx->Axis2_actual_pos = raw_uint32_to_float(Motor_getPosition(motor[1]));
	tx->Axis2_actual_vel = raw_uint32_to_float(Motor_getVelocity(motor[1]));
	tx->Axis2_actual_vel = raw_uint32_to_float(Motor_getTorque(motor[1]));
	tx->Axis2_temp 		 = raw_uint32_to_float(Motor_getTorque(motor[1]));

	tx->Axis3_status 	 =  motor[2]->status;
	tx->Axis3_actual_pos = raw_uint32_to_float(Motor_getPosition(motor[2]));
	tx->Axis3_actual_vel = raw_uint32_to_float(Motor_getVelocity(motor[2]));
	tx->Axis3_actual_vel = raw_uint32_to_float(Motor_getTorque(motor[2]));
	tx->Axis3_temp 		 = raw_uint32_to_float(Motor_getTorque(motor[2]));

	// Digital Input
	if (XMC_GPIO_GetInput(CN1_DI1_Pin)){
		sbi(digital_input, 0);
	}
	else{
		cbi(digital_input, 0);
	}
	if (XMC_GPIO_GetInput(CN1_DI2_Pin)){
		sbi(digital_input, 1);
	}
	else{
		cbi(digital_input, 1);
	}

	if (XMC_GPIO_GetInput(CN2_DI1_Pin)){
		sbi(digital_input, 2);
	}
	else{
		cbi(digital_input, 2);
	}
	if (XMC_GPIO_GetInput(CN2_DI2_Pin)){
		sbi(digital_input, 3);
	}
	else{
		cbi(digital_input, 3);
	}
	tx->DI = digital_input;
}

/**
 * @brief process_app
 *
 * Callback called from SSC stack to process I/Os.
 *
 * @input :  OUT_GENERIC: pointer to output structure (host->slave)
 *
 * @output : IN_GENERIC : pointer to input structure (slave->host)
 *
 * @return : none
 *
 */

void process_app(TOBJ7000 *OUT_GENERIC, TOBJ6000 *IN_GENERIC)
{
  /* Check if INIT state is entered, after firmware update was started
   * If yes, trigger system on reset to start bootloader
   */

    if (FWUPDATE_GetDownloadFinished()==1)
    {
      /* Restart in normal bootmode */
      /* Clear the reset cause field for proper reset detection of the ssw */
    	XMC_SCU_RESET_ClearDeviceResetReason();
      /* Set normal boot mode */
      XMC_SCU_SetBootMode(XMC_SCU_BOOTMODE_NORMAL);
      /* Trigger power on reset */
      PPB->AIRCR = 1 << PPB_AIRCR_SYSRESETREQ_Pos |0x5FA<<PPB_AIRCR_VECTKEY_Pos | 0x1 << PPB_AIRCR_PRIGROUP_Pos;
    }

    update_TxPDO(IN_GENERIC);


    // -------------------------------------------------------------------
	// ------Rx PDO Processing -------------------------------------------
	// -------------------------------------------------------------------


//	// Gripper command processing
//	if ((OUT_GENERIC->Rx485_Tx_Word1 != 0) && (OUT_GENERIC->Rx485_Tx_Word1 != rs485_tx_word1_pre))
//	{
//		uwr_gripper_command_process(OUT_GENERIC->Rx485_Tx_Word1, OUT_GENERIC->Rx485_Tx_Word2);
//	}
//	rs485_tx_word1_pre = OUT_GENERIC->Rx485_Tx_Word1;
//	rs485_tx_word2_pre = OUT_GENERIC->Rx485_Tx_Word2;
//
//	// -------------------------------------------------------------------
//	// ------Tx PDO Processing -------------------------------------------
//	// -------------------------------------------------------------------
//
//	// IStatus  -----
//	IN_GENERIC->IStatus = 0x04;
//
//	// Analog_In for pressure and temperature -----
//   // IN_GENERIC->Analog_In1 = (UINT16) (bmp_pub.press/10.0f);   // Unit 10Pa
//   // IN_GENERIC->Analog_In2 = (UINT16) (bmp_pub.temp*10.0f);		// Unit 0.1deg
//
//	// Rx485_Rx_Word1 for motor data and status feedback ----
//
////	uint32_t g_status = 0;
////	uint32_t gripper_pos;
////
////	g_status = (uint32_t)gripper_state.phase;
////	if(motor_state.activated)
////		g_status |= 1 << 8;
////
////	float actual_pos = motor_state.pos;
////	if(actual_pos < 0.0001f)
////		actual_pos = 0.000f;
////	gripper_pos= (uint32_t)(actual_pos/gripper_span * 255.0 + 0.5);
////	if(gripper_pos>255)
////		gripper_pos = 255;
////
////	uint32_t gripper_force;
////	gripper_force = (uint32_t)(fabs(gripper_state.force)/max_grip_force * 255.0 + 0.5);
////	if(gripper_force > 255)
////		gripper_force = 255;
////
////	IN_GENERIC->Rx485_Rx_Word1 = ((g_status      << 16)&0xFFFF0000) |
////								 ((gripper_force <<  8)&0x0000FF00) |
////								 ((gripper_pos        )&0x000000FF) ;
//
//


}

void delay_with_MainLoop(int cnt) // cnt unit : 1ms delay
{
	int i = cnt;
	while(i-- > 0)
	{
		MainLoop();
		delay_ms(1);
	}
}
void init_motor(void)
{
// Initialize motor

	motor_ctrl = MotorControl_init();

	for(int i=0;i<NUM_OF_MOTOR;i++)
	{
		motor[i]    = Motor_init(DM4310_48V, /*SlaveID=*/0x01+i, /*MasterID=*/0x11);
		MotorControl_addMotor(motor_ctrl, motor[i]);
	}
	// waiting for motor power on
	delay_with_MainLoop(3000);

	for(int i=0;i<NUM_OF_MOTOR;i++)
	{
		enable(motor_ctrl, motor[i]);
		delay_with_MainLoop(20);
		switchControlMode(motor_ctrl, motor[i], MIT);
		delay_with_MainLoop(20);
		refresh_motor_status(motor_ctrl, motor[i]);
		delay_with_MainLoop(20);
	}
}


/**
 * @brief main
 *
 * Initializes all the consumed Apps & Creates and process SSC stack
 *
 * */

float test_val = 4.0;

void update_target(int m_id)
{
	float t_period = test_val;
	float range = 0.2;
	motor_state[m_id].q_d = range * sinf(g_time*pi2/t_period);
	motor_state[m_id].v_d = range * cosf(g_time*pi2/t_period)*pi2/t_period;
}

int main(void)
{
	uint8_t ECAT_PRESTATE=nAlStatus;

	/*Initialize DAVE */
	init_hardware();

	long cnt=0;


	pid_gain.kp = 0.0;
	pid_gain.kd = 0.0;


	uint32_t start;
	float time;

	for( ;; )
	{
		start = DWT->CYCCNT;

		DWT->CYCCNT;
		MainLoop();


		for(int motor_id = 0; motor_id<NUM_OF_MOTOR; motor_id++)
		{
			update_target(motor_id);
			controlMIT(	motor_ctrl,		motor[motor_id],	pid_gain.kp,	pid_gain.kd,
						motor_state[motor_id].q_d,		motor_state[motor_id].v_d,	0);
			delay_us(150);
		}



//		//sdo
//		//if (nAlStatus != STATE_OP) //not op
//		//if (nAlStatus == STATE_PREOP) //only do data saving/reading in PREOP mode
//		if (nAlStatus == SDO_EEPROM_ECAT_STATE) //only do data saving/reading in SAFEOP mode
//		{
//			if (ECAT_PRESTATE!=STATE_SAFEOP)
//			{
//				//backup data
//				memcpy(&HRI_OUT0x7000_Backup, &HRI_OUT0x7000, sizeof(TOBJ7000));
//
//				NVIC_DisableIRQ(INTERRUPT_10MS.node);
//				//NVIC_DisableIRQ(INTERRUPT_CAN5_Rx.node);
//			}
//
//			CSn=SDO_CSn;
//			if ((CSn==0) && (CSn_pre==1)) //CSn signal active
//			{
//				SDO_STATUS=0; //reset status
//
//				if (SDO_WRDn==EEPROM_READ)	//reading data from EEPROM
//				{
//					sdo_command=SDO_ADDR;
//					sdo_eeprom_data_read_loop(sdo_command);
//				} //end of reading case
//				else if (SDO_WRDn==EEPROM_WRITE) //writing data to EEPROM
//				{
//					sdo_command=SDO_ADDR;
//					sdo_eeprom_data_write_loop(sdo_command);
//				}
//
//			} //CSn signal active
//
//			CSn_pre=CSn;
//
//		} //if (nAlStatus == STATE_PREOP)
//		else
//		{
//			if (ECAT_PRESTATE==SDO_EEPROM_ECAT_STATE)
//			{
//				//restore data
//				memcpy(&HRI_OUT0x7000, &HRI_OUT0x7000_Backup, sizeof(TOBJ7000));
//
//				NVIC_EnableIRQ(INTERRUPT_10MS.node);
//				NVIC_EnableIRQ(INTERRUPT_CAN5_Rx.node);
//			}
//		}
//
//		ECAT_PRESTATE=nAlStatus;


		g_time = ((float)(DWT->CYCCNT))/((float)SystemCoreClock);

		time = (float)(DWT->CYCCNT-start)/((float)SystemCoreClock)*1000000.0f;

		if(cnt%300==0)
			SEGGER_RTT_printf(0,"[%06d] q[%6d %6d %6d] t[%6d %6d %6d]  t_loop:%6d\n",
							cnt,
							(int)(motor[0]->state_q*1000),
							(int)(motor[1]->state_q*1000),
							(int)(motor[2]->state_q*1000),
							(int)(motor[0]->state_tau*1000),
							(int)(motor[1]->state_tau*1000),
							(int)(motor[2]->state_tau*1000),
							(int)(time));
		cnt++;
	}


}

//10ms interrupt handler: for LED ring
void BaseTimer_IRQHandler()
{

}

void CAN5_Rx(void)
{
	recv(motor_ctrl);
}

void Can5_Rx_IRQHandler()
{
	CAN5_Rx();

}

void Adc_Measurement_Handler()
{
//	ADC_MEASUREMENT_StartConversion(&ADC_MEASUREMENT_0);
//	adc_val_0 = ADC_MEASUREMENT_GetResult(&ADC_MEASUREMENT_Channel_A);
//	adc_val_1 = ADC_MEASUREMENT_GetResult(&ADC_MEASUREMENT_Channel_B);
}


/**
 * @brief SYNC0IRQHandler() - EtherCAT Interrupt Routine for SYNC0
 *
 * <b>Details of function</b><br>
 * This routine is handling the SYNC0 Interrupts and need to call the SSC Stack
 */
void SYNC0IRQHandler (void)
{
	Sync0_Isr();
}

/**

 * @brief SYNC1IRQHandler() - EtherCAT Interrupt Routine for SYNC1
 *
 * <b>Details of function</b><br>
 * This routine is handling the SYNC1 Interrupts and need to call the SSC Stack
 */
void SYNC1IRQHandler (void)
{
	Sync1_Isr();
}

