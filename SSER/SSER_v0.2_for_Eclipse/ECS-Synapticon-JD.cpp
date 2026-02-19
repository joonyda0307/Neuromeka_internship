#include "ECS-Synapticon-JD.h"
#include "CoE.h"
#include <cmath>

// Slave Information
// Synapticon JDxx with Circulo

static ec_pdo_entry_info_t pdo_entries[40] =
						{   
                            // RxPDO
							{0x6040,	0,	16},	// "Controlword"
							{0x6060,	0,	 8},	// "Modes of operation
							{0x6071,	0,	16},	// "Target Torque"
							{0x607a,	0,	32},	// "Target position"
							{0x60ff,	0,	32},	// "Target velocity"
							{0x60b2,	0,	16},	// "Torque offset"
							{0x2701,	0,	32},	// "Tuning command"
							{0x60fe,	1,	32},	// "Physical outputs"
							{0x60fe,	2,	32},	// "Bit mask"
							{0x2703,	0,	32},	// "User MOSI"
							{0x60b1,	0,	32},	// "Velocity offset"    // 11 items 35bytes
  
                           // TxPDO
							{0x6041,	0,	16},	// "Statusword"
							{0x6061,	0,	 8},	// "Modes of operation display"
							{0x6064,	0,	32},	// "Position actual value"
							{0x606c,	0,	32},	// "Velocity actual value"
							{0x6077,	0,	16},	// "Torque actual value"
							{0x2401,	0,	16},	// "Analog input 1"
							{0x2402,	0,	16},	// "Analog input 2"
							{0x2403,	0,	16},	// "Analog input 3"
							{0x2404,	0,	16},	// "Analog input 4"
							{0x2702,	0,	32},	// "Tuning status"
							{0x60fd,	0,	32},	// "Digital inputs"
							{0x2704,	0,	32},	// "User MISO"
							{0x20f0,	0,	32},	// "Timestamp"
							{0x60fc,	0,	32},	// "Position demand internal value"
							{0x606b,	0,	32},	// "Velocity demand value"
							{0x6074,	0,	16},	// "Torque demand"      // 16 items 47bytes
						};

static EC_SLAVE_INFO slave_info(	0x000022d2,		// vendor id
                            0x00000301,		// prod. id
                            27,				// num of pdo entries
                            35,             // rx pdo size in byte (master-->slave)
                            47,				// tx pdo size in byte
                            pdo_entries);

void saturate(float &v, float max)
{
	max = abs(max);

	if(v >  max)
	{
		v = max;		
	}
	if(v < -max)
	{
		v = -max;
	}
}

void ECS_SYNAPTICON_JD::setup(void)
{
    // prepare slave setup data
    slave_setup_data.vendor_id = slave_info.vendor_id;
    slave_setup_data.product_code = slave_info.product_code;
    slave_setup_data.pdo_entry_info = slave_info.pdo_entries;
    slave_setup_data.pdo_entry_count = slave_info.num_of_pdo_entries;
    slave_setup_data.rx_pdo_data_size = slave_info.rx_pdo_data_size;
    slave_setup_data.tx_pdo_data_size = slave_info.tx_pdo_data_size;
    slave_setup_data.pdo_data_size = slave_info.rx_pdo_data_size+slave_info.tx_pdo_data_size;
    
    // DC Sync0 configuration for Synapticon Circulo drives
    // Note: If dc_sync_enabled = true, sync_info must also be configured properly
    //       Otherwise PDO registration will fail
    // slave_setup_data.dc_sync_enabled = true;   // Enable this when sync_info is configured
    slave_setup_data.dc_sync_enabled = false;     // FreeRun mode (v0.1 compatible)

    // initialize slave setup data
    ec_slave.init_setup_data(slave_setup_data);

    // set callback
    slave_pdo_callback = [this](void* master){pdo_callback(master);};
    ec_slave.set_callback_pdo_process(slave_pdo_callback);

    // default value --> 없으면 OP모드로 가지 않음.
    rx_pdo.mode_of_operation = 0x0;  // 모드 선택하면 안됨.
    rx_pdo.target_torque     = 0;    // Enable 전에는 0Nm로 시작
    rx_pdo.torque_offset     = 0;

    // update date parameters from defaul values
    update_parameters();
}
void ECS_SYNAPTICON_JD::set_gear_ratio(double gr)
{
    gear_ratio = gr;
    if(gear_ratio > 0.0)
        move_direction = 1.0;
    else
        move_direction = -1.0;
}
void ECS_SYNAPTICON_JD::update_parameters(void)
{
    // input_enc_cnt_to_rad = input_encoder_direction/input_encoder_resoultion/gear_ratio*PI2;
    // output_enc_cnt_to_rad = output_encoder_direction/output_encoder_resoultion*PI2/101.0;
    // torque_cnt_to_Nm = torque_direction*torque_cnt_to_current*K_t*gear_ratio;
    // max_torque = max_current*K_t*gear_ratio;

    // joint_control.joint_inertia = joint_inertia;
}
void ECS_SYNAPTICON_JD::update_PDO_pointer(void)
{
    pPDO_DATA = ec_slave.get_pdo_data_pointer();
}

void ECS_SYNAPTICON_JD::set_servo(bool on)
{
    if(on)
    {
        servo_on = true;
    }
    else
    {
        servo_on = false;
    }
}

#define STATUSWORD_READY_TO_SWITCH_ON_BIT     0
#define STATUSWORD_SWITCHED_ON_BIT            1
#define STATUSWORD_OPERATION_ENABLED_BIT      2
#define STATUSWORD_FAULT_BIT                  3


int ECS_SYNAPTICON_JD::update_mode_of_operation_safe(bool ethercat_link_ok=true, bool pdo_valid=true)
{
    // 1. EtherCAT 통신 상태 확인
    if (!ethercat_link_ok || !pdo_valid)
    {
        return -1;
    }
  
    uint16_t status = tx_pdo.statusword;

    // 2. 이미 Operation Enabled 상태
    if (status & (1 << STATUSWORD_OPERATION_ENABLED_BIT))
    {
        if(!servo_on)
            rx_pdo.controlword = 0x07;  // Disable operation if servo_on is false
        return 0;
    }

    // 3. Fault 상태
    if (status & (1 << STATUSWORD_FAULT_BIT))
    {
        rx_pdo.controlword = 0x80; // Fault Reset
        return 0;
    }

    // 4. Not Ready to Switch On 또는 Switch On Disabled
    if (!(status & (1 << STATUSWORD_READY_TO_SWITCH_ON_BIT)))
    {
        rx_pdo.controlword = 0x06; // Shutdown -> Ready to Switch On
        return 0;
    }
    
    // 5. Ready To Switch On 상태 (bit0=1, bit1=0)
    if (!(status & (1 << STATUSWORD_SWITCHED_ON_BIT)))
    {
        rx_pdo.controlword = 0x07; // Switch On
        return 0;
    }

    // 6. Switched On 상태 (bit0=1, bit1=1, bit2=0) -> Enable Operation
    if(servo_on)
       rx_pdo.controlword = 0x0F; // Enable Operation
 
    return 0;
}



int ECS_SYNAPTICON_JD::update_mode_of_operation(void)
{
  

    if (!(tx_pdo.statusword & (1<<STATUSWORD_SWITCHED_ON_BIT)))
    {
        if (!(tx_pdo.statusword & (1<<STATUSWORD_READY_TO_SWITCH_ON_BIT)))
        {
            if ((tx_pdo.statusword & (1<<STATUSWORD_FAULT_BIT)))
            {
                rx_pdo.controlword = 0x80; //fault reset
            }
            else
            {
                rx_pdo.controlword = 0x06; //shutdown
            }
        }
        else
        {
            rx_pdo.controlword = 0x07; //switch on
            connected=true;
        }
    }
    else
    {
        rx_pdo.controlword  = 0x0F; //switch on
        connected=true;
    }
    return 0;
}
void ECS_SYNAPTICON_JD::decode_pdo_tx_data(void)
{
    pos = (float)tx_pdo.position_actual/1048576.*PI2/gear_ratio;
    vel = (float)tx_pdo.velocity_actual*vel_feedback_unit/gear_ratio;
    torque = (float)tx_pdo.torque_actual*torque_unit*gear_ratio;

    if( abs(vel) > 1.5)
    {
        set_servo(false);
        stopped_abnormally = true;
    }
}

void ECS_SYNAPTICON_JD::encode_pdo_rx_data(void)
{
}

void ECS_SYNAPTICON_JD::update_slave_data(void)
{
    if(pPDO_DATA!=NULL)
        memcpy(&(tx_pdo.ecat_tx_buf[0]), pPDO_DATA+slave_info.rx_pdo_data_size,slave_info.tx_pdo_data_size);
    decode_pdo_tx_data();
}
void ECS_SYNAPTICON_JD::update_command_data(void)
{
    encode_pdo_rx_data();
    if( (control_mode == FREE_TO_MOVE) || (control_mode == STOP_TO_MOVE) )
    {
        float tor = ctrl_gain.kp*(pos_d-pos) - ctrl_gain.kd*vel + torque_g_comp;
        saturate(tor, max_torque);
        set_torque(tor);
    }
    if(pPDO_DATA!=NULL)
        memcpy(pPDO_DATA,&(rx_pdo.ecat_rx_buf[0]),slave_info.rx_pdo_data_size);
}

// callback at pdo processing
void ECS_SYNAPTICON_JD::pdo_callback(void *m)
{
    //ECRTMaster *master = (ECRTMaster *)m;

    ecrt_slave_config_state(ec_slave.config, &ec_slave.state);
    
    // PDO 데이터 읽기 및 CiA402 상태 머신은 항상 실행
    update_slave_data();
    update_mode_of_operation_safe();
    update_command_data();  // controlword 전송을 위해 항상 호출
}

void ECS_SYNAPTICON_JD::set_control_mode(CONTROL_MODE cm)
{
    control_mode_pre = control_mode;
    control_mode = cm;
    switch (control_mode)
    {
    case IDLE:
        ctrl_gain.kp = 0.0;
        ctrl_gain.kd = 0.0;
        ctrl_gain.ki = 0.0;
        break;
    
    default:
        break;
    }
}
void ECS_SYNAPTICON_JD::set_torque(float tor)
{
    rx_pdo.target_torque = (int16_t)(tor/gear_ratio/torque_unit+0.5);
    torque_d = tor;
}

void ECS_SYNAPTICON_JD::update_MIT_Command(int axis, float q_d, float v_d, float t_d, float kp, float kd)
{
    //ECS_SYNAPTICON_JD::RxPDO &cmd 	= rx_pdo;

    // if(axis == 0)
    // {
	// 	cmd.axis1_target_pos 	= q_d ;
    //     cmd.axis1_target_vel 	= v_d;
    //     cmd.axis1_torque 		= t_d;
    //     cmd.axis1_kp 			= kp;
    //     cmd.axis1_kd 			= kd;
    // }
    // else if(axis == 1)
    // {
	// 	cmd.axis2_target_pos 	= q_d ;
    //     cmd.axis2_target_vel 	= v_d;
    //     cmd.axis2_torque 		= t_d;
    //     cmd.axis2_kp 			= kp;
    //     cmd.axis2_kd 			= kd;
    // }
    // else if(axis == 2)
    // {
	// 	cmd.axis3_target_pos 	= q_d ;
    //     cmd.axis3_target_vel 	= v_d;
    //     cmd.axis3_torque 		= t_d;
    //     cmd.axis3_kp 			= kp;
    //     cmd.axis3_kd 			= kd;
    // }
}

