/**
 * @file gsa56_state_machine.h
 * @brief CiA402-like State Machine for GSA56 Motor
 * 
 * This module provides a CiA402-compatible state machine interface
 * for GSA56 motors that use a custom CAN protocol.
 */

#ifndef GSA56_STATE_MACHINE_H
#define GSA56_STATE_MACHINE_H

#include <stdint.h>
#include <stdbool.h>
#include "dmcan.h"

/*******************************************************************************
 * CAN Communication Timeout Configuration
 ******************************************************************************/
#define CAN_RX_TIMEOUT_WARNING      50    /**< Warning threshold (50ms at 1ms per cycle) */
#define CAN_RX_TIMEOUT_FAULT        200   /**< Fault threshold (200ms at 1ms per cycle) */

/*******************************************************************************
 * CiA402 State Machine States
 ******************************************************************************/
typedef enum {
    CIA402_NOT_READY_TO_SWITCH_ON = 0,  /**< Initial state, drive is initializing */
    CIA402_SWITCH_ON_DISABLED,           /**< Drive is disabled, high voltage may be off */
    CIA402_READY_TO_SWITCH_ON,           /**< Drive is ready, waiting for switch on command */
    CIA402_SWITCHED_ON,                  /**< Drive is on, but not enabled for operation */
    CIA402_OPERATION_ENABLED,            /**< Drive is enabled and ready for motion */
    CIA402_QUICK_STOP_ACTIVE,            /**< Quick stop is in progress */
    CIA402_FAULT_REACTION_ACTIVE,        /**< Fault reaction is in progress */
    CIA402_FAULT                         /**< Drive is in fault state */
} CiA402State_t;

/*******************************************************************************
 * ControlWord Definition (CiA402 compatible)
 ******************************************************************************/
typedef union {
    uint16_t raw;
    struct {
        uint16_t switch_on         : 1;  /**< Bit 0: Switch on */
        uint16_t enable_voltage    : 1;  /**< Bit 1: Enable voltage */
        uint16_t quick_stop        : 1;  /**< Bit 2: Quick stop (active low) */
        uint16_t enable_operation  : 1;  /**< Bit 3: Enable operation */
        uint16_t mode_specific_4   : 1;  /**< Bit 4: Operation mode specific */
        uint16_t mode_specific_5   : 1;  /**< Bit 5: Operation mode specific */
        uint16_t mode_specific_6   : 1;  /**< Bit 6: Operation mode specific */
        uint16_t fault_reset       : 1;  /**< Bit 7: Fault reset */
        uint16_t halt              : 1;  /**< Bit 8: Halt */
        uint16_t reserved          : 7;  /**< Bits 9-15: Reserved */
    } bits;
} ControlWord_t;

/*******************************************************************************
 * ControlWord Command Masks
 ******************************************************************************/
#define CW_MASK_SHUTDOWN        0x0087  /**< Mask for Shutdown command */
#define CW_VALUE_SHUTDOWN       0x0006  /**< Value: x0xx 0110 */

#define CW_MASK_SWITCH_ON       0x008F  /**< Mask for Switch On command */
#define CW_VALUE_SWITCH_ON      0x0007  /**< Value: 0xxx 0111 */

#define CW_MASK_DISABLE_VOLTAGE 0x0082  /**< Mask for Disable Voltage command */
#define CW_VALUE_DISABLE_VOLTAGE 0x0000 /**< Value: xxxx xx0x */

#define CW_MASK_QUICK_STOP      0x0086  /**< Mask for Quick Stop command */
#define CW_VALUE_QUICK_STOP     0x0002  /**< Value: xxxx x01x */

#define CW_MASK_DISABLE_OP      0x008F  /**< Mask for Disable Operation command */
#define CW_VALUE_DISABLE_OP     0x0007  /**< Value: 0xxx 0111 */

#define CW_MASK_ENABLE_OP       0x008F  /**< Mask for Enable Operation command */
#define CW_VALUE_ENABLE_OP      0x000F  /**< Value: 0xxx 1111 */

#define CW_MASK_FAULT_RESET     0x0080  /**< Mask for Fault Reset command */
#define CW_VALUE_FAULT_RESET    0x0080  /**< Value: 1xxx xxxx (rising edge) */

/*******************************************************************************
 * StatusWord Definition (CiA402 compatible)
 ******************************************************************************/
typedef union {
    uint16_t raw;
    struct {
        uint16_t ready_to_switch_on  : 1;  /**< Bit 0: Ready to switch on */
        uint16_t switched_on         : 1;  /**< Bit 1: Switched on */
        uint16_t operation_enabled   : 1;  /**< Bit 2: Operation enabled */
        uint16_t fault               : 1;  /**< Bit 3: Fault */
        uint16_t voltage_enabled     : 1;  /**< Bit 4: Voltage enabled */
        uint16_t quick_stop          : 1;  /**< Bit 5: Quick stop (active low) */
        uint16_t switch_on_disabled  : 1;  /**< Bit 6: Switch on disabled */
        uint16_t warning             : 1;  /**< Bit 7: Warning */
        uint16_t mode_specific_8     : 1;  /**< Bit 8: Operation mode specific */
        uint16_t remote              : 1;  /**< Bit 9: Remote (always 1 for EtherCAT) */
        uint16_t target_reached      : 1;  /**< Bit 10: Target reached */
        uint16_t internal_limit      : 1;  /**< Bit 11: Internal limit active */
        uint16_t mode_specific_12    : 1;  /**< Bit 12: Operation mode specific */
        uint16_t mode_specific_13    : 1;  /**< Bit 13: Operation mode specific */
        uint16_t reserved            : 2;  /**< Bits 14-15: Reserved */
    } bits;
} StatusWord_t;

/*******************************************************************************
 * StatusWord State Encoding
 ******************************************************************************/
/* StatusWord patterns for each state (bits 0-6) */
#define SW_NOT_READY_TO_SWITCH_ON   0x0000  /**< xxxx xxxx x0xx 0000 */
#define SW_SWITCH_ON_DISABLED       0x0040  /**< xxxx xxxx x1xx 0000 */
#define SW_READY_TO_SWITCH_ON       0x0021  /**< xxxx xxxx x01x 0001 */
#define SW_SWITCHED_ON              0x0023  /**< xxxx xxxx x01x 0011 */
#define SW_OPERATION_ENABLED        0x0027  /**< xxxx xxxx x01x 0111 */
#define SW_QUICK_STOP_ACTIVE        0x0007  /**< xxxx xxxx x00x 0111 */
#define SW_FAULT_REACTION_ACTIVE    0x000F  /**< xxxx xxxx x0xx 1111 */
#define SW_FAULT                    0x0008  /**< xxxx xxxx x0xx 1000 */

/*******************************************************************************
 * GSA56 Fault Codes (mapped from DM_STATUS)
 ******************************************************************************/
typedef enum {
    GSA56_FAULT_NONE           = 0,
    GSA56_FAULT_OVER_VOLTAGE   = DM_OVER_VOLT,
    GSA56_FAULT_UNDER_VOLTAGE  = DM_UNDER_VOLT,
    GSA56_FAULT_OVER_CURRENT   = DM_OVER_CURRENT,
    GSA56_FAULT_MOSFET_OVERHEAT = DM_MOSFET_OVER_HEAT,
    GSA56_FAULT_COIL_OVERHEAT  = DM_COIL_OVER_HEAT,
    GSA56_FAULT_COM_LOSS       = DM_COM_LOSS,
    GSA56_FAULT_OVERLOAD       = DM_OVER_LOAD
} GSA56_FaultCode_t;

/*******************************************************************************
 * State Machine Structure
 ******************************************************************************/
typedef struct {
    CiA402State_t   current_state;       /**< Current CiA402 state */
    CiA402State_t   prev_state;          /**< Previous state for transition detection */
    ControlWord_t   controlword;         /**< Last received ControlWord */
    ControlWord_t   prev_controlword;    /**< Previous ControlWord for edge detection */
    StatusWord_t    statusword;          /**< Current StatusWord */
    Motor*          motor;               /**< Pointer to GSA56 motor instance */
    MotorControl*   motor_ctrl;          /**< Pointer to motor controller */
    uint32_t        fault_code;          /**< GSA56 fault code */
    uint32_t        auto_recovery_cnt;   /**< Counter for auto recovery attempts */
    bool            fault_reset_edge;    /**< Fault reset rising edge detected */
    bool            initialized;         /**< State machine initialized flag */
} GSA56_StateMachine_t;

/*******************************************************************************
 * Public API Functions
 ******************************************************************************/

/**
 * @brief Initialize the GSA56 state machine
 * @param sm Pointer to state machine instance
 * @param motor Pointer to Motor instance
 * @param ctrl Pointer to MotorControl instance
 */
void GSA56_SM_Init(GSA56_StateMachine_t* sm, Motor* motor, MotorControl* ctrl);

/**
 * @brief Process received ControlWord and trigger state transitions
 * @param sm Pointer to state machine instance
 * @param controlword Raw ControlWord value
 */
void GSA56_SM_ProcessControlWord(GSA56_StateMachine_t* sm, uint16_t controlword);

/**
 * @brief Update state machine based on motor feedback
 * @param sm Pointer to state machine instance
 * 
 * This function should be called periodically to:
 * - Check GSA56 motor status
 * - Handle fault conditions
 * - Attempt auto-recovery when possible
 */
void GSA56_SM_Update(GSA56_StateMachine_t* sm);

/**
 * @brief Get current StatusWord
 * @param sm Pointer to state machine instance
 * @return Current StatusWord value
 */
uint16_t GSA56_SM_GetStatusWord(GSA56_StateMachine_t* sm);

/**
 * @brief Get current CiA402 state
 * @param sm Pointer to state machine instance
 * @return Current CiA402 state
 */
CiA402State_t GSA56_SM_GetState(GSA56_StateMachine_t* sm);

/**
 * @brief Check if motor is ready for motion commands
 * @param sm Pointer to state machine instance
 * @return true if in OPERATION_ENABLED state
 */
bool GSA56_SM_IsOperationEnabled(GSA56_StateMachine_t* sm);

/**
 * @brief Get fault code
 * @param sm Pointer to state machine instance
 * @return Fault code (0 if no fault)
 */
uint32_t GSA56_SM_GetFaultCode(GSA56_StateMachine_t* sm);

/**
 * @brief Map GSA56 DM_STATUS to CiA402 state
 * @param dm_status GSA56 motor status
 * @return Corresponding CiA402 state
 */
CiA402State_t GSA56_SM_MapDMStatus(uint16_t dm_status);

#endif /* GSA56_STATE_MACHINE_H */
