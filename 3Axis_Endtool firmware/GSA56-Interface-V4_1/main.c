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

#define CAN_SEND_DELAY	300 // in main control loop : [us] / in CAN Sending and receive : [ms]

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


/* New PDO function prototypes - no parameters, uses global Object variables */
void update_RxPDO(void);
void update_TxPDO(void);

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

		/* Update CAN timeout counters for fault detection */
		Motor_UpdateCanTimeout();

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
					// Servo OFF state - send status refresh to get feedback data
					refresh_motor_status(motor_ctrl, motor[id]);
				}
				// State Machine handles enable/disable transitions internally
				// based on ControlWord from update_RxPDO()
				delay_us(CAN_SEND_DELAY);
			}
		}
		else
		{
			// Not in OP state - keep motors in safe idle state
			set_all_motors_to_be_idle();
		}

		time = (float)(DWT->CYCCNT-start)/((float)SystemCoreClock)*1000000.0f;

	// Debug output - dynamically handle NUM_OF_MOTOR
	if(cnt%300==0)
	{
#if NUM_OF_MOTOR == 1
		SEGGER_RTT_printf(0,"[%06d]q[%6d]dq[%6d]t[%6d]T[%4d]s[%2d]to[%3d]t_l:%5d\n",
						cnt,
						(int32_t)(Motor_getPosition(motor[0]) * 10000.0f),
						(int32_t)(Motor_getVelocity(motor[0]) * 10000.0f),
						(int32_t)(Motor_getTorque(motor[0]) * 1000.0f),
						(int)(motor[0]->temp),
						motor[0]->status,
						(int)(motor[0]->can_rx_timeout_cnt),
						(int)(time));
#elif NUM_OF_MOTOR == 2
		SEGGER_RTT_printf(0,"[%06d]q[%6d %6d]dq[%6d %6d]t[%6d %6d]T[%4d %4d]s[%2d %2d]to[%3d %3d]t_l:%5d\n",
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
#else  // NUM_OF_MOTOR >= 3
		SEGGER_RTT_printf(0,"[%06d]q[%6d %6d %6d]dq[%6d %6d %6d]t[%6d %6d %6d]T[%4d %4d %4d]s[%2d %2d %2d]to[%3d %3d %3d]t_l:%5d\n",
						cnt,
						(int32_t)(Motor_getPosition(motor[0]) * 10000.0f),
						(int32_t)(Motor_getPosition(motor[1]) * 10000.0f),
						(int32_t)(Motor_getPosition(motor[2]) * 10000.0f),
						(int32_t)(Motor_getVelocity(motor[0]) * 10000.0f),
						(int32_t)(Motor_getVelocity(motor[1]) * 10000.0f),
						(int32_t)(Motor_getVelocity(motor[2]) * 10000.0f),
						(int32_t)(Motor_getTorque(motor[0]) * 1000.0f),
						(int32_t)(Motor_getTorque(motor[1]) * 1000.0f),
						(int32_t)(Motor_getTorque(motor[2]) * 1000.0f),
						(int)(motor[0]->temp),
						(int)(motor[1]->temp),
						(int)(motor[2]->temp),
						motor[0]->status,
						motor[1]->status,
						motor[2]->status,
						(int)(motor[0]->can_rx_timeout_cnt),
						(int)(motor[1]->can_rx_timeout_cnt),
						(int)(motor[2]->can_rx_timeout_cnt),
						(int)(time));
#endif
	}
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


	// Initialize CiA402-like State Machine for each axis
	for(int i=0;i<NUM_OF_MOTOR;i++)
	{
		GSA56_SM_Init(&axis_sm[i], motor[i], motor_ctrl);
	}
	
	for(int i=0;i<NUM_OF_MOTOR;i++)
	{
//		enable(motor_ctrl, motor[i]);
//		delay_with_MainLoop(20);
		switchControlMode(motor_ctrl, motor[i], MIT);
		delay_with_MainLoop(50);
		refresh_motor_status(motor_ctrl, motor[i]);
		delay_with_MainLoop(50);
	}

}

void Motor_UpdateCanTimeout(void)
{
	/* Increment CAN timeout counter for all motors */
	for(int id = 0; id < NUM_OF_MOTOR; id++)
	{
		if(motor[id] != NULL)
		{
			motor[id]->can_rx_timeout_cnt++;
		}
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

/**
 * @brief update_RxPDO - Process received PDO data from master
 * 
 * New CiA 402 based PDO mapping:
 * - Individual ControlWord per motor (0x6040, 0x6440, 0x6840)
 * - Individual target values per motor
 * - Kp/Kd via PhysicalOutputs objects (0x60FE, 0x64FE, 0x68FE)
 * 
 * Note: Only processes motors up to NUM_OF_MOTOR
 */
void update_RxPDO(void)
{
	// Process ControlWord through CiA402 State Machine for each axis
	// Unit conversion (same as TxPDO):
	//   Position: int32 / 10000.0 -> rad
	//   Velocity: int32 / 10000.0 -> rad/s
	//   Torque:   int16 / 1000.0  -> Nm
	//   Kp/Kd:    uint32 -> float (no scaling, 100 -> 100.0)

	// Motor 1
	if(NUM_OF_MOTOR >= 1)
	{
		GSA56_SM_ProcessControlWord(&axis_sm[0], ControlWord0x6040.ControlWord);
		ctrl_cmd[0].q  = (float)(TargetPosition0x607A.TargetPosition / 10000.0f);
		ctrl_cmd[0].v  = (float)(TargetVelocity0x60FF.TargetVelocity / 10000.0f);
		ctrl_cmd[0].t  = (float)(TargetTorque0x6071.TargetTorque / 1000.0f);
		ctrl_cmd[0].kp = (float)(PhysicalOutputs0x60FE.Kp / 10);
		ctrl_cmd[0].kd = (float)(PhysicalOutputs0x60FE.Kd / 10);
		rx_ctrl_mode[0] = ModesOfOperation0x6060.ModesOfOperation;
	}

	// Motor 2
	if(NUM_OF_MOTOR >= 2)
	{
		GSA56_SM_ProcessControlWord(&axis_sm[1], ControlWord0x6440.ControlWord);
		ctrl_cmd[1].q  = (float)(TargetPosition0x647A.TargetPosition / 10000.0f);
		ctrl_cmd[1].v  = (float)(TargetVelocity0x64FF.TargetVelocity / 10000.0f);
		ctrl_cmd[1].t  = (float)(TargetTorque0x6471.TargetTorque / 1000.0f);
		ctrl_cmd[1].kp = (float)(PhysicalOutputs0x64FE.Kp / 10);
		ctrl_cmd[1].kd = (float)(PhysicalOutputs0x64FE.Kd / 10);
		rx_ctrl_mode[1] = ModesOfOperation0x6460.ModesOfOperation;
	}

	// Motor 3
	if(NUM_OF_MOTOR >= 3)
	{
		GSA56_SM_ProcessControlWord(&axis_sm[2], ControlWord0x6840.ControlWord);
		ctrl_cmd[2].q  = (float)(TargetPosition0x687A.TargetPosition / 10000.0f);
		ctrl_cmd[2].v  = (float)(TargetVelocity0x68FF.TargetVelocity / 10000.0f);
		ctrl_cmd[2].t  = (float)(TargetTorque0x6871.TargetTorque / 1000.0f);
		ctrl_cmd[2].kp = (float)(PhysicalOutputs0x68FE.Kp / 10);
		ctrl_cmd[2].kd = (float)(PhysicalOutputs0x68FE.Kd / 10);
		rx_ctrl_mode[2] = ModesOfOperation0x6860.ModesOfOperation;
	}

	// Digital Output (DO) - LED control
	DO_rx = DigitalOutput0x60A1.DO;
	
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

/**
 * @brief update_TxPDO - Prepare PDO data to send to master
 * 
 * New CiA 402 based PDO mapping:
 * - Individual StatusWord per motor (0x6041, 0x6441, 0x6841)
 * - Individual actual values per motor
 * - Kp/Kd echo via DigitalInputs objects (0x60FD, 0x64FD, 0x68FD)
 * 
 * Note: Only processes motors up to NUM_OF_MOTOR.
 *       Unused motor slots are set to default values (StatusWord=0x0040)
 */
void update_TxPDO(void)
{
	// Update State Machine for each axis (check faults, update statusword)
	for(int id = 0; id < NUM_OF_MOTOR; id++)
	{
		GSA56_SM_Update(&axis_sm[id]);
	}

	// Motor 1
	if(NUM_OF_MOTOR >= 1)
	{
		StatusWord0x6041.StatusWord = GSA56_SM_GetStatusWord(&axis_sm[0]);
		PositionActualValue0x6064.PositionActualValue = (int32_t)(Motor_getPosition(motor[0]) * 10000.0f);
		VelocityActualValue0x606C.VelocityActualValue = (int32_t)(Motor_getVelocity(motor[0]) * 10000.0f);
		TorqueActualValue0x6077.TorqueActualValue = (int16_t)(Motor_getTorque(motor[0]) * 1000.0f);
		ModesOfOperationDisplay0x6061.ModesOfOperationDisplay = ModesOfOperation0x6060.ModesOfOperation;
		DigitalInputs0x60FD.Kp_echo = PhysicalOutputs0x60FE.Kp;
		DigitalInputs0x60FD.Kd_echo = PhysicalOutputs0x60FE.Kd;
	}
	else
	{
		StatusWord0x6041.StatusWord = SW_SWITCH_ON_DISABLED;  // 0x0040
		PositionActualValue0x6064.PositionActualValue = 0;
		VelocityActualValue0x606C.VelocityActualValue = 0;
		TorqueActualValue0x6077.TorqueActualValue = 0;
		ModesOfOperationDisplay0x6061.ModesOfOperationDisplay = 0;
		DigitalInputs0x60FD.Kp_echo = 0;
		DigitalInputs0x60FD.Kd_echo = 0;
	}

	// Motor 2
	if(NUM_OF_MOTOR >= 2)
	{
		StatusWord0x6441.StatusWord = GSA56_SM_GetStatusWord(&axis_sm[1]);
		PositionActualValue0x6464.PositionActualValue = (int32_t)(Motor_getPosition(motor[1]) * 10000.0f);
		VelocityActualValue0x646C.VelocityActualValue = (int32_t)(Motor_getVelocity(motor[1]) * 10000.0f);
		TorqueActualValue0x6477.TorqueActualValue = (int16_t)(Motor_getTorque(motor[1]) * 1000.0f);
		ModesOfOperationDisplay0x6461.ModesOfOperationDisplay = ModesOfOperation0x6460.ModesOfOperation;
		DigitalInputs0x64FD.Kp_echo = PhysicalOutputs0x64FE.Kp;
		DigitalInputs0x64FD.Kd_echo = PhysicalOutputs0x64FE.Kd;
	}
	else
	{
		StatusWord0x6441.StatusWord = SW_SWITCH_ON_DISABLED;  // 0x0040
		PositionActualValue0x6464.PositionActualValue = 0;
		VelocityActualValue0x646C.VelocityActualValue = 0;
		TorqueActualValue0x6477.TorqueActualValue = 0;
		ModesOfOperationDisplay0x6461.ModesOfOperationDisplay = 0;
		DigitalInputs0x64FD.Kp_echo = 0;
		DigitalInputs0x64FD.Kd_echo = 0;
	}

	// Motor 3
	if(NUM_OF_MOTOR >= 3)
	{
		StatusWord0x6841.StatusWord = GSA56_SM_GetStatusWord(&axis_sm[2]);
		PositionActualValue0x6864.PositionActualValue = (int32_t)(Motor_getPosition(motor[2]) * 10000.0f);
		VelocityActualValue0x686C.VelocityActualValue = (int32_t)(Motor_getVelocity(motor[2]) * 10000.0f);
		TorqueActualValue0x6877.TorqueActualValue = (int16_t)(Motor_getTorque(motor[2]) * 1000.0f);
		ModesOfOperationDisplay0x6861.ModesOfOperationDisplay = ModesOfOperation0x6860.ModesOfOperation;
		DigitalInputs0x68FD.Kp_echo = PhysicalOutputs0x68FE.Kp;
		DigitalInputs0x68FD.Kd_echo = PhysicalOutputs0x68FE.Kd;
	}
	else
	{
		StatusWord0x6841.StatusWord = SW_SWITCH_ON_DISABLED;  // 0x0040
		PositionActualValue0x6864.PositionActualValue = 0;
		VelocityActualValue0x686C.VelocityActualValue = 0;
		TorqueActualValue0x6877.TorqueActualValue = 0;
		ModesOfOperationDisplay0x6861.ModesOfOperationDisplay = 0;
		DigitalInputs0x68FD.Kp_echo = 0;
		DigitalInputs0x68FD.Kd_echo = 0;
	}

	// Digital Input (DI) - Button status
	digital_input = 0;
	if (XMC_GPIO_GetInput(CN1_DI1_Pin)){
		sbi(digital_input, 0);
	}
	if (XMC_GPIO_GetInput(CN1_DI2_Pin)){
		sbi(digital_input, 1);
	}
	if (XMC_GPIO_GetInput(CN2_DI1_Pin)){
		sbi(digital_input, 2);
	}
	if (XMC_GPIO_GetInput(CN2_DI2_Pin)){
		sbi(digital_input, 3);
	}
	DigitalInput0x60A0.DI = digital_input;
}

/**
 * @brief process_app
 *
 * Callback called from SSC stack to process I/Os.
 * New signature: no parameters - uses global Object variables directly
 */
void process_app(void)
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
		PPB->AIRCR = 1 << PPB_AIRCR_SYSRESETREQ_Pos | 0x5FA << PPB_AIRCR_VECTKEY_Pos | 0x1 << PPB_AIRCR_PRIGROUP_Pos;
	}

	// -------------------------------------------------------------------
	//	Tx PDO Processing :  Slave to Master
	// -------------------------------------------------------------------
	update_TxPDO();

	// -------------------------------------------------------------------
	//	Rx PDO Processing : Master to Slave
	// -------------------------------------------------------------------
	update_RxPDO();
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
