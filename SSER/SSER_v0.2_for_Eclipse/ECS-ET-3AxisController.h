/*
 * ECS-ET-3AxisController.h
 *
 *  Created on: 2025. 11. 07.
 *      Author: Min Chul Kim
 */

#ifndef ECS_ET_3AXISCONTROLLER
#define ECS_ET_3AXISCONTROLLER

#pragma once


#include <cstring>
#include "ECRTObject.h"
#include "controller.h"
#include "stdint.h"


#ifndef PI
#define PI	(3.14159265359)
#define PI2	(6.28318530718)
#endif

#define RAD2DEG	57.2957795131
#define DEG2RAD	0.01745329252

#ifndef uint8
typedef uint8_t uint8;
#endif
#ifndef uint16
typedef uint16_t uint16;
#endif
#ifndef uint32
typedef uint32_t uint32;
#endif

#ifndef int8
typedef int8_t int8;
#endif
#ifndef int16
typedef int16_t int16;
#endif
#ifndef int32
typedef int32_t int32;
#endif

#define NUM_OF_AXIS	3

/*******************************************************************************
 * CiA402 State Machine Definitions (for GSA56 motors)
 ******************************************************************************/
// CiA402 States
typedef enum {
    CIA402_NOT_READY_TO_SWITCH_ON = 0,
    CIA402_SWITCH_ON_DISABLED,
    CIA402_READY_TO_SWITCH_ON,
    CIA402_SWITCHED_ON,
    CIA402_OPERATION_ENABLED,
    CIA402_QUICK_STOP_ACTIVE,
    CIA402_FAULT_REACTION_ACTIVE,
    CIA402_FAULT
} CiA402State_t;

// StatusWord bit positions
#define SW_BIT_READY_TO_SWITCH_ON    0
#define SW_BIT_SWITCHED_ON           1
#define SW_BIT_OPERATION_ENABLED     2
#define SW_BIT_FAULT                 3
#define SW_BIT_VOLTAGE_ENABLED       4
#define SW_BIT_QUICK_STOP            5
#define SW_BIT_SWITCH_ON_DISABLED    6
#define SW_BIT_WARNING               7

// ControlWord commands
#define CW_SHUTDOWN          0x0006  // x0xx 0110
#define CW_SWITCH_ON         0x0007  // 0xxx 0111
#define CW_ENABLE_OP         0x000F  // 0xxx 1111
#define CW_DISABLE_VOLTAGE   0x0000  // xxxx xx0x
#define CW_QUICK_STOP        0x0002  // xxxx x01x
#define CW_FAULT_RESET       0x0080  // 1xxx xxxx

class ECS_ET_3AXIS_CONTROLLER
{
public:
	ECRTSlave::SETUP_DATA slave_setup_data;

/// Defines
	typedef enum{
		IDLE = 1,
		MIT_MODE,
		POS_CTRL_MODE,
		VEL_CTRL_MODE,
		HIBRID_CTRL_MODE,
	}CONTROL_MODE;

///
	typedef struct{
		double max;
		double min;
		double size(void) { return max - min ;};
		void set_range(double max_val, double min_val){max = max_val; min = min_val;};
	}RANGE;

/// variables-----------------------------------------------------------------------
public:
	//type defines - NEW CiA 402 based PDO structure (V4 firmware compatible)
	
	/**
	 * TxPDO (Board -> PC): 67 bytes
	 * CiA 402 compliant structure with individual StatusWord per motor
	 */
	typedef struct __attribute__((packed))
	{
		/* Motor 1 (0x60XX) */
		uint16_t StatusWord1;              // 0x6041 - CiA402 StatusWord
		int32_t  PositionActualValue1;     // 0x6064 - unit: 0.1mrad
		int32_t  VelocityActualValue1;     // 0x606C - unit: 0.1mrad/s
		int16_t  TorqueActualValue1;       // 0x6077 - unit: mNm
		int8_t   ModesOfOperationDisplay1; // 0x6061
		uint32_t Kp1_echo;                 // 0x60FD:1 - Kp echo (raw float bits)
		uint32_t Kd1_echo;                 // 0x60FD:2 - Kd echo (raw float bits)
		
		/* Motor 2 (0x64XX) */
		uint16_t StatusWord2;              // 0x6441
		int32_t  PositionActualValue2;     // 0x6464
		int32_t  VelocityActualValue2;     // 0x646C
		int16_t  TorqueActualValue2;       // 0x6477
		int8_t   ModesOfOperationDisplay2; // 0x6461
		uint32_t Kp2_echo;                 // 0x64FD:1
		uint32_t Kd2_echo;                 // 0x64FD:2
		
		/* Motor 3 (0x68XX) */
		uint16_t StatusWord3;              // 0x6841
		int32_t  PositionActualValue3;     // 0x6864
		int32_t  VelocityActualValue3;     // 0x686C
		int16_t  TorqueActualValue3;       // 0x6877
		int8_t   ModesOfOperationDisplay3; // 0x6861
		uint32_t Kp3_echo;                 // 0x68FD:1
		uint32_t Kd3_echo;                 // 0x68FD:2
		
		/* Digital Input (0x60A0) */
		int32_t  DI;                       // 0x60A0:1 - Digital Input (Button)
	} TxPDO;  // Total: 67 bytes
	
	/**
	 * RxPDO (PC -> Board): 67 bytes
	 * CiA 402 compliant structure with individual ControlWord per motor
	 */
	typedef struct __attribute__((packed))
	{
		/* Motor 1 (0x60XX) */
		uint16_t ControlWord1;             // 0x6040 - CiA402 ControlWord
		int32_t  TargetPosition1;          // 0x607A - unit: 0.1mrad
		int32_t  TargetVelocity1;          // 0x60FF - unit: 0.1mrad/s
		int16_t  TargetTorque1;            // 0x6071 - unit: mNm
		int8_t   ModesOfOperation1;        // 0x6060
		uint32_t Kp1;                      // 0x60FE:1 - integer gain value (direct)
		uint32_t Kd1;                      // 0x60FE:2 - integer gain value (direct)
		
		/* Motor 2 (0x64XX) */
		uint16_t ControlWord2;             // 0x6440
		int32_t  TargetPosition2;          // 0x647A - unit: 0.1mrad
		int32_t  TargetVelocity2;          // 0x64FF - unit: 0.1mrad/s
		int16_t  TargetTorque2;            // 0x6471 - unit: mNm
		int8_t   ModesOfOperation2;        // 0x6460
		uint32_t Kp2;                      // 0x64FE:1 - integer gain value (direct)
		uint32_t Kd2;                      // 0x64FE:2 - integer gain value (direct)
		
		/* Motor 3 (0x68XX) */
		uint16_t ControlWord3;             // 0x6840
		int32_t  TargetPosition3;          // 0x687A - unit: 0.1mrad
		int32_t  TargetVelocity3;          // 0x68FF - unit: 0.1mrad/s
		int16_t  TargetTorque3;            // 0x6871 - unit: mNm
		int8_t   ModesOfOperation3;        // 0x6860
		uint32_t Kp3;                      // 0x68FE:1 - integer gain value (direct)
		uint32_t Kd3;                      // 0x68FE:2 - integer gain value (direct)
		
		/* Digital Output (0x60A1) */
		int32_t  DO;                       // 0x60A1:1 - Digital Output (LED)
	} RxPDO;  // Total: 67 bytes
	
	RxPDO rx_pdo;

	//
	typedef struct{
		float q;
		float v;
		float t;
	}AXIS_STATE;

	AXIS_STATE axis_state[NUM_OF_AXIS];

	// CiA402 State Machine for each axis
	typedef struct {
		CiA402State_t state;           // Current CiA402 state
		uint8_t       dm_status;       // Raw motor status from GSA56
		uint16_t      controlword;     // ControlWord to send
		bool          fault_reset_edge;// For fault reset edge detection
	} AXIS_CIA402;

	AXIS_CIA402 axis_cia402[NUM_OF_AXIS];
	bool axis_servo_on[NUM_OF_AXIS] = {false, false, false};
	bool manual_controlword_mode = false;  // true = skip auto state machine, use controlword directly
	uint16_t manual_controlword[NUM_OF_AXIS] = {0, 0, 0};  // ControlWord values for manual mode

	// ESC State (measured value)
	TxPDO tx_pdo;	// raw data from Core
	bool servo_on = false;	//
	bool connected = false;  	// core connected
	bool servo_ready = false;
	bool in_motion = false;
	bool prev_servo_state = false;  // initially servo off
	double pos;
	double pos_out;
	double pos_init; 
	double vel;
	double acc;
	double torque;
	double current;
	double max_measured_torque = 0.0;
	double motion_time;

	CONTROL_MODE control_mode = IDLE;
	CONTROL_MODE previous_control_mode= IDLE;

// 	// For Calibration
// #define NUM_OF_CAL_OE_DATA 3600;
// 	double encoder_err_f[10000];  	// data @ moving forward
// 	double encoder_err_r[10000];		// data @ moving reverse
// 	double encoder_err_avg[10000];	// average
// 	bool is_cal_oe_started = false;
// 	bool is_cal_oe_done = false;
// 	double cal_oe_step_size = 360*DEG2RAD/NUM_OF_CAL_OE_DATA;
// 	int num_of_cal_oe_data = NUM_OF_CAL_OE_DATA;

// 	double pos_delta = 0.0;

// 	int cal_data_idx;


	// EtherCAT
	uint8 *pPDO_DATA; 		// Pointer of PDO Data
	ECRTSlave ec_slave;
	ECRTMaster *ec_master;
	int check_count = 0;  	// OP ���� Ȯ�ο�

	Callback_ECRT_Master slave_pdo_callback;


	// For Test
	uint32 test;
	uint8 data_buf[100];


// functions-----------------------------------------------------------------------
public:
	ECS_ET_3AXIS_CONTROLLER()
	{

	}
	~ECS_ET_3AXIS_CONTROLLER()
	{
	}

	void setup(void);
	void update_parameters(void);
    void update_PDO_pointer(void);
    void set_servo(bool on);
    int  update_mode_of_operation(void);
	void update_slave_data(void);
	void update_command_data(void);
	void pdo_callback(void *m);
	void decode_pdo_tx_data(void);
	void encode_pdo_rx_data(void);
    void update_MIT_Command(int axis, float q_d, float v_d, float t_d, float kp, float kd);
    
    // CiA402 State Machine methods
    void set_axis_servo(int axis, bool on);
    void set_all_servo(bool on);
    int update_axis_state_machine(int axis);
    CiA402State_t get_axis_cia402_state(int axis);
    bool is_axis_operation_enabled(int axis);
    bool is_all_operation_enabled(void);
    void parse_statusword(int axis, uint16_t sw);
    
    // Helper functions for gain value conversion
    // Note: Gain values are transmitted as integer (not IEEE 754 float bits)
    // Firmware automatically converts: (float)uint32 -> float
    // Example: Kp = 50 (uint32) -> 50.0f (float)
    static inline uint32_t float_to_uint32(float v) {
        return (uint32_t)v;  // Direct integer cast
    }
    static inline float uint32_to_float(uint32_t d) {
        return (float)d;  // Direct cast to float
    }
};



#endif /* ECS_ET_3AXISCONTROLLER */
