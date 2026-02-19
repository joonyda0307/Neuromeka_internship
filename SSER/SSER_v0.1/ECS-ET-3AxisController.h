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
	//type defines
	typedef union
	{
		struct __attribute__((packed))
		{
			uint32 	status				;
			float 	q_axis1	; 	
			float 	v_axis1	;
			float 	t_axis1	;
			float 	q_axis2	; 	
			float 	v_axis2	;
			float 	t_axis2	;
			float 	q_axis3	; 	
			float 	v_axis3	;
			float 	t_axis3	;
			float 	sensor1	; 	
			float 	sensor2	; 	
			uint8 	temp[4]	; 
			uint32	DI		;	
		};											
		uint8	ecat_tx_buf[56];  	
									
	}TxPDO;
	
	typedef union
	{
		struct __attribute__((packed))
		{
			uint32 	ctrl_mode		       ;
			float 	axis1_target_pos	   ;	
			float 	axis1_target_vel	   ; 	
			float 	axis1_torque		   ; 	
			float 	axis1_kp			   ;
			float 	axis1_kd			   ;
			float 	axis2_target_pos	   ;	
			float 	axis2_target_vel	   ; 	
			float 	axis2_torque		   ; 	
			float 	axis2_kp			   ;
			float 	axis2_kd			   ;
			float 	axis3_target_pos	   ;	
			float 	axis3_target_vel	   ; 	
			float 	axis3_torque		   ; 	
			float 	axis3_kp			   ;
			float 	axis3_kd			   ;
			uint32	DO		   			   ;
		};									
		uint8	ecat_rx_buf[68];
	}RxPDO; // to slave, 68bytes
	RxPDO rx_pdo;

	//
	typedef struct
	{
		float q;
		float v;
		float t;
	}AXIS_STATE;

	AXIS_STATE axis_state[NUM_OF_AXIS];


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
    // int set_mode_of_operation(uint8_t mode);
};



#endif /* ECS_ET_3AXISCONTROLLER */
