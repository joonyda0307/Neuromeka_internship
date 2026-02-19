//! \file SystemInterface_EtherCAT_NRMK_Drive_CST_NonDC.h
//!
//! \brief Automatically generated header file for the EtherCAT system interface
//!
// This file is part of NRMKPlatform SDK, Windows-based development tool and SDK
// for Real-time Linux Embedded EtherCAT master controller (STEP)
//
// Copyright (C) 2013-2015 Neuromeka <http://www.neuromeka.com>

#ifndef ECRTOBJECT_H_
#define ECRTOBJECT_H_

#pragma once 

#include <stdint.h>
#include <unistd.h>
#include <vector>
#include <functional>

#include <ecrt.h>

// xenomai
#include <native/task.h>
#include <native/timer.h>
#include <native/mutex.h>
#include <rtdk.h>			//The rdtk real-time printing library



#define EC_STATE_INIT 	(0x01)
#define EC_STATE_PREOP 	(0x02)
#define EC_STATE_SAFEOP	(0x04)
#define EC_STATE_OP 	(0x08)

#define SET_SLAVE_POS_AUTO (-1)

using namespace std;
using Callback_ECRT_Master = std::function<void(void *)>; 

// For slave information
struct EC_SLAVE_INFO 
{
	uint32_t 	vendor_id 			;
	uint32_t 	product_code 		;
	uint16_t 	num_of_pdo_entries 	;
	uint16_t 	rx_pdo_data_size 	; 			// size in byte
	uint16_t 	tx_pdo_data_size 	; 			// size in byte
	ec_pdo_entry_info_t *pdo_entries;

	EC_SLAVE_INFO(uint32_t _vendor_id, uint32_t _product_code, 
					uint16_t _num_of_pdo_entries, 
					uint16_t _rx_pdo_data_size, uint16_t _tx_pdo_data_size,
					ec_pdo_entry_info_t *_pdo_entries )
					:vendor_id(_vendor_id), product_code(_product_code),
					 num_of_pdo_entries(_num_of_pdo_entries), 
					 rx_pdo_data_size(_rx_pdo_data_size),
					 tx_pdo_data_size(_tx_pdo_data_size),
					 pdo_entries(_pdo_entries)
	{
		pdo_entries = new ec_pdo_entry_info_t[num_of_pdo_entries];
		for(int i=0;i<num_of_pdo_entries;i++)
		{
			pdo_entries[i] = _pdo_entries[i];
		}
	}
	~EC_SLAVE_INFO()
	{
		delete[] pdo_entries; 
	}
};

class ECRTSlave
{
public:
	typedef struct
	{
		uint32_t 	vendor_id,
					product_code;

		uint16_t	alias = 0;
		uint16_t	position = 0;			// Slave position at PDO

		uint16_t	pdo_entry_count;
		uint8_t		*pdo_data_ptr;
		uint16_t	pdo_data_size;
		uint16_t	rx_pdo_data_size;
		uint16_t	tx_pdo_data_size;
		uint16_t	pdo_data_ptr_offset;
		ec_pdo_entry_info_t *pdo_entry_info;
		uint32_t	*pdo_entry_offset;			//array
		uint32_t	*pdo_entry_bit_position;	//array
		ec_sync_info_t *sync_info = NULL;		// Sync Manager & PDO configuration
		
		// DC Sync configuration
//		bool		dc_sync_enabled = false;	// DC Sync0 enable flag (true for JD10, false for GSA56)
	}SETUP_DATA;
	SETUP_DATA 			setup;

	ec_slave_config_t 	*config = NULL;
	ec_slave_config_state_t state;
 
	ec_master_t *master_connected;

	
private:
	Callback_ECRT_Master cb_at_pdo_process; 		// call back after PDO Tx Processing
	Callback_ECRT_Master cb_after_pdo_process; 	// call back after PDO Processing 

/// Functions
public:

	ECRTSlave()
	{
		// init variables
		master_connected = NULL;
	}
	~ECRTSlave()
	{
		delete_pdo_entry_offset_and_bit_position_array();
	}
	void build_pdo_entry_offset_and_bit_position_array()
	{
		delete_pdo_entry_offset_and_bit_position_array();
		setup.pdo_entry_offset = new uint32_t[setup.pdo_entry_count];
		setup.pdo_entry_bit_position = new uint32_t[setup.pdo_entry_count];
	}
	void delete_pdo_entry_offset_and_bit_position_array()
	{
		if(setup.pdo_entry_offset)
			delete[] setup.pdo_entry_offset;
		if(setup.pdo_entry_bit_position)
			delete[] setup.pdo_entry_bit_position;

	}
	int init_setup_data(SETUP_DATA &sd)
	{
		setup= sd;
		build_pdo_entry_offset_and_bit_position_array();
		return 0;
	}

	uint16_t get_pdo_data_size(void)
	{
		return setup.pdo_data_size;
	}
	void set_pdo_data_size(uint16_t size)
	{
		setup.pdo_data_size = size;
	}
	void set_pdo_data_pointer(uint8_t *datagram_ptr)
	{
		setup.pdo_data_ptr = datagram_ptr + setup.pdo_data_ptr_offset;
	}
	uint8_t* get_pdo_data_pointer(void)
	{
		return setup.pdo_data_ptr;
	}

	void set_pdo_data_pointer_offset(uint16_t ptr_offset)
	{
		setup.pdo_data_ptr_offset = ptr_offset;
	}
	void set_callback_pdo_process(Callback_ECRT_Master cb)
	{
		if(cb) // check if null
			cb_at_pdo_process = cb;
	}
	void set_callback_after_pdo_process(Callback_ECRT_Master cb)
	{
		if(cb) // check if null
			cb_after_pdo_process = cb;
	}

	Callback_ECRT_Master get_callback_at_pdo_process(void)
	{
		return cb_at_pdo_process;
	}
	Callback_ECRT_Master get_callback_after_pdo_process(void)
	{
		return cb_after_pdo_process;
	}

	void set_ecrt_master_connected(ec_master_t *m)
	{
		master_connected = m;
	}
	/////////////////////////////////////////////
	// SDO Interface
	int writeSDO(	uint16_t 	index,		/**< Index of the SDO. 				*/
					uint8_t 	subindex, 	/**< Subindex of the SDO. 			*/
					uint8_t 	*data, 		/**< Data buffer to download. 		*/
					size_t 		data_size 	/**< Size of the data buffer. 		*/
				)
	{
		uint32_t abort_code;

		if(master_connected)

			return ecrt_master_sdo_download(
						master_connected, setup.position, index, subindex,
						data, data_size, &abort_code );
		else
			return -1;
	}
private:
};


class ECRTMaster
{ 
private:
/// Defines

public:

	enum
	{
		NONE 	= 0x00,
		INIT	= 0x01,
		PRE_OP 	= 0x02,
		SAFE_OP = 0x04,
		OP 		= 0x08
	} MS_STATE;

	int num_of_slave = 0;


/// Variables
private:
	ec_master_t	*master = NULL;
public:
	RTIME start_clock, current_clock;
	double current_time, process_time;

private:
	// EtherCAT Domain related
	ec_pdo_entry_reg_t 	*pdo_entry_regs;
	int 				pdo_entry_total_count;
	uint16_t			pdo_data_size_in_byte;
	ec_domain_t 		*domain;				//working domain for all working process data
	uint8_t				*domain_pd;				// process data in working domain

	// Slave Stack
	vector <ECRTSlave*> slave_stack;
	uint16_t			slave_count;			//Number of Connected Slave(s)

	// For setting the position of the first slave
	int first_slave_position = 0;

	// Callback Stack
	// callback functions of this stack will be called after PDO Tx Processing in stacked order
	vector <Callback_ECRT_Master> cb_stack_at_pdo_process;  
	// callback functions of this stack will be called in stacked order after all PDO Processing is finished 
	vector <Callback_ECRT_Master> cb_stack_after_pdo_process;  

	// RT Control
	RT_TASK cyclic_pdo_process_task;
	unsigned int master_cycle_time_ns;
	bool pdo_task_is_run = false;

///	Functions
public:
	ECRTMaster()
	{
//		pdo_entry_regs = nullptr;
		pdo_entry_total_count = 0;
		pdo_data_size_in_byte = 0;
		master_cycle_time_ns = 250000;
		start_clock = rt_timer_read();
		initialize();
	}
	~ECRTMaster()
	{
		deinit();
	}
	void set_first_slave_position(int pos)
	{
		first_slave_position = pos;
	}
	void add_slave(ECRTSlave* slave, int slave_pos = SET_SLAVE_POS_AUTO)
	{
		if(slave_pos == SET_SLAVE_POS_AUTO) // auto-set slave position. first position is 0
		{
			slave->setup.position = first_slave_position + slave_stack.size();
		}
		else if(slave_pos >= 0)
		{
			slave->setup.position = slave_pos;
		}
		slave_stack.push_back(slave);
		slave_count = slave_stack.size();

		pdo_entry_total_count += slave->setup.pdo_entry_count;

		printf("Num of PDO Entries of slave %d:%d, PDO offset:%d\n",
				slave->setup.position, slave->setup.pdo_entry_count,pdo_data_size_in_byte);
		slave->set_pdo_data_pointer_offset(pdo_data_size_in_byte); 	
		pdo_data_size_in_byte += slave->get_pdo_data_size();
		
		add_slave_callbacks(slave);	
		slave->set_ecrt_master_connected(master); //slave�뿉寃� 留덉뒪�꽣�쓽 �룷�씤�꽣瑜� �쟾�떖
	}
	void add_slave_callbacks(ECRTSlave *slave)
	{
		add_callback_at_pdo_process(slave->get_callback_at_pdo_process());
		add_callback_after_pdo_process(slave->get_callback_after_pdo_process());
	}
	size_t add_callback_at_pdo_process(Callback_ECRT_Master cb)
	{
		if(cb)
		{
			cb_stack_at_pdo_process.push_back(cb);
		}
		return cb_stack_at_pdo_process.size();
	}
	size_t add_callback_after_pdo_process(Callback_ECRT_Master cb)
	{
		if(cb)
		{
			cb_stack_after_pdo_process.push_back(cb);
		}
		return cb_stack_after_pdo_process.size();
	}


	int initialize(void)
	{
		/* initialize Master	--------------------------------------------------------------*/

		master = ecrt_request_master(0); 
		if (!master)
		{
			printf("Unable to get requested master.\n");
			return -1;
		}
		return 0;
	}
/// Get slave config, Create pdo domain and Get the pointer of the pdo data

	void init_pdo_entry_regs(void)
	{
		delete_pdo_entry_regs();
		pdo_entry_regs = new ec_pdo_entry_reg_t[pdo_entry_total_count+1];
		pdo_entry_regs[pdo_entry_total_count] = {};
	}
	void delete_pdo_entry_regs(void)
	{
		if(pdo_entry_regs)
			delete[] pdo_entry_regs;
	}

	int setup_pdo_domain(void)
	{
		int err;

		/* Create Domains	--------------------------------------------------------------*/
		domain = ecrt_master_create_domain(master);
		if (domain == NULL)
		{
			printf("Creating PDO Domain failed!\n");
			ecrt_release_master(master);
			return -1;
		}

		/* Slave Configuration -----------------------------------------------------------*/
		for(auto slave: slave_stack)
		{
			// Get slave configuration
			slave->config = ecrt_master_slave_config(
					master, 0, slave->setup.position,
					slave->setup.vendor_id,slave->setup.product_code);

			if (slave->config == NULL)
			{
				printf("There is no configuration on slave!\n");
				return -1;
			}

			// Configure PDOs (Sync Managers) - Optional: explicit PDO mapping
			// Note: If this is called, ALL slaves must have matching sync_info configured
			//       If not called, EtherLab uses slave's default EEPROM PDO mapping (v0.1 behavior)
			// if (slave->setup.sync_info != NULL)
			// {
			// 	if (ecrt_slave_config_pdos(slave->config, EC_END, slave->setup.sync_info))
			// 	{
			// 		printf("Failed to configure PDOs for slave %d!\n", slave->setup.position);
			// 		return -1;
			// 	}
			// 	printf("ECAT Master: PDO Configuration for slave %d FINISHED!\n", slave->setup.position);
			// }

			// Configure DC - Optional: Distributed Clocks synchronization
			// Note: If not called, slaves run in FreeRun mode (v0.1 behavior)
			// if (slave->setup.dc_sync_enabled) {
			// 	ecrt_slave_config_dc(slave->config, 0x0300, master_cycle_time_ns, 0, 0, 0);
			// } else {
			// 	ecrt_slave_config_dc(slave->config, 0, 0, 0, 0, 0);
			// }
		}
		printf("ECAT Master: PDO Configuration FINISHED!\n");

		/* Build pdo_entry registers  ----------------------------------------------------*/

		init_pdo_entry_regs();
		printf("ECAT Master: Total Number of PDO Entries: %d\n", pdo_entry_total_count);

		int reg_count = 0;
		for (auto slave: slave_stack)
		{
			for(int i=0;i<slave->setup.pdo_entry_count;i++)
			{
				pdo_entry_regs[reg_count].alias 		= slave->setup.alias;
				pdo_entry_regs[reg_count].position 		= slave->setup.position;
				pdo_entry_regs[reg_count].vendor_id 	= slave->setup.vendor_id;
				pdo_entry_regs[reg_count].product_code	= slave->setup.product_code;
				pdo_entry_regs[reg_count].index			= slave->setup.pdo_entry_info[i].index;
				pdo_entry_regs[reg_count].subindex		= slave->setup.pdo_entry_info[i].subindex;
				pdo_entry_regs[reg_count].offset		= &(slave->setup.pdo_entry_offset[i]);
				pdo_entry_regs[reg_count].bit_position	= &(slave->setup.pdo_entry_bit_position[i]);
				reg_count++;
			}
		}
		printf("ECAT Master: Register Count: %d\n", reg_count);
		printf("ECAT Master: PDO Entry Registers Initialization FINISHED!\n");


		/* Register Entries	--------------------------------------------------------------*/
		// Debug: print all PDO entries before registration
		printf("=== PDO Entry List ===\n");
		for(int i = 0; i < pdo_entry_total_count; i++)
		{
			printf("[%3d] pos=%d, vid=0x%08X, pid=0x%08X, idx=0x%04X, sub=%d\n",
				i, pdo_entry_regs[i].position, pdo_entry_regs[i].vendor_id,
				pdo_entry_regs[i].product_code, pdo_entry_regs[i].index, 
				pdo_entry_regs[i].subindex);
		}
		printf("======================\n");
		
		err = ecrt_domain_reg_pdo_entry_list(domain, pdo_entry_regs);
		if( err )
		{
			printf("Registering PDO Entries failed! Error Code: %d\n", err);
			deinit();
			return -1;;
		}
		else
		{
			printf("ECAT Master: PDO Entry Registration FINISHED!\n");
		}

		return 0;
	}


///	Activate Master - Change to Op State------------------------------------------------*/
	int activate_master(void)
	{
		if (master)
		{
			//printf("Activating master...");
			if (ecrt_master_activate(master))
			{
				printf("Master Activation failed.\n");
				//deinit();
				return -1;
			}
			usleep(1000);

			// Acquire PDO Domains
			if (!(domain_pd = ecrt_domain_data(domain)))
			{
				printf("Failed to initialize Domain data pointer.\n");
				//deinit();
				return -1;
			}
			// Setup PDO data pointer of each slaves
			for(auto slave: slave_stack)
			{
				slave->set_pdo_data_pointer(domain_pd); 
			}

			ecrt_master_send(master);
			ecrt_master_receive(master);
			
			printf("ECAT Master: Activated!\n");
		}
		else
		{
			printf("Master is not initialized.\n");
			deinit();
			return -1;
		}

		return 0;
	}
	uint8_t* get_pdo_data_pointer()
	{
		return domain_pd;
	}

	int start_cyclic_pdo_process(void)
	{
		int err;
		pdo_task_is_run = true;
	
		err = rt_task_create(&cyclic_pdo_process_task, "Cyclic PDO Processing Task", 0, 50, 0);
		if(err != 0) printf("PDO Process Task Creation Error:%d\n",err);
		err = rt_task_start(&cyclic_pdo_process_task, &cyclic_pdo_process, this);
		if(err != 0) printf("PDO Process Task Start Error:%d\n",err);


		return 0;
	}
	void stop_cyclic_pdo_process(void)
	{
		pdo_task_is_run = false;
	}
	static void cyclic_pdo_process(void *ecat_master)
	{
		ECRTMaster *this_master = static_cast<ECRTMaster *>(ecat_master);

		rt_task_set_periodic(NULL, TM_NOW, this_master->master_cycle_time_ns);
		printf("ECAT Master: Cyclic PDO Processing STARTED!\n");
		while (this_master->pdo_task_is_run)
		{
			rt_task_wait_period(NULL); 
			
			this_master->current_clock = rt_timer_read()-this_master->start_clock;
			this_master->current_time = (double)this_master->current_clock/1.e9;
			this_master->processPDO();
			this_master->process_time = (long) (rt_timer_read() - this_master->current_clock - this_master->start_clock);
		}
		//this_master->processPDO();
		printf("ECAT Master: Cyclic PDO Processing STOPPED!\n");
	}

	void processPDO(void)
	{
		ecrt_master_receive(master); 		//RECEIVE A FRAME
		ecrt_domain_process(domain);

		for(auto& callback : cb_stack_at_pdo_process)
		{
			if(callback)
				callback(this);
		}
		ecrt_domain_queue(domain);
		ecrt_master_send(master); 			//SEND ALL QUEUED DATAGRAMS

		for(auto& callback : cb_stack_after_pdo_process)
		{
			if(callback)
				callback(this);
		}

	}

	int deinit()
	{
		printf("ECAT Master: Master Released!\n");
		ecrt_release_master(master);

		delete_pdo_entry_regs();
		master = NULL;

		return 0;
	}

	

	int get_slave_info(void)
	{
		    return 0;
	}

	int getDomainStatus()
	{
		ec_domain_state_t ds = {};
		ecrt_domain_state(domain, &ds);

		return (int) ds.wc_state;
	}
	int getMasterStatus(unsigned int & NumSlaves, unsigned int & State)
	{
		ec_master_state_t ms;
		ecrt_master_state(master, &ms);

		if (ms.link_up)
		{
			NumSlaves = ms.slaves_responding;

			if (ms.al_states & OP)
				State = OP;
			else if (ms.al_states & SAFE_OP)
				State = SAFE_OP;
			else if (ms.al_states & PRE_OP)
				State = PRE_OP;
			else
				State = INIT;

			return 1;
		}
		else
		{
			NumSlaves = 0;
			State = 0x00;

			return 0;
		}
	}
	bool is_OP_State(void)
	{
		unsigned int num_of_slave = 0;
		unsigned int state ;
		bool ret;
	
		getMasterStatus( num_of_slave, state);
		if(state == OP)
			ret = true;
		else
			ret = false;

		return ret;
	}

	private:

};


#endif /* ECRTOBJECT_H_ */
