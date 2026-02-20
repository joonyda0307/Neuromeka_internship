#include "ECS-ET-3AxisController.h"
#include "CoE.h"

/*******************************************************************************
 * GSA56 Endtool 3-Axis Controller - EtherCAT PDO Configuration
 * 
 * Firmware: V4_1 (CiA 402 based PDO mapping with DI/DO)
 * Vendor ID: 0x089A (Neuromeka)
 * Product Code: 0x10001001
 * 
 * PDO Structure:
 *   - RxPDO 0x1600: 22 entries, 67 bytes (PC -> Board)
 *   - TxPDO 0x1A00: 22 entries, 67 bytes (Board -> PC)
 * 
 * Motor Object Index Mapping (CiA 402 style):
 *   - Motor 1: 0x60XX
 *   - Motor 2: 0x64XX  
 *   - Motor 3: 0x68XX
 *   - Digital I/O: 0x60A0 (DI), 0x60A1 (DO)
 ******************************************************************************/

/*******************************************************************************
 * PDO Entry Definitions
 * Format: {Index, SubIndex, BitSize}
 ******************************************************************************/
static ec_pdo_entry_info_t Endtool_3Axis_pdo_entries[] = {
    /* ==================== RxPDO 0x1600 (PC -> Board) ==================== */
    /* Motor 1 (0x60XX) - 21 bytes */
    {0x6040, 0, 16},   /*  0: ControlWord1            - CiA402 control command */
    {0x607A, 0, 32},   /*  1: TargetPosition1         - MIT q_d (raw float bits) */
    {0x60FF, 0, 32},   /*  2: TargetVelocity1         - MIT v_d (raw float bits) */
    {0x6071, 0, 16},   /*  3: TargetTorque1           - MIT t_d (truncated to 16bit) */
    {0x6060, 0, 8},    /*  4: ModesOfOperation1       - Operation mode (MIT=-1) */
    {0x60FE, 1, 32},   /*  5: Kp1                     - MIT Kp (raw float bits) */
    {0x60FE, 2, 32},   /*  6: Kd1                     - MIT Kd (raw float bits) */
    
    /* Motor 2 (0x64XX) - 21 bytes */
    {0x6440, 0, 16},   /*  7: ControlWord2 */
    {0x647A, 0, 32},   /*  8: TargetPosition2 */
    {0x64FF, 0, 32},   /*  9: TargetVelocity2 */
    {0x6471, 0, 16},   /* 10: TargetTorque2 */
    {0x6460, 0, 8},    /* 11: ModesOfOperation2 */
    {0x64FE, 1, 32},   /* 12: Kp2 */
    {0x64FE, 2, 32},   /* 13: Kd2 */
    
    /* Motor 3 (0x68XX) - 21 bytes */
    {0x6840, 0, 16},   /* 14: ControlWord3 */
    {0x687A, 0, 32},   /* 15: TargetPosition3 */
    {0x68FF, 0, 32},   /* 16: TargetVelocity3 */
    {0x6871, 0, 16},   /* 17: TargetTorque3 */
    {0x6860, 0, 8},    /* 18: ModesOfOperation3 */
    {0x68FE, 1, 32},   /* 19: Kp3 */
    {0x68FE, 2, 32},   /* 20: Kd3 */
    
    /* Digital Output (0x60A1) - 4 bytes */
    {0x60A1, 1, 32},   /* 21: DO - Digital Output (LED) */
    
    /* ==================== TxPDO 0x1A00 (Board -> PC) ==================== */
    /* Motor 1 (0x60XX) - 21 bytes */
    {0x6041, 0, 16},   /* 21: StatusWord1             - CiA402 status */
    {0x6064, 0, 32},   /* 22: PositionActualValue1    - Actual position (mrad) */
    {0x606C, 0, 32},   /* 23: VelocityActualValue1    - Actual velocity (mrad/s) */
    {0x6077, 0, 16},   /* 24: TorqueActualValue1      - Actual torque (mNm) */
    {0x6061, 0, 8},    /* 25: ModesOfOperationDisplay1 - Current mode */
    {0x60FD, 1, 32},   /* 26: Kp1_echo                - Kp echo for verification */
    {0x60FD, 2, 32},   /* 27: Kd1_echo                - Kd echo for verification */
    
    /* Motor 2 (0x64XX) - 21 bytes */
    {0x6441, 0, 16},   /* 28: StatusWord2 */
    {0x6464, 0, 32},   /* 29: PositionActualValue2 */
    {0x646C, 0, 32},   /* 30: VelocityActualValue2 */
    {0x6477, 0, 16},   /* 31: TorqueActualValue2 */
    {0x6461, 0, 8},    /* 32: ModesOfOperationDisplay2 */
    {0x64FD, 1, 32},   /* 33: Kp2_echo */
    {0x64FD, 2, 32},   /* 34: Kd2_echo */
    
    /* Motor 3 (0x68XX) - 21 bytes */
    {0x6841, 0, 16},   /* 36: StatusWord3 */
    {0x6864, 0, 32},   /* 37: PositionActualValue3 */
    {0x686C, 0, 32},   /* 38: VelocityActualValue3 */
    {0x6877, 0, 16},   /* 39: TorqueActualValue3 */
    {0x6861, 0, 8},    /* 40: ModesOfOperationDisplay3 */
    {0x68FD, 1, 32},   /* 41: Kp3_echo */
    {0x68FD, 2, 32},   /* 42: Kd3_echo */
    
    /* Digital Input (0x60A0) - 4 bytes */
    {0x60A0, 1, 32},   /* 43: DI - Digital Input (Button) */
};

/*******************************************************************************
 * PDO Mapping Definitions
 * Format: {PDO_Index, NumEntries, PointerToFirstEntry}
 ******************************************************************************/
static ec_pdo_info_t Endtool_3Axis_pdos[] = {
    {0x1600, 22, Endtool_3Axis_pdo_entries + 0},   /* RxPDO: 22 entries, 67 bytes */
    {0x1A00, 22, Endtool_3Axis_pdo_entries + 22},  /* TxPDO: 22 entries, 67 bytes */
};

/*******************************************************************************
 * Sync Manager Configuration
 * SM0: Mailbox Out (not used for PDO)
 * SM1: Mailbox In  (not used for PDO)
 * SM2: Process Data Out (RxPDO) - PC -> Slave
 * SM3: Process Data In  (TxPDO) - Slave -> PC
 ******************************************************************************/
static ec_sync_info_t Endtool_3Axis_syncs[] = {
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},                    /* SM0: MBoxOut */
    {1, EC_DIR_INPUT,  0, NULL, EC_WD_DISABLE},                    /* SM1: MBoxIn */
    {2, EC_DIR_OUTPUT, 1, Endtool_3Axis_pdos + 0, EC_WD_ENABLE},   /* SM2: RxPDO */
    {3, EC_DIR_INPUT,  1, Endtool_3Axis_pdos + 1, EC_WD_DISABLE},  /* SM3: TxPDO */
    {0xFF}  /* End marker */
};

/*******************************************************************************
 * Slave Information Summary
 ******************************************************************************/
static EC_SLAVE_INFO slave_info(
    0x089A,           /* Vendor ID: Neuromeka */
    0x10001001,       /* Product Code: Endtool_3Axis (actual EEPROM value) */
    44,               /* Total PDO entries: 22 Rx + 22 Tx */
    67,               /* RxPDO size: 67 bytes (63 + 4 for DO) */
    67,               /* TxPDO size: 67 bytes (63 + 4 for DI) */
    Endtool_3Axis_pdo_entries);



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
    
    // Sync Manager & PDO configuration
    // Note: If sync_info is set, ecrt_slave_config_pdos() will be called
    //       which may cause PDO registration failure if PDO mapping doesn't match slave's default
    // slave_setup_data.sync_info = Endtool_3Axis_syncs;  // Enable when explicit PDO config needed
    slave_setup_data.sync_info = NULL;  // Use slave's default PDO mapping (v0.1 compatible)
    
    // GSA56 uses FreeRun mode (no DC Sync required)
    // slave_setup_data.dc_sync_enabled = false;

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
    // Update CiA402 state machine for each axis
    for(int i = 0; i < NUM_OF_AXIS; i++)
    {
        update_axis_state_machine(i);
    }
    
    // Check if all axes are operation enabled
    connected = is_all_operation_enabled();
    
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
    ecrt_slave_config_state(ec_slave.config, &ec_slave.state);
    
    if(!ec_slave.state.operational)
        return;

    update_slave_data();
    
    // Skip auto state machine in manual mode (controlword set directly by user)
    if(!manual_controlword_mode)
    {
        update_mode_of_operation();
    }
    
    update_command_data();
}

void ECS_ET_3AXIS_CONTROLLER::decode_pdo_tx_data(void)
{
    // Update axis state from new CiA402-based TxPDO structure
    // Note: Firmware sends Position in mrad, Velocity in mrad/s, Torque in mNm
    //       Convert to rad, rad/s, Nm for internal use
    
    // Motor 1
    axis_state[0].q = tx_pdo.PositionActualValue1 / 100000.0f;   // 0.01 mrad -> rad
    axis_state[0].v = tx_pdo.VelocityActualValue1 / 100000.0f;   // 0.01 mrad/s -> rad/s
    axis_state[0].t = tx_pdo.TorqueActualValue1 / 1000.0f;     // mNm -> Nm

    // Motor 2
    axis_state[1].q = tx_pdo.PositionActualValue2 / 100000.0f;
    axis_state[1].v = tx_pdo.VelocityActualValue2 / 100000.0f;
    axis_state[1].t = tx_pdo.TorqueActualValue2 / 1000.0f;

    // Motor 3
    axis_state[2].q = tx_pdo.PositionActualValue3 / 100000.0f;
    axis_state[2].v = tx_pdo.VelocityActualValue3 / 100000.0f;
    axis_state[2].t = tx_pdo.TorqueActualValue3 / 1000.0f;
    
    // Parse CiA402 StatusWord for each axis
    parse_statusword(0, tx_pdo.StatusWord1);
    parse_statusword(1, tx_pdo.StatusWord2);
    parse_statusword(2, tx_pdo.StatusWord3);
}

void ECS_ET_3AXIS_CONTROLLER::encode_pdo_rx_data(void)
{
    // Encode ControlWord for each axis (new CiA402-based structure)
    // Each motor has its own 16-bit ControlWord field
    if(manual_controlword_mode)
    {
        // Manual mode: use manual_controlword array directly
        rx_pdo.ControlWord1 = manual_controlword[0];
        rx_pdo.ControlWord2 = manual_controlword[1];
        rx_pdo.ControlWord3 = manual_controlword[2];
    }
    else
    {
        // Auto mode: use state machine controlword
        rx_pdo.ControlWord1 = axis_cia402[0].controlword;
        rx_pdo.ControlWord2 = axis_cia402[1].controlword;
        rx_pdo.ControlWord3 = axis_cia402[2].controlword;
    }
    
    // Set ModesOfOperation (10 = CST mode, but firmware uses MIT mode internally)
    rx_pdo.ModesOfOperation1 = 10;  // CST mode
    rx_pdo.ModesOfOperation2 = 10;
    rx_pdo.ModesOfOperation3 = 10;
}

void ECS_ET_3AXIS_CONTROLLER::update_MIT_Command(int axis, float q_d, float v_d, float t_d, float kp, float kd)
{
    // Unit conversion for RxPDO (matching firmware expectations):
    //   Position: rad -> int32 * 10000 (0.1 mrad resolution)
    //   Velocity: rad/s -> int32 * 10000 (0.1 mrad/s resolution)
    //   Torque:   Nm -> int16 * 1000 (mNm resolution)
    //   Kp/Kd:    float -> uint32 (no conversion, direct integer value)
    
    int32_t q_scaled = (int32_t)(q_d * 100000.0f);
    int32_t v_scaled = (int32_t)(v_d * 100000.0f);
    int16_t t_scaled = (int16_t)(t_d * 1000.0f);
    uint32_t kp_uint = (uint32_t)kp;  // Direct integer cast (e.g., 50.0f -> 50)
    uint32_t kd_uint = (uint32_t)kd;  // Direct integer cast (e.g., 10.0f -> 10)

    if(axis == 0)
    {
        rx_pdo.TargetPosition1 = q_scaled;
        rx_pdo.TargetVelocity1 = v_scaled;
        rx_pdo.TargetTorque1   = t_scaled;
        rx_pdo.Kp1             = kp_uint;
        rx_pdo.Kd1             = kd_uint;
    }
    else if(axis == 1)
    {
        rx_pdo.TargetPosition2 = q_scaled;
        rx_pdo.TargetVelocity2 = v_scaled;
        rx_pdo.TargetTorque2   = t_scaled;
        rx_pdo.Kp2             = kp_uint;
        rx_pdo.Kd2             = kd_uint;
    }
    else if(axis == 2)
    {
        rx_pdo.TargetPosition3 = q_scaled;
        rx_pdo.TargetVelocity3 = v_scaled;
        rx_pdo.TargetTorque3   = t_scaled;
        rx_pdo.Kp3             = kp_uint;
        rx_pdo.Kd3             = kd_uint;
    }
}

/*******************************************************************************
 * CiA402 State Machine Implementation
 ******************************************************************************/

void ECS_ET_3AXIS_CONTROLLER::set_axis_servo(int axis, bool on)
{
    if(axis >= 0 && axis < NUM_OF_AXIS)
    {
        axis_servo_on[axis] = on;
    }
}

void ECS_ET_3AXIS_CONTROLLER::set_all_servo(bool on)
{
    for(int i = 0; i < NUM_OF_AXIS; i++)
    {
        axis_servo_on[i] = on;
    }
    servo_on = on;
}

/**
 * @brief Parse CiA402 StatusWord to extract state for a single axis
 * 
 * StatusWord bit mapping (CiA 402):
 *   Bit 0: Ready to switch on
 *   Bit 1: Switched on
 *   Bit 2: Operation enabled
 *   Bit 3: Fault
 *   Bit 4: Voltage enabled
 *   Bit 5: Quick stop
 *   Bit 6: Switch on disabled
 *   Bit 7: Warning
 * 
 * State decode:
 *   NOT_READY_TO_SWITCH_ON:  xxxx xxxx x0xx 0000
 *   SWITCH_ON_DISABLED:      xxxx xxxx x1xx 0000
 *   READY_TO_SWITCH_ON:      xxxx xxxx x01x 0001
 *   SWITCHED_ON:             xxxx xxxx x01x 0011
 *   OPERATION_ENABLED:       xxxx xxxx x01x 0111
 *   QUICK_STOP_ACTIVE:       xxxx xxxx x00x 0111
 *   FAULT_REACTION_ACTIVE:   xxxx xxxx x0xx 1111
 *   FAULT:                   xxxx xxxx x0xx 1000
 */
void ECS_ET_3AXIS_CONTROLLER::parse_statusword(int axis, uint16_t sw)
{
    if(axis < 0 || axis >= NUM_OF_AXIS)
        return;
    
    // Decode CiA402 state from StatusWord
    // Mask: bits 0-3, 5, 6 are significant for state detection
    uint16_t state_mask = sw & 0x006F;  // bits 0-3, 5, 6
    
    if((sw & 0x004F) == 0x0000) {
        axis_cia402[axis].state = CIA402_NOT_READY_TO_SWITCH_ON;
    } else if((sw & 0x004F) == 0x0040) {
        axis_cia402[axis].state = CIA402_SWITCH_ON_DISABLED;
    } else if((sw & 0x006F) == 0x0021) {
        axis_cia402[axis].state = CIA402_READY_TO_SWITCH_ON;
    } else if((sw & 0x006F) == 0x0023) {
        axis_cia402[axis].state = CIA402_SWITCHED_ON;
    } else if((sw & 0x006F) == 0x0027) {
        axis_cia402[axis].state = CIA402_OPERATION_ENABLED;
    } else if((sw & 0x006F) == 0x0007) {
        axis_cia402[axis].state = CIA402_QUICK_STOP_ACTIVE;
    } else if((sw & 0x004F) == 0x000F) {
        axis_cia402[axis].state = CIA402_FAULT_REACTION_ACTIVE;
    } else if((sw & 0x004F) == 0x0008) {
        axis_cia402[axis].state = CIA402_FAULT;
    }
    
    // dm_status is no longer sent separately in new PDO mapping
    // Set based on CiA402 state for compatibility
    axis_cia402[axis].dm_status = (uint8_t)axis_cia402[axis].state;
}

/**
 * @brief Update CiA402 state machine for a single axis
 * 
 * This function implements the CiA402 state machine transitions by setting
 * the appropriate ControlWord based on current state and servo_on flag.
 * 
 * @param axis Axis index (0, 1, or 2)
 * @return 0 on success, -1 on error
 */

int ECS_ET_3AXIS_CONTROLLER::update_axis_state_machine(int axis)
{
    if(axis < 0 || axis >= NUM_OF_AXIS)
        return -1;
    
    CiA402State_t state = axis_cia402[axis].state;
    uint16_t &cw = axis_cia402[axis].controlword;
    bool servo = axis_servo_on[axis];
    
    switch(state)
    {
        case CIA402_NOT_READY_TO_SWITCH_ON:
            // Wait for automatic transition to SWITCH_ON_DISABLED
            cw = CW_DISABLE_VOLTAGE;
            break;
            
        case CIA402_SWITCH_ON_DISABLED:
            if(servo)
            {
                // Transition 2: -> READY_TO_SWITCH_ON (Shutdown command)
                cw = CW_SHUTDOWN;
            }
            else
            {
                // Stay disabled
                cw = CW_DISABLE_VOLTAGE;
            }
            // Clear fault reset edge when leaving FAULT state
            axis_cia402[axis].fault_reset_edge = false;
            break;
            
        case CIA402_READY_TO_SWITCH_ON:
            if(servo)
            {
                // Transition 3: -> SWITCHED_ON (Switch On command)
                cw = CW_SWITCH_ON;
            }
            else
            {
                // Transition 7: -> SWITCH_ON_DISABLED (Disable Voltage)
                cw = CW_DISABLE_VOLTAGE;
            }
            break;
            
        case CIA402_SWITCHED_ON:
            if(servo)
            {
                // Transition 4: -> OPERATION_ENABLED (Enable Operation)
                cw = CW_ENABLE_OP;
            }
            else
            {
                // Transition 10: -> SWITCH_ON_DISABLED (Disable Voltage)
                cw = CW_DISABLE_VOLTAGE;
            }
            break;
            
        case CIA402_OPERATION_ENABLED:
            if(servo)
            {
                // Stay enabled
                cw = CW_ENABLE_OP;
            }
            else
            {
                // Transition 9: -> SWITCH_ON_DISABLED (Disable Voltage)
                cw = CW_DISABLE_VOLTAGE;
            }
            break;
            
        case CIA402_QUICK_STOP_ACTIVE:
            // Transition 12: -> SWITCH_ON_DISABLED
            cw = CW_DISABLE_VOLTAGE;
            break;
            
        case CIA402_FAULT_REACTION_ACTIVE:
            // Wait for transition to FAULT
            cw = CW_DISABLE_VOLTAGE;
            break;
            
        case CIA402_FAULT:
            // Transition 15: -> SWITCH_ON_DISABLED (Fault Reset)
            // Only send fault reset once (rising edge)
            if(!axis_cia402[axis].fault_reset_edge)
            {
                cw = CW_FAULT_RESET;
                axis_cia402[axis].fault_reset_edge = true;
            }
            else
            {
                // After fault reset sent, wait for state change
                cw = CW_DISABLE_VOLTAGE;
            }
            break;
            
        default:
            cw = CW_DISABLE_VOLTAGE;
            break;
    }
    
    return 0;
}

CiA402State_t ECS_ET_3AXIS_CONTROLLER::get_axis_cia402_state(int axis)
{
    if(axis >= 0 && axis < NUM_OF_AXIS)
    {
        return axis_cia402[axis].state;
    }
    return CIA402_NOT_READY_TO_SWITCH_ON;
}

bool ECS_ET_3AXIS_CONTROLLER::is_axis_operation_enabled(int axis)
{
    if(axis >= 0 && axis < NUM_OF_AXIS)
    {
        return (axis_cia402[axis].state == CIA402_OPERATION_ENABLED);
    }
    return false;
}

bool ECS_ET_3AXIS_CONTROLLER::is_all_operation_enabled(void)
{
    for(int i = 0; i < NUM_OF_AXIS; i++)
    {
        if(axis_cia402[i].state != CIA402_OPERATION_ENABLED)
            return false;
    }
    return true;
}

