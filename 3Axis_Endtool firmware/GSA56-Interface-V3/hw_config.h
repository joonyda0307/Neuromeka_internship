
#ifndef _HW_CONFIG_H_
#define _HW_CONFIG_H_

#include "xmc_uart.h"
#include "xmc_gpio.h"
#include "xmc_usic.h"
#include <xmc_vadc.h>
#include <xmc_scu.h>


#ifndef pi
	#define pi	3.1415926
	#define pi2	6.2831853
#endif


typedef union _i32_2w{
	int32_t i32;
	uint16_t w[2];
}i32_2w_t;

#define sbi(val, bit)	val |=(1<<bit)
#define cbi(val, bit)	val &=~(1<<bit)


long hexdec(unsigned const char *hex);
unsigned long hex2int(char *a, unsigned int len);

#define U_G_LED		P5_9	//User green LED
#define U_R_LED		P5_8	//User red LED

#define LED1 U_G_LED
#define LED2 U_R_LED

void LED_Init(void);




void eMoDi_Button_Init(void);


void Delay(unsigned long n);
void delay_us(unsigned long us);
void delay_ms(unsigned long ms);


#endif
