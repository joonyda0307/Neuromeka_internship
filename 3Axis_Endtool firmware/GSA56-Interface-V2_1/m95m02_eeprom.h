
#ifndef _M95M02_EEPROM_H_
#define _M95M02_EEPROM_H_

#include "xmc_uart.h"
#include "xmc_gpio.h"
#include "xmc_usic.h"
#include "xmc_spi.h"
#include <xmc_vadc.h>
#include <xmc_scu.h>
#include "Dave.h"


//Indy7 parameters:
#define INDY7_SERIAL_LEN_MAX					29	//maximum possible length of serial number
#define INDY7_SERIAL_LEN						12	//current length of serial number format (updated 20180828)
#define EEPROM_INDY7_SERIAL_START_ADDRESS		10	//start address of serial number data in EEPROM (1st byte is for length)

#define INDY7_CORE_NUM_MAX						7	//maximum possible number of core modules
//#define INDY7_CORE_NUM							6	//current indy7 has 6-DOF
#define EEPROM_INDY7_ZERO_POS_START_ADDRESS		50	//start address of zero position data in EEPROM
#define EEPROM_CORE_ZERO_POS_START_ADDRESS(i) 	(EEPROM_INDY7_ZERO_POS_START_ADDRESS+4*(i+1)) //1st int32_t is for core number

//For collision detect gain tunning
//max zero position data: 50 + 4*7 = 78
#define COLLISION_GAINS_NUM					8	//8 data for each joint
#define EEPROM_INDY7_COLLISION_GAINS_START_ADDRESS		80	//start address of collision gain data in EEPROM
#define EEPROM_CORE_COLLISION_GAINS_START_ADDRESS(i) 	(EEPROM_INDY7_COLLISION_GAINS_START_ADDRESS+COLLISION_GAINS_NUM*4*(i+1)) //address of each core number, sizeof(float)=4



int32_t	eeprom_indy7_write_serial_number(uint8_t *snumber, int len);
int32_t eeprom_indy7_read_serial_number(uint8_t *snumber, int len);

int32_t eeprom_core_write_zero_pos(int32_t zpos, int idx);
int32_t eeprom_core_read_zero_pos(int idx);

int32_t  eeprom_indy7_write_core_num(uint32_t core_num);
uint32_t eeprom_indy7_read_core_num(void);

int32_t	eeprom_indy7_write_zero_pos(int32_t zpos[], int core_num);
int32_t eeprom_indy7_read_zero_pos(int32_t zpos[], int core_num);



//Collision detect gains
int32_t eeprom_core_write_collision_gains(float col_gains[], int core_idx);
int32_t eeprom_core_read_collision_gains(float col_gains[], int core_idx);

int32_t	eeprom_indy7_write_collision_gains(float col_gains[], int core_num);
int32_t eeprom_indy7_read_collision_gains(float col_gains[], int core_num);









//******************************************** ONLY APPLIED for CORE DRIVER *************************
//NRMK Drive

//MOTOR CALIBRATION
#define EEPROM_MOTOR_CALIB_START_ADDRESS 100
void eeprom_write_motor_calib_status(uint32_t status);
uint32_t eeprom_read_motor_calib_status(void);

//GAIN
#define EEPROM_PI_GIAN_START_ADDRESS	188
#define EEPROM_PI_GIAN_SIZE				3		//3 DWORD ( indicator 2 for data)

//LOOK-UP Table
#define EEPROM_LOOK_UP_START_ADDRESS	200
#define EEPROM_LOOK_UP_SIZE				14		//14 DWORD (2 for size, token and 12 for data)



void eeprom_write_pi_gain(float Kp, float Ki);
int  eeprom_read_pi_gain(float  *Kp, float *Ki);




//Hardware
#define M95M02_SPI_CS_Pin		P2_3
#define M95M02_SPI_Select()		XMC_GPIO_SetOutputLow(M95M02_SPI_CS_Pin)
#define M95M02_SPI_DeSelect()	XMC_GPIO_SetOutputHigh(M95M02_SPI_CS_Pin)
//#define M95M02_SPI_Select()
//#define M95M02_SPI_DeSelect()
#define M95M02_SPI_GPIO_Init()	XMC_GPIO_SetMode(M95M02_SPI_CS_Pin, XMC_GPIO_MODE_OUTPUT_PUSH_PULL)

#define M95M02_W_Protect_Pin		P2_0
#define M95M02_W_Protect_Enable()	XMC_GPIO_SetOutputLow(M95M02_W_Protect_Pin)
#define M95M02_W_Protect_Disable()	XMC_GPIO_SetOutputHigh(M95M02_W_Protect_Pin)
#define M95M02_W_Protect_Init()		XMC_GPIO_SetMode(M95M02_W_Protect_Pin, XMC_GPIO_MODE_OUTPUT_PUSH_PULL)

//instruction define
#define M95M02_CMD_WREN								0x06
#define M95M02_CMD_WRDI								0x04
#define M95M02_CMD_RDSR								0x05
#define M95M02_CMD_WRSR								0x01
#define M95M02_CMD_READ								0x03
#define M95M02_CMD_WRITE							0x02
#define M95M02_CMD_READ_ID							0x83
#define M95M02_CMD_WRITE_ID							0x82
#define M95M02_CMD_READ_LOCK_STATUS					0x83
#define M95M02_CMD_LOCK_ID							0x82

#define M95M02_STATUS_REGISTER_SRWD_BIT				0x80
#define M95M02_STATUS_REGISTER_BP1_BIT				0x08
#define M95M02_STATUS_REGISTER_BP0_BIT				0x04
#define M95M02_STATUS_REGISTER_BP_MASK		(M95M02_STATUS_REGISTER_BP1_BIT | \
											M95M02_STATUS_REGISTER_BP0_BIT)
#define M95M02_STATUS_REGISTER_WEL_BIT				0x02
#define M95M02_STATUS_REGISTER_WIP_BIT				0x01

#define M95M02_SEND_ADDRESS_STATE_DONE 				0
#define M95M02_SEND_ADDRESS_STATE_BUSY 				1


//user define

#define M95M02_MAX_BUFFER_SIZE		1024
//
#define M95M02_PAGE_SIZE			(256)
#define M95M02_NUM_PAGES			(1024)
#define M95M02_CAPACITY_BYTES		(M95M02_PAGE_SIZE * M95M02_NUM_PAGES)


//function define
void m95m02_commandWREN (void);		// Set the Write Enable Latch (WEL) bit
void m95m02_commandWRITE (void);
void m95m02_commandREAD (void);


void 	m95m02_init(void);						// Initialize interfaces

uint8_t m95m02_write(uint32_t address, 			// Write a byte to EEPROM
				uint8_t data);
uint8_t m95m02_write_buff(uint32_t address, 	// Write numBytes to EEPROM
				uint8_t * pBuffer,
				uint32_t numBytes);

uint8_t m95m02_write_int32(uint32_t address, int32_t idata);	//write a 32-bit integer
uint8_t m95m02_write_buff_int32(uint32_t address, int32_t * pBuffer, uint32_t numData);


uint8_t m95m02_write_float(uint32_t address, float fdata);	//write a 32-bit single precision float
float m95m02_read_float(uint32_t address);


uint8_t m95m02_read(uint32_t address, 			// Read a byte from EEPROM
				uint8_t * pBuffer);
uint8_t m95m02_read_buff(uint32_t address, 			// Read numBytes from EEPROM
				uint8_t * pBuffer,
				uint32_t numBytes);

int32_t m95m02_read_int32(uint32_t address);	//read a 32-bit integer
uint8_t m95m02_read_buff_int32(uint32_t address, int32_t * pBuffer, uint32_t numData);

uint8_t m95m02_getStatus();					// Read the EEPROM status register

uint8_t m95m02_getWIP();						// Get the Write In Progress (WIP)
										// status flag from the status
										// register
void 	m95m02_readIDPage (uint8_t address, 		// Reads the identification page to
				uint8_t * pBuffer,		// a buffer.
				uint16_t size);
void 	m95m02_writeIDPage (uint8_t address, 		// Writes the identification page
				uint8_t * pBuffer, 		// from a buffer.
				uint16_t size);
void 	m95m02_readLockStatus (uint8_t * data);	// Reads the lock status from the
										// EEPROM into a buffer
void 	m95m02_lockID (void);						// Sends the lock ID command



#endif //_M95M02_EEPROM_H_
