
#include "m95m02_eeprom.h"

#include "main.h"
#include "hw_config.h"

//#include "extern_var.h"

//uint8_t temp_buff[M95M02_MAX_BUFFER_SIZE]={0};


//Indy7
int32_t eeprom_indy7_write_serial_number(uint8_t *snumber, int len)
{

	if (len<0) return len;
	if (len>INDY7_SERIAL_LEN_MAX)
	{
		len=INDY7_SERIAL_LEN_MAX;
	}
	uint8_t snumber_temp[INDY7_SERIAL_LEN_MAX+1];
	int i;
	snumber_temp[0]=(uint8_t) len;
	for (i=0; i<len; ++i)
		snumber_temp[i+1]=snumber[i];
	m95m02_commandWREN();
	m95m02_write_buff(EEPROM_INDY7_SERIAL_START_ADDRESS, snumber_temp, len+1);
	delay_ms(100);
	return len;
}

int32_t eeprom_indy7_read_serial_number(uint8_t *snumber, int len)
{
	uint8_t snumber_temp[INDY7_SERIAL_LEN_MAX+1];
	if (len<0) return -1;
	if (len>INDY7_SERIAL_LEN_MAX)
		len=INDY7_SERIAL_LEN_MAX;

	m95m02_read_buff(EEPROM_INDY7_SERIAL_START_ADDRESS, snumber_temp, len+1);
	uint8_t rlen=snumber_temp[0];
	if (rlen<=0) return 0;

	int i;
	for (i=0; i<len; ++i)
		snumber[i]=snumber_temp[i+1];
	return rlen;
}


int32_t eeprom_core_write_zero_pos(int32_t zpos, int idx)
{
	if ((idx<0) || (idx>=INDY7_CORE_NUM_MAX)) return -1;
	m95m02_commandWREN();
	m95m02_write_int32(EEPROM_CORE_ZERO_POS_START_ADDRESS(idx), zpos);
	delay_ms(10);
	return 0;
}

int32_t eeprom_core_read_zero_pos(int idx)
{
	if ((idx<0) || (idx>=INDY7_CORE_NUM_MAX)) return 0;
	return m95m02_read_int32(EEPROM_CORE_ZERO_POS_START_ADDRESS(idx));
}

int32_t  eeprom_indy7_write_core_num(uint32_t core_num)
{
	if (core_num>INDY7_CORE_NUM_MAX) return -1;
	m95m02_commandWREN();
	m95m02_write_int32(EEPROM_INDY7_ZERO_POS_START_ADDRESS, core_num);
	delay_ms(10);
	return 0;
}
uint32_t eeprom_indy7_read_core_num(void)
{
	return m95m02_read_int32(EEPROM_INDY7_ZERO_POS_START_ADDRESS);
}


int32_t	eeprom_indy7_write_zero_pos(int32_t zpos[], int core_num)
{
	if ((core_num<0) || (core_num>INDY7_CORE_NUM_MAX)) return -1;
	int32_t temp_i32[INDY7_CORE_NUM_MAX+1]={0};
	int i;
	temp_i32[0]=core_num;
	for (i=0; i<core_num; ++i)
		temp_i32[i+1]=zpos[i];

	m95m02_commandWREN();
	m95m02_write_buff_int32(EEPROM_INDY7_ZERO_POS_START_ADDRESS, temp_i32, core_num+1);
	delay_ms(20);
	return core_num;
}

int32_t eeprom_indy7_read_zero_pos(int32_t zpos[], int core_num)
{
	if ((core_num<0) || (core_num>INDY7_CORE_NUM_MAX)) return -1;
	int32_t temp_i32[INDY7_CORE_NUM_MAX+1]={0};
	m95m02_read_buff_int32(EEPROM_INDY7_ZERO_POS_START_ADDRESS, temp_i32, core_num+1);
	uint32_t rcore_num=temp_i32[0];
	if (rcore_num<=0) return 0;
	if (rcore_num>INDY7_CORE_NUM_MAX) return rcore_num;
	int i;
	for (i=0; i<core_num; ++i)
		zpos[i]=temp_i32[i+1];
	return core_num;
}


//Collision detect gains
int32_t eeprom_core_write_collision_gains(float col_gains[], int core_idx)
{
	int i;
	if ((core_idx<0) || (core_idx>=INDY7_CORE_NUM_MAX)) return -1;
	m95m02_commandWREN();
	for (i=0; i<COLLISION_GAINS_NUM; ++i){
		m95m02_write_float(EEPROM_CORE_COLLISION_GAINS_START_ADDRESS(core_idx)+4*i, col_gains[i]);
		delay_ms(10);
	}
	return 0;
}

int32_t eeprom_core_read_collision_gains(float col_gains[], int core_idx)
{
	int i;
	if ((core_idx<0) || (core_idx>=INDY7_CORE_NUM_MAX)) return 0;
	for (i=0; i<COLLISION_GAINS_NUM; ++i){
		col_gains[i]=m95m02_read_float(EEPROM_CORE_COLLISION_GAINS_START_ADDRESS(core_idx)+4*i);
	}
	return 0;
}

/*
int32_t	eeprom_indy7_write_collision_gains(float col_gains[], int core_num)
{
	if ((core_num<0) || (core_num>INDY7_CORE_NUM_MAX)) return -1;
	float temp_f[COLLISION_GAINS_NUM*INDY7_CORE_NUM_MAX+1]={0};
	int i;
	temp_i32[0]=core_num;
	for (i=0; i<core_num; ++i)
		temp_i32[i+1]=zpos[i];

	m95m02_commandWREN();
	m95m02_write_buff_int32(EEPROM_INDY7_ZERO_POS_START_ADDRESS, temp_i32, core_num+1);
	delay_ms(20);
	return core_num;
}
*/





//******************************************** ONLY APPLIED for CORE DRIVER *************************
//NRMK drive
void eeprom_write_motor_calib_status(uint32_t status)
{
	m95m02_commandWREN();
	m95m02_write_int32(EEPROM_MOTOR_CALIB_START_ADDRESS, status);
	delay_ms(10);
}

uint32_t eeprom_read_motor_calib_status(void)
{
	return m95m02_read_int32(EEPROM_MOTOR_CALIB_START_ADDRESS);
}


void eeprom_write_pi_gain(float Kp, float Ki)
{
	int32_t temp_i32[EEPROM_PI_GIAN_SIZE]={1, 1, 1};

	memcpy(&temp_i32[1], &Kp, 4);
	memcpy(&temp_i32[2], &Ki, 4);
	m95m02_commandWREN();
	m95m02_write_buff_int32(EEPROM_PI_GIAN_START_ADDRESS, temp_i32, EEPROM_PI_GIAN_SIZE);
	delay_ms(100);
}


int  eeprom_read_pi_gain(float  *Kp, float *Ki)
{
	int32_t temp_i32[EEPROM_PI_GIAN_SIZE]={0, 0, 0};
	int gain_existed=0;
	float tKp, tKi;

	m95m02_read_buff_int32(EEPROM_PI_GIAN_START_ADDRESS, temp_i32, EEPROM_PI_GIAN_SIZE);

	memcpy(&tKp, &temp_i32[1], 4);
	memcpy(&tKi, &temp_i32[2], 4);

	if (temp_i32[0]==1)
	{
		gain_existed=1;
	}

	if (gain_existed)
	{
		*Kp=tKp;
		*Ki=tKi;
	}

	return gain_existed;
}


//EEPROM---------------------------------------------------
uint8_t M95M02_SPI_ReadByte(uint8_t SendData)
{
//  	SPI_MASTER_STATUS_t Status; Commented out by Dr. C. H. Lee
  	uint8_t GetData=0;
//  	XMC_USIC_CH_SetWordLength(SPI_MASTER_EEPROM.channel, 8);
//  	XMC_USIC_CH_SetFrameLength( SPI_MASTER_EEPROM.channel, 8);
// 	XMC_USIC_CH_SetFrameLength( SPI_MASTER_EEPROM.channel, 32);

  	//SPI_MASTER_EnableSlaveSelectSignal(&SPI_MASTER_EEPROM, SPI_MASTER_SS_SIGNAL_0 );
  	//SPI_MASTER_EnableSlaveSelectSignal(&SPI_MASTER_EEPROM, SPI_MASTER_SS_SIGNAL_1 );

   // Send & receive at same time
//  	Status = SPI_MASTER_Transfer( &SPI_MASTER_EEPROM, &SendData, &GetData, 1); Commented out by Dr. C. H. Lee

  	// block, wait to complete
	while(SPI_MASTER_EEPROM.runtime->tx_busy);
	while(SPI_MASTER_EEPROM.runtime->rx_busy);

  	return GetData;
}


SPI_MASTER_STATUS_t M95M02_SPI_ReadBytes(uint8_t*  SendData, uint8_t* GetData, uint8_t DataNum)
{
  	SPI_MASTER_STATUS_t Status;

//  	XMC_USIC_CH_SetWordLength(SPI_MASTER_EEPROM.channel, 40);
//  	XMC_USIC_CH_SetFrameLength( SPI_MASTER_EEPROM.channel, 8);
// 	XMC_USIC_CH_SetFrameLength(SPI_MASTER_EEPROM.channel, 40);

  	//SPI_MASTER_EnableSlaveSelectSignal(&SPI_MASTER_EEPROM, SPI_MASTER_SS_SIGNAL_0 );
  	//SPI_MASTER_EnableSlaveSelectSignal(&SPI_MASTER_EEPROM, SPI_MASTER_SS_SIGNAL_1 );

   // Send & receive at same time
  	Status = SPI_MASTER_Transfer( &SPI_MASTER_EEPROM, SendData, GetData, DataNum);

  	// block, wait to complete
	while(SPI_MASTER_EEPROM.runtime->tx_busy);
	while(SPI_MASTER_EEPROM.runtime->rx_busy);

  	return Status;
}


void m95m02_init(void)
{
	M95M02_W_Protect_Init();
//	M95M02_W_Protect_Disable();
	M95M02_W_Protect_Enable();

	M95M02_SPI_GPIO_Init();
	M95M02_SPI_DeSelect();
}



/******************************************************************************/
/*!
 *  @function		commandWREN
 *  @parameters		None
 *	@returns		None
 *	@description	Sends the WRITE_ENABLE command to the EEPROM. This should
 *					happen immediately before sending the write command,
 *					including when writing to the EEPROM's status register.
******************************************************************************/
void m95m02_commandWREN (void)
{
	M95M02_SPI_Select();
    M95M02_SPI_ReadByte(M95M02_CMD_WREN);
    M95M02_SPI_DeSelect();
}



/******************************************************************************/
/*!
 *  @function		m95m02_commandWRITE
 *  @parameters		None
 *	@returns		None
 *	@description	Sends the WRITE command to the EEPROM. This should happen
 *					immediately before sending data to be written, including
 *					when writing to the EEPROM's status register.
******************************************************************************/
void m95m02_commandWRITE (void)
{
	M95M02_SPI_Select();
    M95M02_SPI_ReadByte(M95M02_CMD_WRITE);
    M95M02_SPI_DeSelect();
}


/******************************************************************************/
/*!
 *  @function		commandREAD
 *  @parameters		None
 *	@returns		None
 *	@description	Sends the READ command to the EEPROM. This should happen
 *					immediately before reading data from the EEPROM.
******************************************************************************/
void m95m02_commandREAD (void)
{
	M95M02_SPI_Select();
    M95M02_SPI_ReadByte(M95M02_CMD_READ);
    M95M02_SPI_DeSelect();
}


/******************************************************************************/
/*!
 *  @function		getWIP
 *  @parameters		None
 *	@returns		WRITE_IN_PROGRESS flag from the EEPROM status register
 *	@description	Reads the EEPROM status register and returns the masked
 *					WIP flag. This function can be repeatedly called in a while
 *					loop to repeatedly poll the WIP flag until cleared for
 *					faster write operation (as opposed to waiting in a delay
 *					loop for the worst-case write time).
******************************************************************************/
uint8_t m95m02_getWIP (void)
{
	//return (this->getStatus() & M95M02_STATUS_REGISTER_WIP_BIT);	//FIXME
	return 0;
}


/******************************************************************************/
/*!
 *  @function		getStatus
 *  @parameters		None
 *	@returns		EEPROM status register
 *	@description	Reads the status register from the EEPROM and returns the
 *					data
******************************************************************************/
uint8_t m95m02_getStatus (void)
{
	uint8_t retVal = 0;
	M95M02_SPI_Select();
	M95M02_SPI_ReadByte(M95M02_CMD_RDSR);
	retVal = M95M02_SPI_ReadByte(0);
	M95M02_SPI_DeSelect();
	return retVal;
}







/******************************************************************************/
/*!
 *  @function		write
 *  @parameters		address, data
 *	@returns		number of bytes written (always 1)
 *	@description	Writes one byte to the specified address.
******************************************************************************/
uint8_t m95m02_write (uint32_t address, uint8_t data)
{
	M95M02_SPI_Select();

	uint8_t cmd_buff[4]={M95M02_CMD_WRITE, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF};
	//send CMD_WRITE instruction and address to device
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);

    M95M02_SPI_ReadByte(data);

    M95M02_SPI_DeSelect();

	return 1;
}


/******************************************************************************/
/*!
 *  @function		write
 *  @parameters		address, pBuffer, numBytes
 *	@returns		number of bytes written
 *	@description	Writes the specified number of bytes starting at the
 *					specified address. Data is written from a buffer which must
 *					be passed to the function.
******************************************************************************/
uint8_t m95m02_write_buff(uint32_t address, uint8_t * pBuffer, uint32_t numBytes)
{
	M95M02_SPI_Select();
	uint8_t cmd_buff[4]={M95M02_CMD_WRITE, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF};
	//send CMD_WRITE instruction and address to device
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);
	//write data to device
	M95M02_SPI_ReadBytes(pBuffer, pBuffer, numBytes);

	M95M02_SPI_DeSelect();

	return numBytes;
}


uint8_t m95m02_write_int32(uint32_t address, int32_t idata)
{
	 M95M02_SPI_Select();
//	 uint8_t cmd_buff[8]={M95M02_CMD_WRITE, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF,
//				 (idata>>24) & 0xFF, (idata>>16) & 0xFF, (idata>>8) & 0xFF, idata & 0xFF};
//	 M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 8);
//
	uint8_t cmd_buff[4]={M95M02_CMD_WRITE, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF};
	uint8_t tmp_buff[4]={0};
	//send CMD_WRITE instruction and address to device
	M95M02_SPI_ReadBytes(cmd_buff, tmp_buff, 4);
	//write data to device
	memcpy(cmd_buff, &idata, 4);
	M95M02_SPI_ReadBytes( cmd_buff,  tmp_buff, 4);

	M95M02_SPI_DeSelect();
//
//	return 4;

//	uint8_t tmp_buff[4]={0};
//	memcpy(tmp_buff, &idata, 4);
//	m95m02_write_buff(address, tmp_buff, 4);

	return 0; // added by Dr. C. H. Lee
}


uint8_t m95m02_write_float(uint32_t address, float fdata)
{
	 M95M02_SPI_Select();

	uint8_t cmd_buff[4]={M95M02_CMD_WRITE, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF};
	uint8_t tmp_buff[4]={0};
	//send CMD_WRITE instruction and address to device
	M95M02_SPI_ReadBytes(cmd_buff, tmp_buff, 4);
	//write data to device
	memcpy(cmd_buff, &fdata, 4);
	M95M02_SPI_ReadBytes( cmd_buff,  tmp_buff, 4);
	M95M02_SPI_DeSelect();

	return 0; // added by Dr. C. H. Lee
}


 uint8_t m95m02_write_buff_int32(uint32_t address, int32_t * pBuffer,uint32_t numData)
 {
	M95M02_SPI_Select();
	uint8_t cmd_buff[4]={M95M02_CMD_WRITE, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF};
	//send CMD_WRITE instruction and address to device
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);
	//write data to device
	M95M02_SPI_ReadBytes((uint8_t*) pBuffer, (uint8_t*) pBuffer, 4*numData);
	M95M02_SPI_DeSelect();

	return numData;
 }


/******************************************************************************/
/*!
 *  @function		read
 *  @parameters		address, pBuffer
 *	@returns		number of bytes read (always 1)
 *	@description	Reads one byte from the specified address
******************************************************************************/
uint8_t m95m02_read (uint32_t address, uint8_t * pBuffer)
{
	M95M02_SPI_Select();

	uint8_t cmd_buff[4]={M95M02_CMD_READ, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF};
	//send CMD_READ instruction and address to device
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);

	*pBuffer = M95M02_SPI_ReadByte(0);

	 M95M02_SPI_DeSelect();

	return 1;
}


/******************************************************************************/
/*!
 *  @function		read
 *  @parameters		address, pBuffer, numBytes
 *	@returns		number of bytes read
 *	@description	Reads the specified number of bytes starting from the
 *					specified address. Data is placed into a buffer which must
 *					be passed to the function. Buffer size must be greater than
 *					or equal to the number of bytes being read.
******************************************************************************/
uint8_t m95m02_read_buff (uint32_t address, uint8_t * pBuffer, uint32_t numBytes)
{
	M95M02_SPI_Select();

	uint8_t cmd_buff[4]={M95M02_CMD_READ, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF};
	//send CMD_READ instruction and address to device
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);
	//read data from device
    M95M02_SPI_ReadBytes(pBuffer, pBuffer, numBytes);

    M95M02_SPI_DeSelect();

	return numBytes;
}



int32_t m95m02_read_int32(uint32_t address)
{
	int32_t idata=0;
	M95M02_SPI_Select();

	uint8_t cmd_buff[4]={M95M02_CMD_READ, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF};
	//send CMD_READ instruction and address to device
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);

	memcpy(&idata, cmd_buff, 4);

	M95M02_SPI_DeSelect();
	return idata;
}

float m95m02_read_float(uint32_t address)
{
	float fdata=0;
	M95M02_SPI_Select();

	uint8_t cmd_buff[4]={M95M02_CMD_READ, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF};
	//send CMD_READ instruction and address to device
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);

	memcpy(&fdata, cmd_buff, 4);

	M95M02_SPI_DeSelect();
	return fdata;
}



uint8_t m95m02_read_buff_int32(uint32_t address, int32_t * pBuffer, uint32_t numData)
{
	M95M02_SPI_Select();

	uint8_t cmd_buff[4]={M95M02_CMD_READ, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF};
	//send CMD_READ instruction and address to device
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);

	//read data from device
	M95M02_SPI_ReadBytes((uint8_t*) pBuffer, (uint8_t*) pBuffer, 4*numData);

    M95M02_SPI_DeSelect();

	return numData;

}



/******************************************************************************/
/*!
 *  @function		readIDPage
 *  @parameters		address, pBuffer, size
 *	@returns		None
 *	@description	Reads the identification page to a buffer.
******************************************************************************/
void m95m02_readIDPage (uint8_t address, uint8_t * pBuffer, uint16_t size)
{
	M95M02_SPI_Select();
	uint8_t cmd_buff[4]={M95M02_CMD_READ_ID, 0, 0, address};
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);

	M95M02_SPI_ReadBytes((uint8_t *) pBuffer, (uint8_t *) pBuffer, size);
	M95M02_SPI_DeSelect();
}



/******************************************************************************/
/*!
 *  @function		writeIDPage
 *  @parameters		address, pBuffer, size
 *	@returns		None
 *	@description	Writes the identification page from a buffer.
******************************************************************************/
void m95m02_writeIDPage (uint8_t address, uint8_t * pBuffer, uint16_t size)
{
	M95M02_SPI_Select();
	uint8_t cmd_buff[4]={M95M02_CMD_WRITE_ID, 0, 0, address};
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);

	M95M02_SPI_ReadBytes(pBuffer, pBuffer, size);

	M95M02_SPI_DeSelect();
}


/******************************************************************************/
/*!
 *  @function		readLockStatus
 *  @parameters		data
 *	@returns		None
 *	@description	Reads the lock status from the EEPROM into a buffer
******************************************************************************/
void m95m02_readLockStatus (uint8_t * data)
{
	M95M02_SPI_Select();
	uint8_t cmd_buff[4]={M95M02_CMD_READ_LOCK_STATUS, 0, 0x04, 0}; // Address bit A10 must be 1; all other address
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 4);

	*data = M95M02_SPI_ReadByte(0);
	M95M02_SPI_DeSelect();
}


/******************************************************************************/
/*!
 *  @function		lockID
 *  @parameters		None
 *	@returns		None
 *	@description	Sends the lock ID command
******************************************************************************/
void m95m02_lockID (void)
{
	M95M02_SPI_Select();
	uint8_t cmd_buff[5]={M95M02_CMD_LOCK_ID, 0, 0x04, 0, 0x02}; // Address bit A10 must be 1; all other address
	M95M02_SPI_ReadBytes(cmd_buff, cmd_buff, 5);				// binary value xxxx xx1x, where x = Don't Care
}


