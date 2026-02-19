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

#include "ecatslv.h"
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

#define AXIS1	0
#define AXIS2	1
#define AXIS3	2

#define CAN_SEND_DELAY	300 // in micro-second
#define BRAKE_KP_DEFAULT 5.0f
#define BRAKE_KD_DEFAULT 0.1f

uint16_t g_status;

typedef struct
{
	uint8_t axis_state[3];
	uint8_t EcatState;
}STATUS;


typedef enum
{
	CM_DISABLED = 0,
	CM_IDlE,
	CM_MIT_MODE,
	CM_POS_CTRL,
	CM_VEL_CTRL,
	CM_HIBRID_CTRL,
}CONTROL_MODE;

typedef struct
{
	float q;
	float v;
	float kp;
	float kd;
	float t;
} MIT_COMMAND;


CONTROL_MODE 	ctrl_mode[NUM_OF_MOTOR] ={CM_DISABLED,CM_DISABLED,CM_DISABLED},
				rx_ctrl_mode[NUM_OF_MOTOR] ={CM_DISABLED,CM_DISABLED,CM_DISABLED};
uint32_t 		rx_ctrl_mode_buf;

MIT_COMMAND ctrl_cmd[NUM_OF_MOTOR];

uint32_t DO_rx = 0;					// raw data received from master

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

//ethercat
uint8_t pdo_in_process=0;
UINT8 bEcatState ; // STATE_INIT, STATE_PREOOP, STATE_SAFEOP, STATE_OP

//Motor
MotorControl* motor_ctrl  	= NULL;
Motor*        motor[NUM_OF_MOTOR] ;

// CiA402 State Machine instances
GSA56_StateMachine_t axis_sm[NUM_OF_MOTOR];



float sign(float v)
{
	return v > 0.0f ? 1.0f : -1.0f;
}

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

static inline void DWT_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;   // DWT/ITM enable
    DWT->CYCCNT = 0;                                  // reset counter
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;              // start counter
}


void init_hardware(void);
void init_motor(void);
void delay_with_MainLoop(int cnt); // cnt unit : 1ms delay


void update_RxPDO(TOBJ7000 *rx);
void update_TxPDO(TOBJ6000 *tx);

//CAN
void CAN5_Rx(void);
int CAN5_Read(int32_t timeout);


float test_val = 4.0;

void update_target(int m_id)
{
	float t_period = test_val;
	float range = 0.0;
	ctrl_cmd[m_id].q = range * sinf(g_time*pi2/t_period);
	ctrl_cmd[m_id].v = range * cosf(g_time*pi2/t_period)*pi2/t_period;
}

void enable_all_motors(void)
{
	for(int id=0; id<NUM_OF_MOTOR; id++)
	{
		enable(motor_ctrl, motor[id]);
		delay_ms(CAN_SEND_DELAY);
	}
}
void disable_all_motors(void)
{
	for(int id=0; id<NUM_OF_MOTOR; id++)
	{
		if(motor[id]->status != DM_DISABLED)
		{
			disable(motor_ctrl, motor[id]);
			delay_ms(CAN_SEND_DELAY);
		}
	}
}
void set_all_motors_to_be_idle(void)
{
	for(int id=0; id<NUM_OF_MOTOR; id++)
	{
		controlMIT(motor_ctrl, motor[id], 0.0, 0.0, 0.0, 0.0, 0.0);
		delay_us(CAN_SEND_DELAY);
	}
}
static inline void brake_hold_motor(int id)
{
	float kp = ctrl_cmd[id].kp;
	float kd = ctrl_cmd[id].kd;

	if (kp == 0.0f && kd == 0.0f)
	{
		kp = BRAKE_KP_DEFAULT;
		kd = BRAKE_KD_DEFAULT;
	}

	controlMIT(motor_ctrl, motor[id], kp, kd, motor[id]->state_q, 0.0f, 0.0f);
	delay_us(CAN_SEND_DELAY);
}
void set_all_motors_to_brake(void)
{
	for(int id=0; id<NUM_OF_MOTOR; id++)
	{
		brake_hold_motor(id);
	}
}
void stop_all_motor(void)
{
	for(int id=0; id<NUM_OF_MOTOR; id++)
	{
		controlMIT(motor_ctrl, motor[id], 5.0, 1.0, motor[id]->state_q, 0.0, 0.0);
		delay_ms(CAN_SEND_DELAY);
	}
}

int main(void)
{

	/*Initialize DAVE */
	init_hardware();
	SEGGER_RTT_printf(0, "[BOOT] init_hardware done\r\n");


	long cnt=0;
	uint32_t start;
	float time;

	for( ;; )
	{
		g_time = ((float)(DWT->CYCCNT))/((float)SystemCoreClock);
		start = DWT->CYCCNT;

		DWT->CYCCNT;
		MainLoop();

		if(nAlStatus == STATE_OP)
		{
			// CiA402 State Machine based motor control
			for(int id=0; id<NUM_OF_MOTOR; id++)
			{
				// Only send motion commands when in Operation Enabled state
				if(GSA56_SM_IsOperationEnabled(&axis_sm[id]))
				{
					// Motor is enabled via State Machine - send MIT control command
					controlMIT(motor_ctrl, motor[id], ctrl_cmd[id].kp,
							ctrl_cmd[id].kd, ctrl_cmd[id].q, ctrl_cmd[id].v, ctrl_cmd[id].t);
				}
				else
				{
					// Brake behavior for non-OPERATION_ENABLED (hold current position in MIT mode)
					brake_hold_motor(id);
				}
				// State Machine handles enable/disable transitions internally
				// based on ControlWord from update_RxPDO()
			}
		}
		else
		{
			// Not in OP state - keep motors in brake-hold state
			set_all_motors_to_brake();
		}

		time = (float)(DWT->CYCCNT-start)/((float)SystemCoreClock)*1000000.0f;

		if(cnt%300==0)
//			SEGGER_RTT_printf(0,"[%06d]q[%6d %6d %6d]t[%6d %6d %6d]T[%4d %4d %4d]s[%2d %2d %2d]t_l:%5d\n",
//							cnt,
//							(int)(motor[0]->state_q*1000),
//							(int)(motor[1]->state_q*1000),
//							(int)(motor[2]->state_q*1000),
//							(int)(motor[0]->state_tau*1000),
//							(int)(motor[1]->state_tau*1000),
//							(int)(motor[2]->state_tau*1000),
//							(int)(motor[0]->temp),
//							(int)(motor[1]->temp),
//							(int)(motor[2]->temp),
//							motor[0]->status,
//							motor[1]->status,
//							motor[2]->status,
//							(int)(time));

// for debug - show CiA402 state machine info
			SEGGER_RTT_printf(0,"SM[%d %d %d] DM[%d %d %d] CW[%02x %02x %02x] DO[%x]\n",
								(int)GSA56_SM_GetState(&axis_sm[0]),
								(int)GSA56_SM_GetState(&axis_sm[1]),
								(int)GSA56_SM_GetState(&axis_sm[2]),
								motor[0]->status, motor[1]->status, motor[2]->status,
								rx_ctrl_mode[0], rx_ctrl_mode[1], rx_ctrl_mode[2],
								DO_rx );
		cnt++;
	}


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
		delay_with_MainLoop(50);
		refresh_motor_status(motor_ctrl, motor[i]);
		delay_with_MainLoop(50);
	}

	// Initialize CiA402-like State Machine for each axis
	for(int i=0;i<NUM_OF_MOTOR;i++)
	{
		GSA56_SM_Init(&axis_sm[i], motor[i], motor_ctrl);
	}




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

void update_RxPDO(TOBJ7000 *rx)
{
	rx_ctrl_mode_buf = rx->Control_mode; // for debug

	// Extract ControlWord for each axis from Control_mode field
	// Control_mode layout:
	//   Byte 0 (bits 0-7):   Axis1 ControlWord (lower byte)
	//   Byte 1 (bits 8-15):  Axis2 ControlWord (lower byte)
	//   Byte 2 (bits 16-23): Axis3 ControlWord (lower byte)
	//   Byte 3 (bits 24-31): Common flags (including global Fault Reset)
	rx_ctrl_mode[0] = rx->Control_mode 			& 0xff;
	rx_ctrl_mode[1] =(rx->Control_mode >>  8) 	& 0xff;
	rx_ctrl_mode[2] =(rx->Control_mode >> 16) 	& 0xff;
	
	// Process ControlWord through CiA402 State Machine for each axis
	for(int id = 0; id < NUM_OF_MOTOR; id++)
	{
		// Extract ControlWord: use lower byte as basic CiA402 controlword
		// Bit 7 (fault reset) from byte 3 is applied to all axes
		uint16_t cw = rx_ctrl_mode[id];
		if (rx->Control_mode & 0x80000000) {  // Global fault reset in bit 31
			cw |= 0x0080;  // Set fault reset bit
		}
		GSA56_SM_ProcessControlWord(&axis_sm[id], cw);
	}

	ctrl_cmd[0].q  = raw_uint32_to_float(rx->Axis1_target_pos);
	ctrl_cmd[0].v  = raw_uint32_to_float(rx->Axis1_target_vel);
	ctrl_cmd[0].t  = raw_uint32_to_float(rx->Axis1_torque);
	ctrl_cmd[0].kp = raw_uint32_to_float(rx->Axis1_Kp);
	ctrl_cmd[0].kd = raw_uint32_to_float(rx->Axis1_Kd);

	ctrl_cmd[1].q  = raw_uint32_to_float(rx->Axis2_target_pos);
	ctrl_cmd[1].v  = raw_uint32_to_float(rx->Axis2_target_vel);
	ctrl_cmd[1].t  = raw_uint32_to_float(rx->Axis2_torque);
	ctrl_cmd[1].kp = raw_uint32_to_float(rx->Axis2_Kp);
	ctrl_cmd[1].kd = raw_uint32_to_float(rx->Axis2_Kd);

	ctrl_cmd[2].q  = raw_uint32_to_float(rx->Axis3_target_pos);
	ctrl_cmd[2].v  = raw_uint32_to_float(rx->Axis3_target_vel);
	ctrl_cmd[2].t  = raw_uint32_to_float(rx->Axis3_torque);
	ctrl_cmd[2].kp = raw_uint32_to_float(rx->Axis3_Kp);
	ctrl_cmd[2].kd = raw_uint32_to_float(rx->Axis3_Kd);

	DO_rx = rx->DO;

	// Digital Output
	if(DO_rx & 0x01)
	{
		CN1_DO1_ON();
	}
	else
	{
		CN1_DO1_OFF();
	}
	if(DO_rx & 0x02)
	{
		CN1_DO2_ON();
	}
	else
	{
		CN1_DO2_OFF();
	}
	if(DO_rx & 0x04)
	{
		CN2_DO1_ON();
	}
	else
	{
		CN2_DO1_OFF();
	}
	if(DO_rx & 0x08)
	{
		CN2_DO2_ON();
	}
	else
	{
		CN2_DO2_OFF();
	}
}
void update_TxPDO(TOBJ6000 *tx)
{

//	Ref. : States are defined in ecatslv.h
//
//	#define     STATE_INIT                        ((UINT8) 0x01) /**< \brief State INIT*/
//	#define     STATE_PREOP                       ((UINT8) 0x02) /**< \brief State PreOP*/
//	#define     STATE_BOOT                        ((UINT8) 0x03) /**< \brief State BOOT*/
//	#define     STATE_SAFEOP                      ((UINT8) 0x04) /**< \brief State SafeOP*/
//	#define     STATE_OP                          ((UINT8) 0x08) /**< \brief State OP*/

	// Update State Machine for each axis (check faults, update statusword)
	for(int id = 0; id < NUM_OF_MOTOR; id++)
	{
		GSA56_SM_Update(&axis_sm[id]);
	}

	// EtherCAT Status
	tx->Status =  (((uint32_t)nAlStatus)<<28)   		& 0xf0000000; // bit position: 28
	
	// Individual Motor(Axis) Status and Control Mode
	// Status field layout (same as before, for backward compatibility):
	//   bits 0-3:   Axis1 motor status (DM_STATUS)
	//   bits 4-7:   Axis1 CiA402 state (from State Machine)
	//   bits 8-11:  Axis2 motor status
	//   bits 12-15: Axis2 CiA402 state
	//   bits 16-19: Axis3 motor status
	//   bits 20-23: Axis3 CiA402 state
	//   bits 28-31: EtherCAT state

	tx->Status |= ( (uint32_t)motor[0]->status 	   )	& 0x0000000f;
	tx->Status |= (((uint32_t)GSA56_SM_GetState(&axis_sm[0]))<< 4)	& 0x000000f0;
	tx->Status |= (((uint32_t)motor[1]->status)<< 8)	& 0x00000f00;
	tx->Status |= (((uint32_t)GSA56_SM_GetState(&axis_sm[1]))<<12)	& 0x0000f000;
	tx->Status |= (((uint32_t)motor[2]->status)<<16)	& 0x000f0000;
	tx->Status |= (((uint32_t)GSA56_SM_GetState(&axis_sm[2]))<<20)	& 0x00f00000;

	tx->Axis1_actual_pos 	= float_to_raw_uint32(Motor_getPosition(motor[0]));
	tx->Axis1_actual_vel 	= float_to_raw_uint32(Motor_getVelocity(motor[0]));
	tx->Axis1_actual_torque	= float_to_raw_uint32(Motor_getTorque(motor[0]));

	tx->Axis2_actual_pos 	= float_to_raw_uint32(Motor_getPosition(motor[1]));
	tx->Axis2_actual_vel 	= float_to_raw_uint32(Motor_getVelocity(motor[1]));
	tx->Axis2_actual_torque = float_to_raw_uint32(Motor_getTorque(motor[1]));

	tx->Axis3_actual_pos 	= float_to_raw_uint32(Motor_getPosition(motor[2]));
	tx->Axis3_actual_vel 	= float_to_raw_uint32(Motor_getVelocity(motor[2]));
	tx->Axis3_actual_torque = float_to_raw_uint32(Motor_getTorque(motor[2]));

	// for two motor case
//	tx->Axis3_actual_pos 	= 0;
//	tx->Axis3_actual_vel 	= 0;
//	tx->Axis3_actual_torque = 0;

	// Motor Coil Temperatures
	tx->Temperature =  ((uint32_t)motor[0]->temp) 		& 0x0000ff;
	tx->Temperature|= (((uint32_t)motor[1]->temp)<< 8) 	& 0x00ff00;
	tx->Temperature|= (((uint32_t)motor[2]->temp)<<16) 	& 0xff0000;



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

//	//for test
//	tx->Status = 5678;
//	tx->Axis1_actual_pos 	= float_to_raw_uint32(1);
//	tx->Axis1_actual_vel 	= float_to_raw_uint32(2);
//	tx->Axis1_actual_torque	= float_to_raw_uint32(3);
//
//	tx->Axis2_actual_pos 	= float_to_raw_uint32(11);
//	tx->Axis2_actual_vel 	= float_to_raw_uint32(12);
//	tx->Axis2_actual_torque = float_to_raw_uint32(13);
//
//	tx->Axis3_actual_pos 	= float_to_raw_uint32(21);
//	tx->Axis3_actual_vel 	= float_to_raw_uint32(22);
//	tx->Axis3_actual_torque = float_to_raw_uint32(23);
//
//	tx->Sensor1 = float_to_raw_uint32(41);
//	tx->Sensor2 = float_to_raw_uint32(42);
//
//	tx->Temperature = 0x101112;
//
//	tx->DI = 1234;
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

    // -------------------------------------------------------------------
	//	Tx PDO Processing (IN_GENERIC) :  Slave to Master
	// -------------------------------------------------------------------
    update_TxPDO(IN_GENERIC);

    // -------------------------------------------------------------------
	//	Rx PDO Processing(OUT_GENERIC) : Master to Slave
	// -------------------------------------------------------------------
    update_RxPDO(OUT_GENERIC);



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


//10ms interrupt handler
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
