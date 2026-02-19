#ifndef DMCAN_H
#define DMCAN_H

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "can_node.h"
#include "can_node_extern.h"
#include "can_node_conf.h"

// Alias DAVE-generated MOs for clarity
#define Motor_LMO               CAN_NODE_5_LMO_01_Config
#define Motor_LMO_Rx            CAN_NODE_5_LMO_02_Config

/**
 * @brief  Send a CAN frame via DAVE CAN_NODE API
 * @param  id   Arbitration ID
 * @param  data Pointer to data bytes
 * @param  len  Number of data bytes (max 8)
 */
static inline void CAN_SendFrame(uint32_t id, const uint8_t *data, uint8_t len)
{
    // Update identifier and data in the logical message object
    CAN_NODE_MO_UpdateID(&Motor_LMO, id);
    CAN_NODE_MO_UpdateData(&Motor_LMO, (uint8_t *)data);
    // Transmit
    CAN_NODE_MO_Transmit(&Motor_LMO);
}

/**
 * @brief  Receive a CAN frame via DAVE CAN_NODE API
 * @param  id   Pointer to store received ID
 * @param  data Buffer to store received data
 * @param  len  Pointer to store data length
 * @return 1 if a frame was received, 0 otherwise
 */
static inline uint8_t CAN_ReceiveFrame(uint32_t *id, uint8_t *data, uint8_t *len)
{
    // Check receive pending
    uint32_t st = CAN_NODE_MO_GetStatus(&Motor_LMO_Rx);

    if (st & XMC_CAN_MO_STATUS_RX_PENDING)
    {
        // Retrieve frame
        CAN_NODE_MO_Receive((CAN_NODE_LMO_t *)&Motor_LMO_Rx);
        *id  = Motor_LMO_Rx.mo_ptr->can_identifier;
        *len = Motor_LMO_Rx.mo_ptr->can_data_length;
        memcpy(data, Motor_LMO_Rx.mo_ptr->can_data_byte, *len);
        // Clear pending status
        CAN_NODE_MO_ClearStatus(&Motor_LMO_Rx, XMC_CAN_MO_RESET_STATUS_RX_PENDING);
        return 1;
    }
    return 0;
}


// Utility 함수 선언
void     LIMIT_MIN_MAX(float *x, float min, float max);
//uint32_t float_to_uint(float x, float x_min, float x_max, int bit);
//float    uint_to_float(uint32_t x_int, float x_min, float x_max, int bit);
int float_to_uint(float x, float x_min, float x_max, int bit);
float    uint_to_float(uint32_t x_int, float x_min, float x_max, int bit);
void     float_to_uint8s(float value, uint8_t out[4]);
void     data_to_uint8s(uint32_t value, uint8_t out[4]);
bool     is_in_ranges(uint8_t number);
uint32_t uint8s_to_uint32(uint8_t b1, uint8_t b2, uint8_t b3, uint8_t b4);
float    uint8s_to_float(uint8_t b1, uint8_t b2, uint8_t b3, uint8_t b4);
void     print_hex(const uint8_t* data, int length);
int      get_enum_by_index(int index);

// Motor 타입 정의
typedef enum {
    DM4310        = 0,
    DM4310_48V    = 1,
    DM4340        = 2,
    DM4340_48V    = 3,
    DM6006        = 4,
    DM8006        = 5,
    DM8009        = 6,
    DM10010L      = 7,
    DM10010       = 8
} DM_Motor_Type;

// 변수 식별자
typedef enum {
    UV_Value  = 0,
    KT_Value  = 1,
    OT_Value  = 2,
    OC_Value  = 3,
    ACC       = 4,
    DEC       = 5,
    MAX_SPD   = 6,
    MST_ID    = 7,
    ESC_ID    = 8,
    TIMEOUT   = 9,
    CTRL_MODE = 10,
    Damp      = 11,
    Inertia   = 12,
    hw_ver    = 13,
    sw_ver    = 14,
    SN        = 15,
    NPP       = 16,
    Rs        = 17,
    LS        = 18,
    Flux      = 19,
    Gr        = 20,
    PMAX      = 21,
    VMAX      = 22,
    TMAX      = 23,
    I_BW      = 24,
    KP_ASR    = 25,
    KI_ASR    = 26,
    KP_APR    = 27,
    KI_APR    = 28,
    OV_Value  = 29,
    GREF      = 30,
    Deta      = 31,
    V_BW      = 32,
    IQ_c1     = 33,
    VL_c1     = 34,
    can_br    = 35,
    sub_ver   = 36,
    u_off     = 50,
    v_off     = 51,
    k1        = 52,
    k2        = 53,
    m_off     = 54,
    dir       = 55,
    p_m       = 80,
    xout      = 81
} DM_variable;

// 제어 모드 타입
typedef enum {
    MIT        = 1,
    POS_VEL    = 2,
    VEL        = 3,
    Torque_Pos = 4
} Control_Type;

// DM_Status
#define DM_DISABLED 			(0x0)
#define DM_ENABLED 				(0x1)
#define DM_OVER_VOLT 			(0x8)
#define DM_UNDER_VOLT 			(0x9)
#define DM_OVER_CURRENT			(0xa)
#define DM_MOSFET_OVER_HEAT		(0xb)
#define DM_COIL_OVER_HEAT 		(0xc)
#define DM_COM_LOSS		 		(0xd)
#define DM_OVER_LOAD 			(0xe)

// Motor 객체
typedef struct {
    uint16_t      status;
    float         Pd;
    float         Vd;
    float         state_q;
    float         state_dq;
    float         state_tau;
    float 		  temp;
    uint16_t      SlaveID;
    uint16_t      MasterID;
    DM_Motor_Type MotorType;
    bool          isEnable;
    Control_Type  NowControlMode;
    float         temp_param_dict[256];
    uint32_t      can_rx_timeout_cnt;   /**< CAN reception timeout counter */
} Motor;

// MotorControl 객체
typedef struct {
    uint8_t       send_data_frame[30];
    float         Limit_Param[9][3];
    Motor*        motors_map[4096];
    uint8_t       data_save[256];
} MotorControl;


// Motor API
Motor*   Motor_init(DM_Motor_Type MotorType, uint16_t SlaveID, uint16_t MasterID);
void     Motor_recv_data(Motor* self, float q, float dq, float tau, float temp, uint16_t status);
float    Motor_getPosition(Motor* self);
float    Motor_getVelocity(Motor* self);
float    Motor_getTorque(Motor* self);
float    Motor_getParam(Motor* self, uint32_t RID);

// MotorControl API
MotorControl* MotorControl_init(void);
void          MotorControl_addMotor(MotorControl* self, Motor* motor);

// CAN 수신 처리
void     recv(MotorControl* self);
void     recv_set_param_data(MotorControl* self);
uint8_t* __extract_packets(MotorControl* self, const uint8_t* data, int length, int* out_count);

// 제어 명령
void     controlMIT(MotorControl* self, Motor* motor, float kp, float kd, float q, float dq, float tau);
//void 	 controlMIT_gripper(MotorControl* self, Motor* motor, uint8_t cmd, float vel, float tor);
void     control_delay(MotorControl* self, Motor* motor, float kp, float kd, float q, float dq, float tau, float delay);
void     control_Pos_Vel(MotorControl* self, Motor* motor, float pos_des, float vel_des);
void     control_Vel(MotorControl* self, Motor* motor, float Vel_desired);
void     control_pos_force(MotorControl* self, Motor* motor, float pos_des, float vel_des, float i_des);
void     enable(MotorControl* self, Motor* motor);
void     enable_old(MotorControl* self, Motor* motor, Control_Type ControlMode);
void     disable(MotorControl* self, Motor* motor);
void     set_zero_position(MotorControl* self, Motor* motor);
void     refresh_motor_status(MotorControl* self, Motor* motor);

// 확장 API
void     switchControlMode(MotorControl* self, Motor* motor, Control_Type ControlMode);
void     save_motor_param(MotorControl* self, Motor* motor);
void     change_limit_param(MotorControl* self, DM_Motor_Type Motor_Type, float PMAX, float VMAX, float TMAX);
bool     change_motor_param(MotorControl* self, Motor* motor, uint8_t RID, float data);
void     __write_motor_param(MotorControl* self, Motor* motor, uint8_t RID, float data);
float    read_motor_param(MotorControl* self, Motor* motor, uint8_t RID);

#endif // DMCAN_H
