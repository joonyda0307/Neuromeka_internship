#include "hw_config.h"
#include "main.h"

int emodi_start_motion=0;

#define EMODI_CTRL_TIMEOUT	20

//old eMoDi
//int32_t  Emodi_Torque_Threshold=125;
//int32_t  DIR_LIM=50; //increase this if timing belt is loosed
////int32_t  DIR_LIM=30;
//
////int32_t  EmoDi_Step=23; //57 ~ 5 degree
//int32_t  EmoDi_Step=57; //57 ~ 5 degree
////int32_t  EmoDi_Step=114; //57 ~ 5 degree
////int32_t	 Move_Step=10;
//int32_t	 Move_Step=5;
//int32_t  Move_Cnt=0;
//int32_t  Move_Start=0;
//int32_t	 EmoDi_Start_Pos=0;
//uint32_t  EmoDi_TimeOut=0;

//new eMoDi (V2)

int32_t eTotalResolution=102400;	//eTotalResolution=encoder*gear=4096*25=102400

int32_t  Emodi_Torque_Threshold=50; //75
int32_t  DIR_LIM=200; //increase this if timing belt is loosed
//int32_t  DIR_LIM=30;

//eMoDi motion step
//int32_t  EmoDi_Step=23;
//int32_t  EmoDi_Step=568; //~2 degree
int32_t  EmoDi_Step=1423; //~5 degree
//int32_t  EmoDi_Step=2845; //~10 degree

//Number of motion in each eMoDi Step
int32_t	 Move_Step_Num=1;

int32_t  Move_Cnt=0;
int32_t  Move_Start=0;
int32_t	 EmoDi_Start_Pos=0;
uint32_t  EmoDi_TimeOut=0;

int32_t	eMoDi_CurAngle=0;
int32_t	eMoDi_ZeroPos=0;

uint8_t eButton[2]={0,0};


unsigned long hex2int(char *a, unsigned int len)
{
    int i;
    unsigned long val = 0;

    for(i=0;i<len;i++)
    {
       if ((a[i] >= '0') && (a[i] <= '9'))
        val += (a[i]-'0')*(1<<(4*(len-1-i)));
       else if ((a[i] >= 'A') && (a[i] <= 'E'))
        val += (a[i]-'A'+10)*(1<<(4*(len-1-i)));
       else if ((a[i] >= 'a') && (a[i] <= 'e'))
        val += (a[i]-'a'+10)*(1<<(4*(len-1-i)));
    }
    return val;
}

void LED_Init(void)
{
	  XMC_GPIO_SetMode(U_G_LED, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
	  XMC_GPIO_SetMode(U_R_LED, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);

	  XMC_GPIO_SetOutputLow(U_G_LED);
	  XMC_GPIO_SetOutputLow(U_R_LED);
}

void Delay(unsigned long n) //n=1000 ~35us
{
	while (--n>0) __NOP();
	//while (--n>0);
}

/*
          Delay:
08006c58:   subs r0, #1					; --n or r0 (1 cycle)
08006c5a:   beq.n 0x8006c60 <Delay+8>	; branch to 0x8006c60 (return) if r0 is equal to Zero (1 cycle or 2 cycles when condition match, so mostly 1 cycle)
08006c5c:   nop							; do nothing (1 cycle)
08006c5e:   b.n 0x8006c58 <Delay>		; branch to 0x8006c58 (2 cycles)
08006c60:   bx lr
-> total cycles for Delay is 5 (except jump call) -> Delay(1000) ~ 5000 cycles ~ 5000/144MHz = 34.7 us
*/

void delay_us(unsigned long us)
{
	unsigned long n=28*us;	//28*5=140 cycles
	while (--n>0) __NOP();	//each loop need 5 cycles

	//last compensation
//	us--;
//	us<<=2; //each us need 4  compensated cycles
//	n=us/5;	//each loop compensates 5 cycles (n is number of loops)
//	while (--n>0) __NOP();

	us--;
	us*=3; //each us need 3  compensated cycles
	n=us/5;	//each loop compensates 5 cycles (n is number of loops)
	while (--n>0) __NOP();
}

/*
          delay_us:
08006b8a:   movs r3, #29		;1 (constant)
08006b8c:   muls r0, r3			;1 (constant)
; start loop
08006b8e:   subs r0, #1					  ;1
08006b90:   beq.n 0x8006b96 <delay_us+12> ;1 (or 2)
08006b92:   nop							  ;1
08006b94:   b.n 0x8006b8e <delay_us+4>    ;2, branch to subs r0, #1
; loop cycles=29*us*5=145*us
08006b96:   bx lr				; 2 cycles (constants)
; total cycles = 2 (movs and muls) + 145*us + 2 (last beq.n)+ 2 (bx)
 */



void delay_ms(unsigned long ms) //Need more fix
{
	delay_us(1000*ms);
//	unsigned long n=28999*ms;
//	while (--n>0) __NOP();
//
//	ms--;
//	ms*=3; //each us need 3  compensated cycles
//	n=ms/5;	//each loop compensates 5 cycles (n is number of loops)
//	while (--n>0) __NOP();
}

/*
#define BTN_RIGHT1	P14_3
#define BTN_DOWN1	P14_4
#define BTN_LEFT1	P14_5
#define BTN_CENTER1	P14_6
#define BTN_UP1		P14_7

#define BTN_RIGHT2	P1_13
#define BTN_DOWN2	P0_13
#define BTN_LEFT2	P3_15
#define BTN_CENTER2	P3_14
#define BTN_UP2		P3_13
*/



void sdo_eeprom_data_read_loop(uint8_t sdo_cmd)
{
//	int core_idx=0;
//	int snum_idx=0;
//	switch (sdo_cmd)
//	{
//		case INDY7_SNUM_LEN_ADDR:
//			SDO_DATA = (uint32_t) rserial_len;
//			SDO_STATUS=sdo_cmd; //update status, reading successfully
//			break;
//
//		case INDY7_SNUM_DATA_ADDR:
//			if ((rserial_len>0) && (rserial_len<=INDY7_SERIAL_LEN_MAX))
//			{
//				if ((SDO_INDEX>=0) && (SDO_INDEX<8))
//					memcpy(&SDO_DATA, &indy7_serial_number[4*SDO_INDEX], 4);
//				SDO_STATUS=SDO_INDEX; //update status, reading successfully
//			}
//			else
//				SDO_STATUS=WR_STATUS_FAIL;
//
//			break;
//		case INDY7_SNUM_4B0_ADDR:
//		case INDY7_SNUM_4B1_ADDR:
//		case INDY7_SNUM_4B2_ADDR:
//		case INDY7_SNUM_4B3_ADDR:	//this is not used in current serial number format
//			snum_idx=sdo_cmd-INDY7_SNUM_4B0_ADDR;
//			if ((rserial_len>0) && (rserial_len<=INDY7_SERIAL_LEN_MAX))
//			{
//				memcpy(&SDO_DATA, &indy7_serial_number[4*snum_idx], 4);
//				SDO_STATUS=sdo_cmd; //update status, reading successfully
//			}
//			else
//				SDO_STATUS=WR_STATUS_FAIL;
//			break;
//
//		case INDY7_CORE_NUM_ADDR:
//			SDO_DATA = (uint32_t) rcore_num;
//			SDO_STATUS=sdo_cmd; //update status, reading successfully
//			break;
//
//		case INDY7_CORE_ZPOS_ADDR:
//			if ((rcore_num>0) && (rcore_num<=INDY7_CORE_NUM_MAX))
//			{
//				if ((SDO_INDEX>=0) && (SDO_INDEX<INDY7_CORE_NUM_MAX))
//					SDO_DATA = (int32_t) indy7_zero_pos[SDO_INDEX];
//				SDO_STATUS=SDO_INDEX; //update status, reading successfully
//			}
//			else
//				SDO_STATUS=WR_STATUS_FAIL;
//
//			break;
//
//		case INDY7_CORE_CPOS0_ADDR:
//		case INDY7_CORE_CPOS1_ADDR:
//		case INDY7_CORE_CPOS2_ADDR:
//		case INDY7_CORE_CPOS3_ADDR:
//		case INDY7_CORE_CPOS4_ADDR:
//		case INDY7_CORE_CPOS5_ADDR:
//		case INDY7_CORE_CPOS6_ADDR:
//			core_idx=sdo_cmd-INDY7_CORE_CPOS0_ADDR;
//			if ((rcore_num>0) && (rcore_num<=INDY7_CORE_NUM_MAX))
//			{
//				SDO_DATA = (int32_t) indy7_zero_pos[core_idx];
//				SDO_STATUS=sdo_cmd; //update status, reading successfully
//			}
//			else
//				SDO_STATUS=WR_STATUS_FAIL;
//			break;
//		default:
//			break;
//
//	} //switch (sdo_cmd)
}


void sdo_eeprom_data_write_loop(uint8_t sdo_cmd)
{
//	int core_idx=0;
//	int snum_idx=0;
//	switch (sdo_cmd)
//	{
//		case INDY7_SNUM_LEN_ADDR:
//			wserial_len=(uint8_t) SDO_DATA;
//			if ((wserial_len>0) && (wserial_len<=INDY7_SERIAL_LEN_MAX))
//			{
//				eeprom_indy7_write_serial_number(w_indy7_serial_number, wserial_len); //write serial number data to eeprom
//
//				rserial_len=eeprom_indy7_read_serial_number(indy7_serial_number, INDY7_SERIAL_LEN); //read back serial number from eeprom, update
//
//				SDO_STATUS=sdo_cmd; //update status, reading successfully
//			}
//			else
//				SDO_STATUS=WR_STATUS_FAIL;
//			break;
//
//		case INDY7_SNUM_DATA_ADDR:
//			break;
//		case INDY7_SNUM_4B0_ADDR:
//		case INDY7_SNUM_4B1_ADDR:
//		case INDY7_SNUM_4B2_ADDR:
//		case INDY7_SNUM_4B3_ADDR:	//this is not used in current serial number format
//			snum_idx=sdo_cmd-INDY7_SNUM_4B0_ADDR;
//			memcpy(&w_indy7_serial_number[4*snum_idx], &SDO_DATA, 4);
//			SDO_STATUS=sdo_cmd; //update status, reading successfully
//			break;
//
//		case INDY7_CORE_NUM_ADDR:
//			wcore_num=(uint8_t) SDO_DATA;
////			if ((wcore_num>0) && (wcore_num<=INDY7_CORE_NUM_MAX))
//			{
//				eeprom_indy7_write_zero_pos(w_indy7_zero_pos, wcore_num); //write zero position data to eeprom
//
//				rcore_num=eeprom_indy7_read_zero_pos(indy7_zero_pos, INDY7_CORE_NUM_MAX); //read back zero position from eeprom, update
//
//				SDO_STATUS=sdo_cmd; //update status, reading successfully
//			}
////			else SDO_STATUS=WR_STATUS_FAIL;
//
//			break;
//
//		case INDY7_CORE_ZPOS_ADDR:
//			break;
//
//		case INDY7_CORE_CPOS0_ADDR:
//		case INDY7_CORE_CPOS1_ADDR:
//		case INDY7_CORE_CPOS2_ADDR:
//		case INDY7_CORE_CPOS3_ADDR:
//		case INDY7_CORE_CPOS4_ADDR:
//		case INDY7_CORE_CPOS5_ADDR:
//		case INDY7_CORE_CPOS6_ADDR:
//			core_idx=sdo_cmd-INDY7_CORE_CPOS0_ADDR;
//			w_indy7_zero_pos[core_idx]=(int32_t) SDO_DATA ;
//			SDO_STATUS=sdo_cmd; //update status, reading successfully
//			break;
//		default:
//			break;
//
//	} //switch (sdo_cmd)
}



