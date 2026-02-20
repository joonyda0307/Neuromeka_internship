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


// EtherCAT
#include "ECRTObject.h"
// EC Slave
#include "ECS-Synapticon-JD.h"
#include "ECS-ET-3AxisController.h"
// #include "ECS-NRMK-IOModule.h"  // Not needed when using v0.1 style PDO registration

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

// 占쎌읈占쎈열 癰귨옙占쎈땾 占쎄퐨占쎈섧

ECS_SYNAPTICON_JD jd[3];
ECS_ET_3AXIS_CONTROLLER ecs_et;
// ECS_NRMK_IOMODULE ecs_io;  // Not needed when using v0.1 style PDO registration
ECRTMaster ecat_master;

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

int InitHardware() // core instance 占쎄문占쎄쉐占쎌뜎 占쎄텢占쎌뒠占쎈퉸占쎈튊占쎈맙.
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
    newt.c_lflag &= ~(ICANON | ECHO); // 甕곌쑵�쓠筌띻낫�궢 占쎈퓠�굜占� 占쎄괴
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
// CiA402 State name from StatusWord (for JD10 and GSA56)
const char* get_cia402_state_str(uint16_t sw)
{
	if (sw & 0x08) return "FLT";   // Fault (bit 3)
	if ((sw & 0x6F) == 0x27) return "OP ";  // Operation Enabled
	if ((sw & 0x6F) == 0x23) return "SON";  // Switched On
	if ((sw & 0x6F) == 0x21) return "RDY";  // Ready to Switch On
	if ((sw & 0x4F) == 0x40) return "DIS";  // Switch On Disabled
	if ((sw & 0x4F) == 0x0F) return "QST";  // Quick Stop Active
	return "---";
}

const char* get_gsa_state_str(CiA402State_t state)
{
	switch(state) {
		case CIA402_NOT_READY_TO_SWITCH_ON: return "NRD";
		case CIA402_SWITCH_ON_DISABLED:     return "DIS";
		case CIA402_READY_TO_SWITCH_ON:     return "RDY";
		case CIA402_SWITCHED_ON:            return "SON";
		case CIA402_OPERATION_ENABLED:      return "OP ";
		case CIA402_QUICK_STOP_ACTIVE:      return "QST";
		case CIA402_FAULT_REACTION_ACTIVE:  return "FRC";
		case CIA402_FAULT:                  return "FLT";
		default:                            return "---";
	}
}

void display_data()
{
	const unsigned int u_delay = 50000;
	
	if(all_slaves_in_OPMODE())
	{
		// Format: Time | Pos(1-6) | Torque(1-6) | State(1-6) | DI
		printf("\e[32m%5.1f\e[0m|"
			   "Pos:%6.1f %6.1f %6.1f %6.1f %6.1f %6.1f|"
			   "Trq:%5.1f %5.1f %5.1f %5.1f %5.1f %5.1f|"
			   "St:%s %s %s %s %s %s|"
			   "0x%02X \r",
			// Time [sec]
			ecat_master.current_time,
			// Position [deg] - Axis 1~6
			jd[0].pos * RAD2DEG, jd[1].pos * RAD2DEG, jd[2].pos * RAD2DEG,
			ecs_et.axis_state[0].q * RAD2DEG, ecs_et.axis_state[1].q * RAD2DEG, ecs_et.axis_state[2].q * RAD2DEG,
			// Torque [Nm] - Axis 1~6
			jd[0].torque, jd[1].torque, jd[2].torque,
			ecs_et.axis_state[0].t, ecs_et.axis_state[1].t, ecs_et.axis_state[2].t,
			// State - Axis 1~6
			get_cia402_state_str(jd[0].tx_pdo.statusword),
			get_cia402_state_str(jd[1].tx_pdo.statusword),
			get_cia402_state_str(jd[2].tx_pdo.statusword),
			get_gsa_state_str(ecs_et.get_axis_cia402_state(0)),
			get_gsa_state_str(ecs_et.get_axis_cia402_state(1)),
			get_gsa_state_str(ecs_et.get_axis_cia402_state(2)),
			// Digital Input
			ecs_et.tx_pdo.DI
		);
		fflush(stdout);
	}
	else
	{
		printf("Preparing... AL:[%d %d %d %d]   \r",
				jd[0].ec_slave.state.al_state,
				jd[1].ec_slave.state.al_state,
				jd[2].ec_slave.state.al_state,
				ecs_et.ec_slave.state.al_state);
		fflush(stdout);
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
			jd[0].ctrl_gain.kd = 2.0;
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

	// v0.1 style: Skip IO Module (slave 0), only register slaves we need
	// IO Module exists at slave 0, so JD drives start from slave 1
	ecat_master.set_first_slave_position(1);
	
	// Slave 1, 2, 3: Synapticon JD drives
	for(int i =0;i<3;i++)
	{
		jd[i].setup();
		ecat_master.add_slave(&jd[i].ec_slave);
	}
	
	// Slave 4: Endtool 3-Axis Controller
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
	
	// Enable GSA56 endtool axes (CiA402 state machine)
	ecs_et.set_all_servo(true);

	bool run = true;
	bool free_to_move = true;
	bool is_mode_changed = false;
	uint32_t switch_input = 0, switch_input_pre = 0;
	bool jd_stopped_abnormally = false;
	uint32 run_cnt = 0;

	// Apply FREE_TO_MOVE immediately at startup
	printf("\n[Startup] Applying FREE_TO_MOVE mode...\n");
	set_ctrl_mode_and_gain(ECS_SYNAPTICON_JD::FREE_TO_MOVE);
	for(int i=0;i<3;i++)
		ecs_et.update_MIT_Command(i, 0.0, 0.0, 0.0, 0.0, 7);
	ecs_et.rx_pdo.DO = 0x01;  // LED 1 on (FREE mode)
	printf("[Startup] FREE_TO_MOVE applied. Press 'f'=FREE, 's'=STOP, 'r'=Reset, 'q'=Quit\n");
	printf("          Or use hardware buttons: SW1=FREE, SW2=STOP, SW3=Reset\n");

	while(run)
	{
		display_data();
		// check jd state
		for(auto &j:jd)
		{
			if(j.stopped_abnormally)
				jd_stopped_abnormally = true;
		}

		// check switch (DI from GSA56 board)
		switch_input = ecs_et.tx_pdo.DI;
		if(switch_input != switch_input_pre)
		{
			if ( (switch_input & 0x04) == 0x04 )  // upper first switch -> FREE
			{
				free_to_move = true;
				is_mode_changed = true;
			}
			else if ( (switch_input & 0x08) == 0x08)  // upper second switch -> STOP
			{
				free_to_move = false;
				is_mode_changed = true;
			}
			else if ( (switch_input & 0x01) == 0x01)  // upper third switch -> Reset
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
			else if ( (ch =='r' ) || ( ch=='R') ) // reset abnormal state
			{
				for(auto &j:jd)
				{
					j.set_servo(true);
					j.stopped_abnormally = false;
				}
				jd_stopped_abnormally = false;
				free_to_move = true;
				is_mode_changed = true;
				printf("\n[Reset] Servo re-enabled, switching to FREE_TO_MOVE\n");
			}
			else if ( (ch =='q' ) || ( ch=='Q') ) // quit
			{
				jd[0].rx_pdo.target_torque = 0;
				jd[1].rx_pdo.target_torque = 0;
				jd[2].rx_pdo.target_torque = 0;

				ecs_et.rx_pdo.DO = 0x00;		// Turn off all LEDs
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
					ecs_et.update_MIT_Command(i, ecs_et.axis_state[i].q, 0.0,0.0,0.0,7) ;
				ecs_et.rx_pdo.DO = 0x01; 		// LED 1 on (FREE mode)
				printf("\n FREE to move ! \n");
			}
			else
			{
				set_ctrl_mode_and_gain(ECS_SYNAPTICON_JD::STOP_TO_MOVE);
				for(int i=0;i<3;i++)
					ecs_et.update_MIT_Command(i, ecs_et.axis_state[i].q, 0.0,0.0,300,10) ;
				ecs_et.rx_pdo.DO = 0x02;		// LED 2 on (STOP mode)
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

