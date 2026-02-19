#include <dmcan.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include "main.h"
#include "hw_config.h"

// 유틸리티 함수
void LIMIT_MIN_MAX(float *x, float min, float max) {
    if (*x <= min) *x = min;
    else if (*x > max) *x = max;
}

int float_to_uint(float x, float x_min, float x_max, int bit) {
    float span = x_max - x_min;
    float offset = x_min;
//    return (int) ((x-offset)*((float)((1<<bit)-1))/span);
    return (int) ((x-offset)*((float)(1<<bit))/span);
 }

float uint_to_float(uint32_t x_int, float x_min, float x_max, int bit) {
    float span = x_max - x_min;
    float offset = x_min;
//    return ((float)x_int) * span / ((float)((1<<bit)-1)) + offset;
    return ((float)x_int) * span / ((float)(1<<bit)) + offset;  // modified by mckim
}

void float_to_uint8s(float value, uint8_t out[4]) {
    uint32_t v;
    memcpy(&v, &value, sizeof(float));
    out[0] = v & 0xFF;
    out[1] = (v >> 8) & 0xFF;
    out[2] = (v >> 16) & 0xFF;
    out[3] = (v >> 24) & 0xFF;
}

void data_to_uint8s(uint32_t value, uint8_t out[4]) {
    out[0] = (value) & 0xFF;
    out[1] = (value >> 8) & 0xFF;
    out[2] = (value >> 16) & 0xFF;
    out[3] = (value >> 24) & 0xFF;
}

bool is_in_ranges(uint8_t number) {
    //XMC_GPIO_ToggleOutput(LED2);
    return (number >= 7 && number <= 10)
        || (number >= 13 && number <= 16)
        || (number >= 35 && number <= 36);
}

uint32_t uint8s_to_uint32(uint8_t b1, uint8_t b2, uint8_t b3, uint8_t b4) {
    return ((uint32_t)b1) | ((uint32_t)b2 << 8) | ((uint32_t)b3 << 16) | ((uint32_t)b4 << 24);
}

float uint8s_to_float(uint8_t b1, uint8_t b2, uint8_t b3, uint8_t b4) {
    uint32_t v = uint8s_to_uint32(b1, b2, b3, b4);
    float f;
    memcpy(&f, &v, sizeof(float));
    return f;
}

void print_hex(const uint8_t* data, int length) {
    for (int i = 0; i < length; ++i) {
        printf("%02X ", data[i]);
    }
    printf("\n");
}

int get_enum_by_index(int index) {
    // 사용자 정의 enum 매핑 필요 시 구현
    return index;
}

// Motor 생성 및 상태 접근
Motor* Motor_init(DM_Motor_Type MotorType, uint16_t SlaveID, uint16_t MasterID) {
    Motor* self = (Motor*)malloc(sizeof(Motor));
    memset(self, 0, sizeof(Motor));
    self->SlaveID = SlaveID;
    self->MasterID = MasterID;
    self->MotorType = MotorType;
    self->NowControlMode = MIT;
    self->can_rx_timeout_cnt = 0;  // Initialize CAN timeout counter
    return self;
}

void Motor_recv_data(Motor* self, float q, float dq, float tau, float temp, uint16_t status) {
    self->state_q   = q;
    self->state_dq  = dq;
    self->state_tau = tau;
    self->temp = temp;
    self->status = status;
}

float Motor_getPosition(Motor* self) { return self->state_q; }
float Motor_getVelocity(Motor* self) { return self->state_dq; }
float Motor_getTorque(Motor* self)   { return self->state_tau; }
float Motor_getParam(Motor* self, uint32_t RID) {
    return self->temp_param_dict[RID];
}

// MotorControl 생성 및 맵핑
MotorControl* MotorControl_init(void) {
    MotorControl* self = (MotorControl*)malloc(sizeof(MotorControl));
    uint8_t init_frame[30] = {
        0x55,0xAA,0x1E,0x03,0x01, 0x00,0x00,0x00,0x0A,0x00,
        0x00,0x00,0x00,0x00,0x00, 0x00,0x00,0x00,0x08,0x00,
        0x00,0x00,0x00,0x00,0x00, 0x00,0x00,0x00,0x00,0x00
    };
    memcpy(self->send_data_frame, init_frame, sizeof(init_frame));
    float tmp[9][3] = {
        {12.5f,30.0f,10.0f},{12.56637f,50.2650f,10.0f},{12.5f,8.0f,28.0f}, //4310, 4310_48V
        {12.5f,10.0f,28.0f},{12.5f,45.0f,20.0f},{12.5f,45.0f,40.0f},
        {12.5f,45.0f,54.0f},{12.5f,25.0f,200.0f},{12.5f,20.0f,200.0f}
    };
    memcpy(self->Limit_Param, tmp, sizeof(tmp));
    memset(self->motors_map, 0, sizeof(self->motors_map));
    memset(self->data_save, 0, sizeof(self->data_save));
    return self;
}

void MotorControl_addMotor(MotorControl* self, Motor* motor) {
    self->motors_map[motor->SlaveID] = motor;
    if (motor->MasterID != 0) {
        self->motors_map[motor->MasterID] = motor;
    }
}

// 내부 패킷 처리
static void __send_data(MotorControl* self, uint32_t motor_id, const uint8_t* data) {
	// SEGGER_RTT_printf(0, "Sending -> ID: 0x%03X, Data: %02X %02X %02X %02X %02X %02X %02X %02X\r\n",
	//             (unsigned int)motor_id,
	//             data[0], data[1], data[2], data[3], data[4], data[5], data[6], data[7]);
	CAN_SendFrame(motor_id, data, 8);
}

/*
static void __process_packet(MotorControl* self, const uint8_t* data, uint32_t canid) {
    Motor* m = self->motors_map[canid];

    if (!m) return;
    // Position: 16-bit from data[2] and data[3]
	uint16_t q_uint = (uint16_t)(((uint16_t)data[2] << 8) | data[3]);

	// Velocity: 12-bit from data[4] and data[5]
	uint16_t dq_uint = (uint16_t)(((uint16_t)data[4] << 4) | (data[5] >> 4));

	// Torque: 12-bit from data[5] and data[6]
	uint16_t tau_uint = (uint16_t)((((uint16_t)data[5] & 0x0F) << 8) | data[6]);

    DM_Motor_Type mt = m->MotorType;
    float Q_MAX   = self->Limit_Param[mt][0];
    float DQ_MAX  = self->Limit_Param[mt][1];
    float TAU_MAX = self->Limit_Param[mt][2];
    float recv_q   = uint_to_float(q_uint,   -Q_MAX,   Q_MAX,   16);
    float recv_dq  = uint_to_float(dq_uint,  -DQ_MAX,  DQ_MAX,  12);
    float recv_tau = uint_to_float(tau_uint, -TAU_MAX, TAU_MAX, 12);

    SEGGER_RTT_printf(0, "pos : %016x\r\n", recv_q);
    SEGGER_RTT_printf(0, "vel : %016x\r\n", recv_dq);
    SEGGER_RTT_printf(0, "tor : %016x\r\n", recv_tau);

    Motor_recv_data(m, recv_q, recv_dq, recv_tau);
}
*/

// Added Function
static void __process_state_feedback(MotorControl* self, const uint8_t* data, uint32_t canid) {
	if (canid < 0x10) return;

    uint16_t slave_id = data[0] & 0x0f;
    if (slave_id >= 4096) return;

    Motor* m = self->motors_map[slave_id];
    if (!m) return;



    uint16_t q_uint = ((uint16_t)data[1] << 8) | data[2];
    uint16_t dq_uint = (((uint16_t)data[3] << 4) | data[4] >> 4);
    uint16_t tau_uint = ((uint16_t)(data[4] & 0x0F) << 8) | data[5];
    int8_t temp_int  = data[7];  // temperature of motor coil

    DM_Motor_Type mt = m->MotorType;
    float P_MAX   = self->Limit_Param[mt][0];
    float V_MAX   = self->Limit_Param[mt][1];
    float T_MAX   = self->Limit_Param[mt][2];

    uint16_t recv_status = (data[0]>>4) & 0x0f;
    float recv_q   = uint_to_float(q_uint,   -P_MAX,   P_MAX,   16);
    float recv_dq  = uint_to_float(dq_uint,  -V_MAX,   V_MAX,   12);
    float recv_tau = uint_to_float(tau_uint, -T_MAX,   T_MAX,   12);
    float recv_temp = (float) temp_int;

    Motor_recv_data(m, recv_q, recv_dq, recv_tau,recv_temp,recv_status);
    
    /* Reset CAN timeout counter on successful reception */
    m->can_rx_timeout_cnt = 0;
}

static void __process_set_param_packet(MotorControl* self, const uint8_t* data, uint32_t canid) {
	uint8_t subcmd = data[2];
	if (subcmd == 0x33 || subcmd == 0x55) {
		uint16_t slaveId  = ((uint16_t)data[1] << 8) | data[0];
		uint32_t masterid = (canid == 0 ? slaveId : canid);
		Motor* m = self->motors_map[masterid];
		if (!m) {
			m = self->motors_map[slaveId];
			if (!m) return;
		}
		uint8_t RID = data[3];
		if (is_in_ranges(RID)) {
			uint32_t num = uint8s_to_uint32(data[4], data[5], data[6], data[7]);
			m->temp_param_dict[RID] = (float)num;
		} else {
			float f = uint8s_to_float(data[4], data[5], data[6], data[7]);
			m->temp_param_dict[RID] = f;
		}
	}
}

void recv(MotorControl* self) {
	uint32_t canid;
	uint8_t buf[8], len;


	CAN_NODE_MO_Receive((CAN_NODE_LMO_t *)&Motor_LMO_Rx);
	canid  = Motor_LMO_Rx.mo_ptr->can_identifier;
	len = Motor_LMO_Rx.mo_ptr->can_data_length;
	memcpy(buf, Motor_LMO_Rx.mo_ptr->can_data_byte, len);

	if (buf[2] == 0x33 || buf[2] == 0x55) {
		__process_set_param_packet(self, buf, canid);
	}
	else {
		__process_state_feedback(self, buf, canid);
	}
}

void recv_set_param_data(MotorControl* self) {
    XMC_CAN_MO_t* mo = CAN_NODE_5_LMO_02_Config.mo_ptr;
	uint32_t canid = mo->can_identifier;
	uint8_t len   = mo->can_data_length;
	uint8_t buf[8];
	memcpy(buf, mo->can_data_byte, len);
	__process_set_param_packet(self, buf, canid);
}

uint8_t* __extract_packets(MotorControl* self, const uint8_t* data, int length, int* out_count) {
    *out_count = 0;
    return NULL;
}

static void __control_cmd(MotorControl* self, Motor* motor, uint8_t cmd) {
    uint8_t buf[8] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF, cmd};
    __send_data(self, motor->SlaveID, buf);
}

void controlMIT(MotorControl* self, Motor* motor, float kp, float kd, float q, float dq, float tau) {
    if (!self->motors_map[motor->SlaveID]) return;
    uint16_t kp_u   = float_to_uint(kp,  0.0f,  500.0f, 12);
    uint16_t kd_u   = float_to_uint(kd,  0.0f,   5.0f, 12);
    DM_Motor_Type mt = motor->MotorType;
    float Q_MAX     = self->Limit_Param[mt][0];
    float DQ_MAX    = self->Limit_Param[mt][1];
    float TAU_MAX   = self->Limit_Param[mt][2];
    uint16_t q_u    = float_to_uint(q,  -Q_MAX,  Q_MAX, 16);
	uint16_t dq_u2  = float_to_uint(dq, -DQ_MAX, DQ_MAX, 12);
	uint16_t tau_u2 = float_to_uint(tau,-TAU_MAX,TAU_MAX,12);
    uint8_t data_buf[8];
    data_buf[0] = (q_u >> 8) & 0xFF;
    data_buf[1] =  q_u & 0xFF;
    data_buf[2] = dq_u2 >> 4;
    data_buf[3] = ((dq_u2 & 0xF) << 4) | ((kp_u >> 8) & 0xF);
    data_buf[4] = kp_u & 0xFF;
    data_buf[5] = kd_u >> 4;
    data_buf[6] = ((kd_u & 0xF) << 4) | ((tau_u2 >> 8) & 0xF);
    data_buf[7] = tau_u2 & 0xFF;
    __send_data(self, motor->SlaveID, data_buf);
    //recv(self);
}


void control_delay(MotorControl* self, Motor* motor, float kp, float kd, float q, float dq, float tau, float delay) {
    controlMIT(self, motor, kp, kd, q, dq, tau);
    // TODO: 필요한 경우 RTOS 딜레이나 타이머로 대체
}

void control_Pos_Vel(MotorControl* self, Motor* motor, float P_desired, float V_desired) {
    if (!self->motors_map[motor->SlaveID]) return;
    uint16_t motorid = 0x100 + motor->SlaveID;
    uint8_t buf[8];
    float_to_uint8s(P_desired, buf);
    float_to_uint8s(V_desired, buf + 4);
    __send_data(self, motorid, buf);
    //recv(self);
}

void control_Vel(MotorControl* self, Motor* motor, float Vel_desired) {
    if (!self->motors_map[motor->SlaveID]) return;
    uint16_t motorid = 0x200 + motor->SlaveID;
    uint8_t buf[8];
    float_to_uint8s(Vel_desired, buf);
    __send_data(self, motorid, buf);
    //recv(self);
}

void control_pos_force(MotorControl* self, Motor* motor, float Pos_des, float Vel_des, float i_des) {
    if (!self->motors_map[motor->SlaveID]) return;
    uint16_t motorid = 0x300 + motor->SlaveID;
    uint8_t buf[8];
    float_to_uint8s(Pos_des, buf);
    uint16_t vel_u = (uint16_t)Vel_des;
    buf[4] = vel_u & 0xFF;
    buf[5] = vel_u >> 8;
    uint16_t id_u = (uint16_t)i_des;
    buf[6] = id_u & 0xFF;
    buf[7] = id_u >> 8;
    __send_data(self, motorid, buf);
    recv(self);
}

void enable(MotorControl* self, Motor* motor) {
    __control_cmd(self, motor, 0xFC);
    //recv(self);
}

void disable(MotorControl* self, Motor* motor) {
    __control_cmd(self, motor, 0xFD);
}

void set_zero_position(MotorControl* self, Motor* motor) {
    __control_cmd(self, motor, 0xFE);
    //recv(self);
}

void refresh_motor_status(MotorControl* self, Motor* motor) {
    uint8_t buf[8];
    buf[0] = motor->SlaveID & 0xFF;
    buf[1] = motor->SlaveID >> 8;
    buf[2] = 0xCC;
    memset(buf + 3, 0, 5);
    __send_data(self, 0x7FF, buf);
    //recv(self);
}

void __read_RID_param(MotorControl* self, Motor* motor, uint8_t RID) {
    uint8_t buf[8] = {0};
    buf[0] = (motor->SlaveID >> 0) & 0xFF;
    buf[1] = (motor->SlaveID >> 8) & 0xFF;
    buf[2] = 0x33;
    buf[3] = RID;
    // remaining bytes already zero
    //__send_data(self, motor->SlaveID, buf);
    CAN_SendFrame(0x7FF, buf, 8);
}

void __write_motor_param(MotorControl* self, Motor* motor, uint8_t RID, float data) {
    //XMC_GPIO_SetOutputHigh(LED2);
	uint8_t buf[8] = {0};
    buf[0] = (motor->SlaveID >> 0) & 0xFF;
    buf[1] = (motor->SlaveID >> 8) & 0xFF;
    buf[2] = 0x55;
    buf[3] = RID;
    if (is_in_ranges(RID)) {
        data_to_uint8s((uint32_t)data, buf + 4);
    } else {
        float_to_uint8s(data, buf + 4);
    }
    __send_data(self, 0x7FF, buf);
}

void switchControlMode(MotorControl* self, Motor* motor, Control_Type ControlMode) {
    __write_motor_param(self, motor, 10, (float)ControlMode);
   recv_set_param_data(self);
//   if (self->motors_map[motor->SlaveID]) {
//   	float v = self->motors_map[motor->SlaveID]->temp_param_dict[10];
//       return ((int)v) == ControlMode;
//   }
//   return false;
}

void save_motor_param(MotorControl* self, Motor* motor) {
    //__write_motor_param(self, motor, 0xAA, 0.0f);
    //disable(self, motor);

    uint8_t buf[8] = {0};
    buf[0] = (motor->SlaveID >> 0) & 0xFF;
    buf[1] = (motor->SlaveID >> 8) & 0xFF;
    buf[2] = 0xAA;
    buf[3] = 0x00;	buf[4] = 0x00;	buf[5] = 0x00;
    buf[6] = 0x00;	buf[7] = 0x00;

    __send_data(self, 0x7FF, buf);

    disable(self, motor);
}

void change_limit_param(MotorControl* self, DM_Motor_Type Motor_Type, float PMAX, float VMAX, float TMAX) {
    self->Limit_Param[Motor_Type][0] = PMAX;
    self->Limit_Param[Motor_Type][1] = VMAX;
    self->Limit_Param[Motor_Type][2] = TMAX;
}

bool change_motor_param(MotorControl* self, Motor* motor, uint8_t RID, float data) {
/**
\brief      This function will copies the inputs from the local memory to the ESC memory
            to the hardware
**/
    __write_motor_param(self, motor, RID, data);
    delay_ms(100);
    recv_set_param_data(self);
    if (self->motors_map[motor->SlaveID]) {
        float v = self->motors_map[motor->SlaveID]->temp_param_dict[RID];
        return fabsf(v - data) < 0.1f;
    }
    return false;
}

float read_motor_param(MotorControl* self, Motor* motor, uint8_t RID) {
    __read_RID_param(self, motor, RID);
    // recv_set_param_data(self); // run in rx interrupt routine
    delay_ms(100);  // just waiting
    if (self->motors_map[motor->SlaveID]) {
        return self->motors_map[motor->SlaveID]->temp_param_dict[RID];
    }
    return 0.0f;
}
