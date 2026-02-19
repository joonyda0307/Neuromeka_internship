/**
 * @file gsa56_state_machine.c
 * @brief CiA402-like State Machine Implementation for GSA56 Motor
 */

#include "gsa56_state_machine.h"
#include "hw_config.h"
#include <string.h>

/*******************************************************************************
 * Private Macros
 ******************************************************************************/
#define AUTO_RECOVERY_MAX_ATTEMPTS  3
#define AUTO_RECOVERY_DELAY_CYCLES  100

/*******************************************************************************
 * Private Function Prototypes
 ******************************************************************************/
static void update_statusword(GSA56_StateMachine_t* sm);
static bool check_controlword_command(uint16_t cw, uint16_t mask, uint16_t value);
static void execute_state_transition(GSA56_StateMachine_t* sm, CiA402State_t new_state);
static void handle_gsa56_actions(GSA56_StateMachine_t* sm, CiA402State_t from, CiA402State_t to);

/*******************************************************************************
 * Public API Implementation
 ******************************************************************************/

void GSA56_SM_Init(GSA56_StateMachine_t* sm, Motor* motor, MotorControl* ctrl)
{
    if (sm == NULL || motor == NULL || ctrl == NULL) {
        return;
    }
    
    memset(sm, 0, sizeof(GSA56_StateMachine_t));
    
    sm->motor = motor;
    sm->motor_ctrl = ctrl;
    sm->current_state = CIA402_SWITCH_ON_DISABLED;
    sm->prev_state = CIA402_SWITCH_ON_DISABLED;
    sm->fault_code = 0;
    sm->auto_recovery_cnt = 0;
    sm->fault_reset_edge = false;
    sm->initialized = true;
    
    /* Set initial statusword - start from SWITCH_ON_DISABLED */
    sm->statusword.raw = SW_SWITCH_ON_DISABLED;
    sm->statusword.bits.remote = 1;  /* Always remote for EtherCAT */
}

void GSA56_SM_ProcessControlWord(GSA56_StateMachine_t* sm, uint16_t controlword)
{
    if (sm == NULL || !sm->initialized) {
        return;
    }
    
    /* Store previous controlword for edge detection */
    sm->prev_controlword = sm->controlword;
    sm->controlword.raw = controlword;
    
    /* Detect fault reset rising edge */
    if (sm->controlword.bits.fault_reset && !sm->prev_controlword.bits.fault_reset) {
        sm->fault_reset_edge = true;
    }
    
    /* State transition based on current state and controlword */
    CiA402State_t new_state = sm->current_state;
    
    switch (sm->current_state) {
        case CIA402_NOT_READY_TO_SWITCH_ON:
            /* Automatic transition to SWITCH_ON_DISABLED when ready */
            /* This is handled in GSA56_SM_Update() based on motor status */
            break;
            
        case CIA402_SWITCH_ON_DISABLED:
            /* Transition 2: SWITCH_ON_DISABLED -> READY_TO_SWITCH_ON */
            if (check_controlword_command(controlword, CW_MASK_SHUTDOWN, CW_VALUE_SHUTDOWN)) {
                new_state = CIA402_READY_TO_SWITCH_ON;
            }
            break;
            
        case CIA402_READY_TO_SWITCH_ON:
            /* Transition 3: READY_TO_SWITCH_ON -> SWITCHED_ON */
            if (check_controlword_command(controlword, CW_MASK_SWITCH_ON, CW_VALUE_SWITCH_ON)) {
                new_state = CIA402_SWITCHED_ON;
            }
            /* Transition 7: READY_TO_SWITCH_ON -> SWITCH_ON_DISABLED */
            else if (check_controlword_command(controlword, CW_MASK_DISABLE_VOLTAGE, CW_VALUE_DISABLE_VOLTAGE)) {
                new_state = CIA402_SWITCH_ON_DISABLED;
            }
            break;
            
        case CIA402_SWITCHED_ON:
            /* Transition 4: SWITCHED_ON -> OPERATION_ENABLED */
            if (check_controlword_command(controlword, CW_MASK_ENABLE_OP, CW_VALUE_ENABLE_OP)) {
                new_state = CIA402_OPERATION_ENABLED;
            }
            /* Transition 6: SWITCHED_ON -> READY_TO_SWITCH_ON */
            else if (check_controlword_command(controlword, CW_MASK_SHUTDOWN, CW_VALUE_SHUTDOWN)) {
                new_state = CIA402_READY_TO_SWITCH_ON;
            }
            /* Transition 10: SWITCHED_ON -> SWITCH_ON_DISABLED */
            else if (check_controlword_command(controlword, CW_MASK_DISABLE_VOLTAGE, CW_VALUE_DISABLE_VOLTAGE)) {
                new_state = CIA402_SWITCH_ON_DISABLED;
            }
            break;
            
        case CIA402_OPERATION_ENABLED:
            /* Transition 5: OPERATION_ENABLED -> SWITCHED_ON */
            if (check_controlword_command(controlword, CW_MASK_DISABLE_OP, CW_VALUE_DISABLE_OP) &&
                !sm->controlword.bits.enable_operation) {
                new_state = CIA402_SWITCHED_ON;
            }
            /* Transition 8: OPERATION_ENABLED -> READY_TO_SWITCH_ON */
            else if (check_controlword_command(controlword, CW_MASK_SHUTDOWN, CW_VALUE_SHUTDOWN)) {
                new_state = CIA402_READY_TO_SWITCH_ON;
            }
            /* Transition 9: OPERATION_ENABLED -> SWITCH_ON_DISABLED */
            else if (check_controlword_command(controlword, CW_MASK_DISABLE_VOLTAGE, CW_VALUE_DISABLE_VOLTAGE)) {
                new_state = CIA402_SWITCH_ON_DISABLED;
            }
            /* Transition 11: OPERATION_ENABLED -> QUICK_STOP_ACTIVE */
            else if (check_controlword_command(controlword, CW_MASK_QUICK_STOP, CW_VALUE_QUICK_STOP)) {
                new_state = CIA402_QUICK_STOP_ACTIVE;
            }
            break;
            
        case CIA402_QUICK_STOP_ACTIVE:
            /* Transition 12: QUICK_STOP_ACTIVE -> SWITCH_ON_DISABLED */
            if (check_controlword_command(controlword, CW_MASK_DISABLE_VOLTAGE, CW_VALUE_DISABLE_VOLTAGE)) {
                new_state = CIA402_SWITCH_ON_DISABLED;
            }
            /* Transition 16: QUICK_STOP_ACTIVE -> OPERATION_ENABLED (if enabled) */
            else if (check_controlword_command(controlword, CW_MASK_ENABLE_OP, CW_VALUE_ENABLE_OP)) {
                new_state = CIA402_OPERATION_ENABLED;
            }
            break;
            
        case CIA402_FAULT_REACTION_ACTIVE:
            /* Automatic transition to FAULT when reaction complete */
            /* Handled in GSA56_SM_Update() */
            break;
            
        case CIA402_FAULT:
            /* Transition 15: FAULT -> SWITCH_ON_DISABLED (fault reset) */
            if (sm->fault_reset_edge) {
                new_state = CIA402_SWITCH_ON_DISABLED;
                sm->fault_reset_edge = false;
                sm->fault_code = 0;
                sm->auto_recovery_cnt = 0;
            }
            break;
            
        default:
            break;
    }
    
    /* Execute state transition if changed */
    if (new_state != sm->current_state) {
        execute_state_transition(sm, new_state);
    }
}

void GSA56_SM_Update(GSA56_StateMachine_t* sm)
{
    if (sm == NULL) {
        return;
    }
    if (!sm->initialized) {
        // Debug: sm not initialized - this causes SM to stay at 0
        return;
    }
    if (sm->motor == NULL) {
        return;
    }
    
    uint16_t dm_status = sm->motor->status;
    
    /* Check for CAN communication timeout */
    if (sm->motor->can_rx_timeout_cnt >= CAN_RX_TIMEOUT_FAULT) {
        /* CAN communication lost - enter FAULT state */
        if (sm->current_state != CIA402_FAULT && 
            sm->current_state != CIA402_FAULT_REACTION_ACTIVE) {
            sm->fault_code = GSA56_FAULT_COM_LOSS;
            execute_state_transition(sm, CIA402_FAULT_REACTION_ACTIVE);
            execute_state_transition(sm, CIA402_FAULT);
        }
    }
    /* If timeout is below fault threshold, allow normal operation */
    else if (sm->current_state == CIA402_FAULT && 
             sm->fault_code == GSA56_FAULT_COM_LOSS &&
             sm->motor->can_rx_timeout_cnt < CAN_RX_TIMEOUT_FAULT) {
        /* CAN communication recovered - allow state machine recovery */
        /* User must send fault reset command to clear fault state */
    }
    
    // Auto-transition from NOT_READY_TO_SWITCH_ON
    if (sm->current_state == CIA402_NOT_READY_TO_SWITCH_ON) {
        if (dm_status == DM_DISABLED || dm_status == DM_ENABLED) {
            execute_state_transition(sm, CIA402_SWITCH_ON_DISABLED);
        }
    }
    
    /* Check for fault conditions from GSA56 motor */
    if (dm_status >= DM_OVER_VOLT && dm_status <= DM_OVER_LOAD) {
        /* Fault detected */
        if (sm->current_state != CIA402_FAULT && 
            sm->current_state != CIA402_FAULT_REACTION_ACTIVE) {
            sm->fault_code = dm_status;
            execute_state_transition(sm, CIA402_FAULT_REACTION_ACTIVE);
            /* Quick transition to FAULT (fault reaction complete) */
            execute_state_transition(sm, CIA402_FAULT);
        }
        
        /* Auto recovery attempt */
        if (sm->current_state == CIA402_FAULT && 
            sm->auto_recovery_cnt < AUTO_RECOVERY_MAX_ATTEMPTS) {
            sm->auto_recovery_cnt++;
            /* Try to clear fault by checking if condition resolved */
            /* Note: actual fault clearing depends on motor status update */
        }
    }
    else {
        /* No fault - handle normal state progression */
        switch (sm->current_state) {
            case CIA402_NOT_READY_TO_SWITCH_ON:
                /* Transition 1: Automatic when drive is ready */
                if (dm_status == DM_DISABLED || dm_status == DM_ENABLED) {
                    execute_state_transition(sm, CIA402_SWITCH_ON_DISABLED);
                }
                break;
                
            case CIA402_FAULT:
                /* Auto recovery: if fault clears, allow state machine to be reset */
                /* User still needs to send fault reset command */
                break;
                
            default:
                break;
        }
    }
    
    /* Update statusword based on current state */
    update_statusword(sm);
}

uint16_t GSA56_SM_GetStatusWord(GSA56_StateMachine_t* sm)
{
    if (sm == NULL) {
        return 0;
    }
    return sm->statusword.raw;
}

CiA402State_t GSA56_SM_GetState(GSA56_StateMachine_t* sm)
{
    if (sm == NULL) {
        return CIA402_NOT_READY_TO_SWITCH_ON;
    }
    return sm->current_state;
}

bool GSA56_SM_IsOperationEnabled(GSA56_StateMachine_t* sm)
{
    if (sm == NULL) {
        return false;
    }
    return (sm->current_state == CIA402_OPERATION_ENABLED);
}

uint32_t GSA56_SM_GetFaultCode(GSA56_StateMachine_t* sm)
{
    if (sm == NULL) {
        return 0;
    }
    return sm->fault_code;
}

CiA402State_t GSA56_SM_MapDMStatus(uint16_t dm_status)
{
    switch (dm_status) {
        case DM_DISABLED:
            return CIA402_SWITCH_ON_DISABLED;
        case DM_ENABLED:
            return CIA402_OPERATION_ENABLED;
        case DM_OVER_VOLT:
        case DM_UNDER_VOLT:
        case DM_OVER_CURRENT:
        case DM_MOSFET_OVER_HEAT:
        case DM_COIL_OVER_HEAT:
        case DM_COM_LOSS:
        case DM_OVER_LOAD:
            return CIA402_FAULT;
        default:
            return CIA402_NOT_READY_TO_SWITCH_ON;
    }
}

/*******************************************************************************
 * Private Function Implementation
 ******************************************************************************/

static void update_statusword(GSA56_StateMachine_t* sm)
{
    uint16_t base_sw = 0;
    
    /* Set base statusword based on current state */
    switch (sm->current_state) {
        case CIA402_NOT_READY_TO_SWITCH_ON:
            base_sw = SW_NOT_READY_TO_SWITCH_ON;
            break;
        case CIA402_SWITCH_ON_DISABLED:
            base_sw = SW_SWITCH_ON_DISABLED;
            break;
        case CIA402_READY_TO_SWITCH_ON:
            base_sw = SW_READY_TO_SWITCH_ON;
            break;
        case CIA402_SWITCHED_ON:
            base_sw = SW_SWITCHED_ON;
            break;
        case CIA402_OPERATION_ENABLED:
            base_sw = SW_OPERATION_ENABLED;
            break;
        case CIA402_QUICK_STOP_ACTIVE:
            base_sw = SW_QUICK_STOP_ACTIVE;
            break;
        case CIA402_FAULT_REACTION_ACTIVE:
            base_sw = SW_FAULT_REACTION_ACTIVE;
            break;
        case CIA402_FAULT:
            base_sw = SW_FAULT;
            break;
        default:
            base_sw = SW_NOT_READY_TO_SWITCH_ON;
            break;
    }
    
    sm->statusword.raw = base_sw;
    
    /* Always set remote bit for EtherCAT */
    sm->statusword.bits.remote = 1;
    
    /* Set voltage enabled if motor is powered */
    if (sm->motor != NULL && sm->motor->status != DM_DISABLED) {
        sm->statusword.bits.voltage_enabled = 1;
    }
    
    /* Set warning bit for high temperature */
    if (sm->motor != NULL && sm->motor->temp > 70.0f) {
        sm->statusword.bits.warning = 1;
    }
    
    /* Target reached is handled by motion control (mode-specific) */
    /* Internal limit is set if position/velocity/torque limit is active */
}

static bool check_controlword_command(uint16_t cw, uint16_t mask, uint16_t value)
{
    return ((cw & mask) == value);
}

static void execute_state_transition(GSA56_StateMachine_t* sm, CiA402State_t new_state)
{
    if (sm == NULL || new_state == sm->current_state) {
        return;
    }
    
    CiA402State_t old_state = sm->current_state;
    
    /* Execute GSA56-specific actions for state transition */
    handle_gsa56_actions(sm, old_state, new_state);
    
    /* Update state */
    sm->prev_state = old_state;
    sm->current_state = new_state;
    
    /* Update statusword immediately */
    update_statusword(sm);
}

static void handle_gsa56_actions(GSA56_StateMachine_t* sm, CiA402State_t from, CiA402State_t to)
{
    if (sm == NULL || sm->motor == NULL || sm->motor_ctrl == NULL) {
        return;
    }
    
    /* Perform GSA56 CAN commands based on state transitions */
    switch (to) {
        case CIA402_OPERATION_ENABLED:
            /* Enable the GSA56 motor */
            if (from == CIA402_SWITCHED_ON || from == CIA402_QUICK_STOP_ACTIVE) {
                enable(sm->motor_ctrl, sm->motor);
                delay_ms(1);
            }
            break;
            
        case CIA402_SWITCHED_ON:
            /* Disable operation but keep motor ready */
            if (from == CIA402_OPERATION_ENABLED) {
                /* Send idle/zero torque command to stop motion gracefully */
                controlMIT(sm->motor_ctrl, sm->motor, 0.0f, 0.0f, 
                          sm->motor->state_q, 0.0f, 0.0f);
                delay_ms(1);
            }
            break;
            
        case CIA402_READY_TO_SWITCH_ON:
            /* Motor is ready but not switched on - disable motor */
            if (from == CIA402_OPERATION_ENABLED || from == CIA402_SWITCHED_ON) {
                /* Disable motor to turn off LED */
                disable(sm->motor_ctrl, sm->motor);
                delay_ms(1);
            }
            break;
            
        case CIA402_SWITCH_ON_DISABLED:
            /* Disable the motor */
            if (from != CIA402_NOT_READY_TO_SWITCH_ON) {
                disable(sm->motor_ctrl, sm->motor);
                delay_ms(1);
            }
            break;
            
        case CIA402_QUICK_STOP_ACTIVE:
            /* Execute quick stop - disable motor immediately */
            disable(sm->motor_ctrl, sm->motor);
            delay_ms(1);
            break;
            
        case CIA402_FAULT:
            /* Enter fault state - ensure motor is disabled */
            disable(sm->motor_ctrl, sm->motor);
            delay_ms(1);
            break;
            
        default:
            break;
    }
}
