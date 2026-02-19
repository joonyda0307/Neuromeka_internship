#include "ECS-ET-3AxisController.h"
#include "CoE.h"

// Slave Information
// 3Axis Controller Using Endtool board
static ec_pdo_entry_info_t pdo_entries[40] =
						{   //{0x7000,	0,  32},
							{0x7000,	1,	32},	/* ctrl_mode */
							{0x7000,	2,	32},	/* Axis1_target_pos */
							{0x7000,	3,	32},	/* Axis1_target_vel */
							{0x7000,	4,	32},	/* Axis1_torque */
							{0x7000,	5,	32},	/* Axis1_Kp */
							{0x7000,	6,	32},	/* Axis1_Kd */
							{0x7000,	7,	32},	/* Axis2_target_pos */
							{0x7000,	8,	32},	/* Axis2_target_vel */
							{0x7000,	9,	32},	/* Axis2_torque */
							{0x7000,	10,	32},	/* Axis2_Kp */
							{0x7000,	11,	32},	/* Axis2_Kd */
							{0x7000,	12,	32},	/* Axis3_target_pos */
							{0x7000,	13,	32},	/* Axis3_target_vel */
							{0x7000,	14,	32},	/* Axis3_torque */
							{0x7000,	15,	32},	/* Axis3_Kp */
							{0x7000,	16,	32},	/* Axis3_Kd */
							{0x7000,	17,	32},	/* Digital Out */   // RxPDO 
                           
                           // {0x6000,	0,   8},
							{0x6000,	1,	32},	/* Status */
							{0x6000,	2,	32},	/* Axis1_actual_pos */
							{0x6000,	3,	32},	/* Axis1_actual_vel */
							{0x6000,	4,	32},	/* Axis1_actual_torque */
							{0x6000,	5,	32},	/* Axis2_actual_pos */
							{0x6000,	6,	32},	/* Axis2_actual_vel */
							{0x6000,	7,	32},	/* Axis2_actual_torque */
							{0x6000,	8,	32},	/* Axis3_actual_pos */
							{0x6000,	9,	32},	/* Axis3_actual_vel */
							{0x6000,	10,	32},	/* Axis3_actual_torque */
							{0x6000,	11,	32},	/* Sensor_VAL1 */
							{0x6000,	12,	32},	/* Sensor_VAL2 */
							{0x6000,	13,	32},	/* Temperature */
							{0x6000,	14,	32},	/* Digital input */ // TxPDO 
						};
static EC_SLAVE_INFO slave_info(	0x089A,			// vendor id
											0x10000007,		// prod. id
											31,				// num of pdo entries
											68,			    // rx pdo size in byte (master-->slave)
											56,				// tx pdo size in byte
											pdo_entries);



void ECS_ET_3AXIS_CONTROLLER::setup(void)
{
    // prepare slave setup data
    slave_setup_data.vendor_id = slave_info.vendor_id;
    slave_setup_data.product_code = slave_info.product_code;
    slave_setup_data.pdo_entry_info = slave_info.pdo_entries;
    slave_setup_data.pdo_entry_count = slave_info.num_of_pdo_entries;
    slave_setup_data.rx_pdo_data_size = slave_info.rx_pdo_data_size;
    slave_setup_data.tx_pdo_data_size = slave_info.tx_pdo_data_size;
    slave_setup_data.pdo_data_size = slave_info.rx_pdo_data_size+slave_info.tx_pdo_data_size;

    // initialize slave setup data
    ec_slave.init_setup_data(slave_setup_data);

    // set callback
    slave_pdo_callback = [this](void* master){pdo_callback(master);};
    ec_slave.set_callback_pdo_process(slave_pdo_callback);

    // update date parameters from defaul values
    update_parameters();
}
void ECS_ET_3AXIS_CONTROLLER::update_parameters(void)
{
    // input_enc_cnt_to_rad = input_encoder_direction/input_encoder_resoultion/gear_ratio*PI2;
    // output_enc_cnt_to_rad = output_encoder_direction/output_encoder_resoultion*PI2/101.0;
    // torque_cnt_to_Nm = torque_direction*torque_cnt_to_current*K_t*gear_ratio;
    // max_torque = max_current*K_t*gear_ratio;

    // joint_control.joint_inertia = joint_inertia;
}
void ECS_ET_3AXIS_CONTROLLER::update_PDO_pointer(void)
{
    pPDO_DATA = ec_slave.get_pdo_data_pointer();
}

void ECS_ET_3AXIS_CONTROLLER::set_servo(bool on)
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
int ECS_ET_3AXIS_CONTROLLER::update_mode_of_operation(void)
{
    // if (!(state.status & (1<<STATUSWORD_SWITCHED_ON_BIT)))
    // {
    //     if (!(state.status & (1<<STATUSWORD_READY_TO_SWITCH_ON_BIT)))
    //     {
    //         if ((state.status & (1<<STATUSWORD_FAULT_BIT)))
    //         {
    //             command.controlword = 0x80; //fault reset
    //         }
    //         else
    //         {
    //             command.controlword = 0x06; //shutdown
    //         }
    //     }
    //     else
    //     {
    //         command.controlword = 0x07; //switch on
    //         connected=true;
    //     }
    // }
    // else
    // {
    //     command.controlword  = 0x0F; //switch on
    //     connected=true;
    // }
    return 0;
}

void ECS_ET_3AXIS_CONTROLLER::update_slave_data(void)
{
    if(pPDO_DATA!=NULL)
        memcpy(&tx_pdo, pPDO_DATA+slave_info.rx_pdo_data_size,slave_info.tx_pdo_data_size);
    decode_pdo_tx_data();
}
void ECS_ET_3AXIS_CONTROLLER::update_command_data(void)
{
    encode_pdo_rx_data();
    if(pPDO_DATA!=NULL)
        memcpy(pPDO_DATA,&rx_pdo,slave_info.rx_pdo_data_size);
}

// callback at pdo processing
void ECS_ET_3AXIS_CONTROLLER::pdo_callback(void *m)
{
    // ECRTMaster *master = (ECRTMaster *)m;
    ecrt_slave_config_state(ec_slave.config, &ec_slave.state); //
    if(!ec_slave.state.operational)
        return;

    update_slave_data();
    update_mode_of_operation();
    update_command_data();
}
void ECS_ET_3AXIS_CONTROLLER::decode_pdo_tx_data(void)
{
    // update axis state
    axis_state[0].q = tx_pdo.q_axis1;
    axis_state[0].v = tx_pdo.v_axis1;
    axis_state[0].t = tx_pdo.t_axis1;

    axis_state[1].q = tx_pdo.q_axis2;
    axis_state[1].v = tx_pdo.v_axis2;
    axis_state[1].t = tx_pdo.t_axis2;

    axis_state[2].q = tx_pdo.q_axis3;
    axis_state[2].v = tx_pdo.v_axis3;
    axis_state[2].t = tx_pdo.t_axis3;
}

void ECS_ET_3AXIS_CONTROLLER::encode_pdo_rx_data(void)
{
}

void ECS_ET_3AXIS_CONTROLLER::update_MIT_Command(int axis, float q_d, float v_d, float t_d, float kp, float kd)
{
    ECS_ET_3AXIS_CONTROLLER::RxPDO &cmd 	= rx_pdo;

    if(axis == 0)
    {
		cmd.axis1_target_pos 	= q_d ;
        cmd.axis1_target_vel 	= v_d;
        cmd.axis1_torque 		= t_d;
        cmd.axis1_kp 			= kp;
        cmd.axis1_kd 			= kd;
    }
    else if(axis == 1)
    {
		cmd.axis2_target_pos 	= q_d ;
        cmd.axis2_target_vel 	= v_d;
        cmd.axis2_torque 		= t_d;
        cmd.axis2_kp 			= kp;
        cmd.axis2_kd 			= kd;
    }
    else if(axis == 2)
    {
		cmd.axis3_target_pos 	= q_d ;
        cmd.axis3_target_vel 	= v_d;
        cmd.axis3_torque 		= t_d;
        cmd.axis3_kp 			= kp;
        cmd.axis3_kd 			= kd;
    }
}

