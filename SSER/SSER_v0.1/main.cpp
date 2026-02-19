// Automatically generated realtime application source file for STEP platforms
//
// This file is part of NRMKPlatform SDK, Windows-based development tool and SDK
// for Real-time Linux Embedded EtherCAT master controller (STEP).
//
// Copyright (C) 2013-2015 Neuromeka <http://www.neuromeka.com>
//@HoTam
//-system-/////////////////////////////////////////////////////////////////
#ifndef __XENO__
#define __XENO__
#endif

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/mman.h>
#include <string.h>		// string function definitions
#include <fcntl.h>		// File control definitions
#include <errno.h>		// Error number definitions
#include <termios.h>	// POSIX terminal control definitions
#include <time.h>		// time calls
#include <sys/ioctl.h>
#include <math.h>
#include <errno.h>


// Ethernet
#include "ETHObjects.h" 
// EtherCAT
#include "ECRTObject.h"
// EC Slave
#include "ECS-Synapticon-JD.h"
#include "ECS-ET-3AxisController.h"

#define NUM_OF_ECS 	1

#ifndef PI
#define PI	(3.14159265359)
#define PI2	(6.28318530718)
#endif

#ifndef RAD2DEG
#define RAD2DEG	57.2957795131
#endif
#ifndef DEG2RAD
#define DEG2RAD	0.01745329252
#endif

// 전역 변수 선언

ECS_SYNAPTICON_JD jd[3];
ECS_ET_3AXIS_CONTROLLER ecs_et;
ECRTMaster ecat_master;
ETH_TCP_SERVER tcp_server(8080);

typedef struct __attribute__((packed)) 
{
	float t;
	float pos;
	float pos_d;
	float pos_out;
	float vel;
	float vel_d;
	float torque;
	float torque_d;
	uint16_t c_status;
} CORE_DATA_TO_CLIENT;

CORE_DATA_TO_CLIENT core_data_to_client[2]; 

RTIME rtime_pkt_write;
Callback_ECRT_Master cb_at_pdo, cb_after_pdo;



int emerg_stop=0;

int InitHardware() // core instance 생성후 사용해야함.
{
	// set parameters
	jd[0].set_gear_ratio(2.0*9.0);
	jd[1].set_gear_ratio(-2.0*9.0);
	jd[2].set_gear_ratio(42.0/30.0*9.0);

	// set max torque
	jd[0].max_torque = 2.0*30.0;   // 150% of rated torque
	jd[1].max_torque = 2.0*30.0;
	jd[2].max_torque = 42./30.*30.0;

	jd[0].update_parameters();
	jd[1].update_parameters();
	jd[2].update_parameters();

	//GSA56 Controller
	ecs_et.update_parameters();
	printf("Hardware Initialized\n");
	return 0;
}

// Signal handler for CTRL+C
void stop_system(int signum = 0)
{
	printf("\n\e[31;1mServo drives Stopped!\e[0m\n");
	ecat_master.stop_cyclic_pdo_process(); //
	usleep(3e6); //3sec waiting for writing data
	tcp_server.stop();
    exit(1);
}
int getch()
{
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);         
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);       
    tcsetattr(STDIN_FILENO, TCSANOW, &newt); 
    ch = getchar();                          
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); 
    return ch;
}
void wait_a_key(void) // if key_input == 'q' or 'Q', exit program.
{
	int key_in = getch();

	if((key_in == 'q')||(key_in =='Q'))
	{
		stop_system();
	} 
}
int kb_hit(void)
{
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // 버퍼링과 에코 끔
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

bool all_slaves_in_OPMODE(void)
{
	for(auto &j:jd)
	{
		if(!j.ec_slave.state.operational) 
			return false;
	}
	if(!ecs_et.ec_slave.state.operational)
		return false;
	
	return true;
}
void display_data()
{
	const unsigned int u_delay = 50000;
	if(all_slaves_in_OPMODE())
	{
		printf("\e[32;1m Ts:%7.2f \e[0m", ecat_master.current_time); // in second
		//printf("[0x%04x] ", jd.tx_pdo.statusword);
		printf("p:%8.2f %8.2f %8.2f t:%6.2f %6.2f %6.2f s:0x%04x 0x%04x 0x%04x DI:0x%4x", 
			jd[0].pos*RAD2DEG, 	jd[1].pos*RAD2DEG, 	jd[2].pos*RAD2DEG, 
			jd[0].torque, 		jd[1].torque,		jd[2].torque,
			jd[0].tx_pdo.statusword, jd[1].tx_pdo.statusword, jd[2].tx_pdo.statusword,
			ecs_et.tx_pdo.DI
		) ;
		
		printf("\r");
	}
	else
	{
		printf("Now, Preparing the Operation... [%d %d %d %d]\r",
					jd[0].ec_slave.state.al_state,
					jd[1].ec_slave.state.al_state,
					jd[2].ec_slave.state.al_state,
					ecs_et.ec_slave.state.al_state);
	}

	usleep(u_delay);
}

void calculate_gravity_comp_torque(void)
{
	float gravity_l2 	= 60.0;		// gravity force of L2 : CAD 63N
	float dist_com_l2 	= 0.252; 	// distance to COM of L2
	float l2_length		= 0.600;	// length of L2
	float th_l2_com		= 8.0*DEG2RAD;

	float gravity_l3 	= 23.0;  	// gravity force of L3 // CAD 25N
	float dist_com_l3	 = 0.32; 	// distance to COM of L3

	float s2 = sin(jd[1].pos);
	float s23 = sin(jd[1].pos + jd[2].pos);
	float s2c = sin(jd[1].pos+th_l2_com);



	// axis 2
	jd[1].torque_g_comp = 	- gravity_l2 * dist_com_l2*s2c 
						 	- gravity_l3 *(dist_com_l3*s23 + l2_length*s2);
	
	// axix 3
	jd[2].torque_g_comp = 	- gravity_l3*dist_com_l3*s23;
}

void callback_at_pdo_process(void *m)
{
	calculate_gravity_comp_torque();
}


void callback_after_pdo_process(void *m)
{
  
	RTIME start = rt_timer_read();
//update core data
	// int i = 0;
	// for(auto& cd : core_data_to_client)
	// {
	// 	cd.t 		= ecat_master.current_time;
	// 	cd.pos		= (float)core[i].pos;
	// 	cd.pos_d	= (float)core[i].pos_d;
	// 	cd.pos_out	= (float)core[i].pos_out;
	// 	cd.vel 		= (float)core[i].vel;
	// 	cd.vel_d 	= (float)core[i].vel_d;
	// 	cd.torque 	= (float)core[i].torque;
	// 	cd.torque_d	= (float)core[i].torque_d;
	// 	cd.c_status	= (float)core[i].state.status;
	// 	i++;
	// }
	// tcp_server.sendFixedSizeData(core_data_to_client,sizeof(CORE_DATA_TO_CLIENT)*num_core);
	rtime_pkt_write = rt_timer_read() - start;
}

void set_ctrl_mode_and_gain(ECS_SYNAPTICON_JD::CONTROL_MODE cm)
{
	switch(cm)
	{
		case ECS_SYNAPTICON_JD::STOP_TO_MOVE:
			// axis1
			jd[0].ctrl_gain.kp = 4000.;
			jd[0].ctrl_gain.kd = 40.;
			jd[0].pos_d = jd[0].pos;
			jd[0].set_control_mode(ECS_SYNAPTICON_JD::STOP_TO_MOVE);

			// axis2
			jd[1].ctrl_gain.kp = 3000.;
			jd[1].ctrl_gain.kd = 30.;
			jd[1].pos_d = jd[1].pos;
			jd[1].set_control_mode(ECS_SYNAPTICON_JD::STOP_TO_MOVE);
			// axis3
			jd[2].ctrl_gain.kp = 1000.;
			jd[2].ctrl_gain.kd = 20.;
			jd[2].pos_d = jd[2].pos;
			jd[2].set_control_mode(ECS_SYNAPTICON_JD::STOP_TO_MOVE);


			break;
		case ECS_SYNAPTICON_JD::FREE_TO_MOVE:
			// axis1
			jd[0].ctrl_gain.kp = 0.;
			jd[0].ctrl_gain.kd = 3.0;
			jd[0].set_control_mode(ECS_SYNAPTICON_JD::FREE_TO_MOVE);
			// axis2
			jd[1].ctrl_gain.kp = 0.;
			jd[1].ctrl_gain.kd = 2.;
			jd[1].set_control_mode(ECS_SYNAPTICON_JD::FREE_TO_MOVE);
			// axis3
			jd[2].ctrl_gain.kp = 0.;
			jd[2].ctrl_gain.kd = 2.;
			jd[2].set_control_mode(ECS_SYNAPTICON_JD::FREE_TO_MOVE);
			break;
		default:
			jd[0].ctrl_gain.kp = 0.;
			jd[0].ctrl_gain.kd = 0.;
			jd[0].set_control_mode(ECS_SYNAPTICON_JD::IDLE);
			// axis2
			jd[1].ctrl_gain.kp = 0.;
			jd[1].ctrl_gain.kd = 0.;
			jd[1].set_control_mode(ECS_SYNAPTICON_JD::IDLE);
			// axis3
			jd[2].ctrl_gain.kp = 0.;
			jd[2].ctrl_gain.kd = 0.;
			jd[2].set_control_mode(ECS_SYNAPTICON_JD::IDLE);

			break;
	}
}
int main(int argc, char **argv)
{

	signal(SIGINT, stop_system);
	signal(SIGTERM, stop_system);


	/* Avoids memory swapping for this program */
	mlockall(MCL_CURRENT|MCL_FUTURE);

	// start tcp server

	tcp_server.start();
	
	// if a DIO Board exists like when using CB, slave pos = 1 
	ecat_master.set_first_slave_position(1);
 	// Setup and Add slave to ecat master
	for(int i =0;i<3;i++)
	{
		jd[i].setup();
		ecat_master.add_slave(&jd[i].ec_slave);
	}
	ecs_et.setup();
	ecat_master.add_slave(&ecs_et.ec_slave);

	
	

	// Setup PDO Domain
	ecat_master.setup_pdo_domain();

	// if SDO process is needed, add here.

	// Activate ecat master (activate OP mode) and get the pointer of pdo data
	if(ecat_master.activate_master()!=0)
	{
		exit(1);
	}
	// Update Core PDO data pointer;
	for(int i =0;i<3;i++)
	{
		jd[i].update_PDO_pointer();
	}
	ecs_et.update_PDO_pointer();

	// for(auto &c:core)
	// 	c.update_PDO_pointer();

	cb_at_pdo = [](void *master){ callback_at_pdo_process(master); };
	ecat_master.add_callback_at_pdo_process(cb_at_pdo);

	cb_after_pdo = [](void *master){ callback_after_pdo_process(master); };
	ecat_master.add_callback_after_pdo_process(cb_after_pdo);
	
	InitHardware();
	
	// Start cyclic pdo process
	ecat_master.start_cyclic_pdo_process();
	usleep(200000);

	for(auto &j:jd)
	{
		j.rx_pdo.mode_of_operation = 10;  //CST
		j.rx_pdo.target_torque = 0;
	}
	
	// select gain set
	set_ctrl_mode_and_gain(ECS_SYNAPTICON_JD::FREE_TO_MOVE);
	//set servo on and Stop
	for(auto &j:jd)
	{
		j.set_servo(true);
	}


	bool run = true;
	bool free_to_move = true;
	bool is_mode_changed = true; // free to move <-> stop to move
	uint32_t switch_input = 0, switch_input_pre = 0;

	bool jd_stopped_abnormally = false;

	uint32 run_cnt = 0;

	while(run)
	{
		display_data();
		// check jd state
		for(auto &j:jd)
		{
			if(j.stopped_abnormally)
				jd_stopped_abnormally =true;
		}

		// check switch
		switch_input = ecs_et.tx_pdo.DI;
		if(switch_input != switch_input_pre)
		{
			if ( (switch_input & 0x04) == 0x04 )  // upper first switch
			{
				free_to_move = true;
				is_mode_changed = true;
			}
			else if ( (switch_input & 0x08) == 0x08)  // upper second switch
			{
				free_to_move = false;
				is_mode_changed = true;
			}
			else if ( (switch_input & 0x01) == 0x01)  // upper third switch
			{
				free_to_move = true;
				is_mode_changed = true;
				for(auto &j:jd)
				{
					j.set_servo(true);
					j.stopped_abnormally = false;
				}
				jd_stopped_abnormally = false;
			}

		}
		switch_input_pre = switch_input;


		if(kb_hit())
		{
			//printf("\n \"%c\" pressed ! \n",getch());
			int ch = getch();
			if (  (ch =='f' ) || ( ch=='F') )  // 
			{
				free_to_move = true;
				is_mode_changed = true;
			}
			else if (  (ch =='s' ) || ( ch=='S') )  // 
			{
				free_to_move = false;
				is_mode_changed = true;
			}
			else if ( (ch =='q' ) || ( ch=='Q') ) // idle
			{
				jd[0].rx_pdo.target_torque = 0;
				jd[1].rx_pdo.target_torque = 0;
				jd[2].rx_pdo.target_torque = 0;

				ecs_et.rx_pdo.DO = 0x00;		// set the all of switch LED to be off
				printf("\n Program Terminated ! \n");
				run = false;
			}
		}

		if((is_mode_changed)&&(!jd_stopped_abnormally))
		{
			if(free_to_move)
			{
				set_ctrl_mode_and_gain(ECS_SYNAPTICON_JD::FREE_TO_MOVE);
				for(int i=0;i<3;i++)
					ecs_et.update_MIT_Command(i, ecs_et.axis_state[i].q, 0.0,0.0,0.0,0.1) ;		
				ecs_et.rx_pdo.DO = 0x01; 		// set the LED of 1st switch to be on
				printf("\n FREE to move ! \n");
			}
			else
			{
				set_ctrl_mode_and_gain(ECS_SYNAPTICON_JD::STOP_TO_MOVE);
				for(int i=0;i<3;i++)
					ecs_et.update_MIT_Command(i, ecs_et.axis_state[i].q, 0.0,0.0,30.0,1.0) ;
				ecs_et.rx_pdo.DO = 0x02;		// set the LED of 2nd switch to be on
				printf("\n Stop to move ! \n");
			}
			is_mode_changed = false;
		}
		// blinking LEDs if jd stopped abnormally
		if(jd_stopped_abnormally)  
		{
			if( (run_cnt%12)<6)
			{
				ecs_et.rx_pdo.DO = 0x3;
			}
			else
			{
				ecs_et.rx_pdo.DO = 0x0;
			}
		}
		run_cnt ++;
	}

	// Finalize
	stop_system();


    return 0;
}

