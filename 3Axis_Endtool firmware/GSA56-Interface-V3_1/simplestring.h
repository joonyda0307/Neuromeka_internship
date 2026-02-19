
#include <DAVE.h>

#include "xmc_uart.h"
#include "xmc_gpio.h"



void xmc_usart0_init(unsigned long baud);
void xmc_usart0_ch1_init(unsigned long baud);
//uart1
void xmc_usart1_init(unsigned long baud);


void usart_tx(XMC_USIC_CH_t* USARTx, uint16_t  chr);
void print_USART(XMC_USIC_CH_t* USARTx, char* str);
void print_USB(char* str);


int usart_rx(XMC_USIC_CH_t* USARTx, uint8_t  *pt_rx);


#define print_msg(msg) print_USART(XMC_UART0_CH0, msg)
//#define print_msg(msg) print_USB(msg)



//---- cac ham xu li chuoi -------------------------------------
//reference: The C Programming Language, 2nd Edition, by Kernighan and Ritchie (K&R2)
//Exercise 3.04 on page 64
int strLen(char s[]);
int my_atoi(char s[]);
void my_reverse(char s[]);
int my_itoa(int n, char s[]);
int my_utoa(uint16_t n, char s[]);
int my_itoa_32(int32_t n, char s[]);
int my_utoa_32(uint32_t n, char s[]);
int my_itoe(int16_t n, char s[]);
int my_utoe(uint16_t n, char s[]);

int my_itoE(int16_t n, char s[]);
int my_utoE(uint16_t n, char s[]);
//-------------------------------------------------------------
