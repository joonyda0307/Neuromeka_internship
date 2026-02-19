/*
 * ECS-Synapticon-JD.h
 *
 *  Created on: 2025. 11. 11.
 *      Author: Min Chul Kim
 */

#ifndef ECS_SYNAPTICON_JD__
#define ECS_SYNAPTICON_JD__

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



class ECS_SYNAPTICON_JD
{
public:
	ECRTSlave::SETUP_DATA slave_setup_data;

/// Defines
	typedef enum{
		IDLE = 1,
		FREE_TO_MOVE, 	// only gravity conmpensation with D-control
		STOP_TO_MOVE, 	// maintain the current position 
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
private: 
public:
	//type defines
	typedef union
	{
		struct __attribute__((packed))
		{
			    uint16_t controlword;       // 0x6040
				int8_t   mode_of_operation; // 0x6060
				int16_t  target_torque;     // 0x6071
				int32_t  target_position;   // 0x607A
				int32_t  target_velocity;   // 0x60FF
				int16_t  torque_offset;     // 0x60B2
				int32_t  tuning_command;    // 0x2701
				uint32_t physical_outputs;  // 0x60FE:01
				uint32_t bit_mask;          // 0x60FE:02
				int32_t  user_mosi;         // 0x2703
				int32_t  velocity_offset;   // 0x60B1
		};									
		uint8	ecat_rx_buf[35];
	}RxPDO; // to slave, 68bytes
	
	RxPDO rx_pdo;
	
	typedef union
	{
		struct __attribute__((packed))
		{
			uint16_t statusword;          // 0x6041
			int8_t   mode_display;        // 0x6061
			int32_t  position_actual;     // 0x6064
			int32_t  velocity_actual;     // 0x606C
			int16_t  torque_actual;       // 0x6077
			int16_t  analog_in1;          // 0x2401
			int16_t  analog_in2;          // 0x2402
			int16_t  analog_in3;          // 0x2403
			int16_t  analog_in4;          // 0x2404
			int32_t  tuning_status;       // 0x2702
			uint32_t digital_inputs;      // 0x60FD
			int32_t  user_miso;           // 0x2704
			uint32_t timestamp;           // 0x20F0
			int32_t  position_demand;     // 0x60FC
			int32_t  velocity_demand;     // 0x606B
			int16_t  torque_demand;       // 0x6074
		};											
		uint8	ecat_tx_buf[47];  	
									
	}TxPDO;
	

	typedef struct{
		float kp = 0.0;
		float kd = 0.0;
		float ki = 0.0;
	}CONTROL_GAIN;

	CONTROL_GAIN ctrl_gain;

	//
	// typedef struct
	// {
	// 	float q;
	// 	float v;
	// 	float t;
	// }AXIS_STATE;

	// AXIS_STATE axis_state[NUM_OF_AXIS];




	// ESC State (measured value)
	TxPDO tx_pdo;	// raw data from Core
	bool servo_on = false;	//
	bool connected = false;  	// core connected
	bool servo_ready = false;
	bool in_motion = false;
	bool stopped_abnormally = false;
	bool prev_servo_state = false;  // initially servo off
	float pos;
	float pos_out;
	float pos_init; 
	float vel;
	float acc;
	float torque;
	float pos_d;
	float vel_d;
	float torque_d = 0.0f;
	float torque_g_comp = 0; // gravity compensation torque
	float current;
	float max_measured_torque = 0.0;
	float motion_time;



	// Actuator Parameters
	float gear_ratio = 1.0;    // total gear ratio and direction 
	float move_direction = 1.0; 
	float torque_unit = 0.002222;
	float vel_feedback_unit = 0.001 * PI2/60.0;  // 0.001RPM is changed to rad/s
	float max_torque = 0.0;


	CONTROL_MODE control_mode = IDLE;
	CONTROL_MODE control_mode_pre= IDLE;


	// EtherCAT
	uint8 *pPDO_DATA; 		// Pointer of PDO Data
	ECRTSlave ec_slave;
	ECRTMaster *ec_master;
	int check_count = 0;  	// OP 

	Callback_ECRT_Master slave_pdo_callback;


	// For Test
	uint32 test;
	uint8 data_buf[100];


// functions-----------------------------------------------------------------------
public:
	ECS_SYNAPTICON_JD()
	{

	}
	~ECS_SYNAPTICON_JD()
	{
	}

	void setup(void);
	void set_gear_ratio(double gr);
	void update_parameters(void);
    void update_PDO_pointer(void);
    void set_servo(bool on);
    int update_mode_of_operation_safe(bool ethercat_link_ok, bool pdo_valid);
    int update_mode_of_operation(void);
	void decode_pdo_tx_data(void);
	void encode_pdo_rx_data(void);
    void update_slave_data(void);
	void update_command_data(void);
	void pdo_callback(void *m);
    void set_control_mode(CONTROL_MODE cm);
    void set_torque(float tor);
    void update_MIT_Command(int axis, float q_d, float v_d, float t_d, float kp, float kd);
    // int set_mode_of_operation(uint8_t mode);
};



#endif /* ECS_ET_3AXISCONTROLLER */
