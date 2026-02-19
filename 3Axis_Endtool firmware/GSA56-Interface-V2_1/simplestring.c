#include "simplestring.h"

void xmc_usart0_init(unsigned long baud)
{
	  XMC_GPIO_CONFIG_t rx_config = {
	                                  .mode             = XMC_GPIO_MODE_INPUT_TRISTATE,
	                                  .output_level     = XMC_GPIO_OUTPUT_LEVEL_HIGH,
	                                  .output_strength  = XMC_GPIO_OUTPUT_STRENGTH_STRONG_SOFT_EDGE
	                                };


	  XMC_GPIO_CONFIG_t tx_config = {
	                                   .mode             = XMC_GPIO_MODE_OUTPUT_PUSH_PULL_ALT2,
	                                   .output_level     = XMC_GPIO_OUTPUT_LEVEL_HIGH,
	                                   .output_strength  = XMC_GPIO_OUTPUT_STRENGTH_STRONG_SOFT_EDGE
	                                 };

	  XMC_UART_CH_CONFIG_t uart_config = {
	                                        .baudrate       = baud,
	                                        .data_bits      = 8,
	                                        .frame_length   = 8,
	                                        .stop_bits      = 1,
	                                        .oversampling   = 16,
	                                        .parity_mode    = XMC_USIC_CH_PARITY_MODE_NONE
	                                      };



	  /*Initialize and configure UART0 on channel 0 */
	  XMC_UART_CH_Init(XMC_UART0_CH0, &uart_config);

	  /*Configure RX*/
	  XMC_GPIO_Init(P1_4, &rx_config);

	  /*Configure TX*/
	  XMC_GPIO_Init(P1_5, &tx_config);

	  /*Set input source path*/
	  XMC_USIC_CH_SetInputSource(XMC_UART0_CH0, XMC_USIC_CH_INPUT_DX0, 1U);

	  /*Configure transmit FIFO*/
	  XMC_USIC_CH_TXFIFO_Configure(XMC_UART0_CH0, 16U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 1U);

	  /*Configure receive FIFO*/
	  XMC_USIC_CH_RXFIFO_Configure(XMC_UART0_CH0, 0U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 15U);

	  /*Start UART */
	  XMC_UART_CH_Start(XMC_UART0_CH0);
}

void xmc_usart0_ch1_init(unsigned long baud)
{
	  XMC_GPIO_CONFIG_t rx_config = {
	                                  .mode             = XMC_GPIO_MODE_INPUT_TRISTATE,
	                                  .output_level     = XMC_GPIO_OUTPUT_LEVEL_HIGH,
	                                  .output_strength  = XMC_GPIO_OUTPUT_STRENGTH_STRONG_SOFT_EDGE
	                                };


	  XMC_GPIO_CONFIG_t tx_config = {
	                                   .mode             = XMC_GPIO_MODE_OUTPUT_PUSH_PULL_ALT2,
	                                   .output_level     = XMC_GPIO_OUTPUT_LEVEL_HIGH,
	                                   .output_strength  = XMC_GPIO_OUTPUT_STRENGTH_STRONG_SOFT_EDGE
	                                 };

	  XMC_UART_CH_CONFIG_t uart_config = {
	                                        .baudrate       = baud,
	                                        .data_bits      = 8,
	                                        .frame_length   = 8,
	                                        .stop_bits      = 1,
	                                        .oversampling   = 16,
	                                        .parity_mode    = XMC_USIC_CH_PARITY_MODE_NONE
//											.parity_mode    = XMC_USIC_CH_PARITY_MODE_EVEN
//											.parity_mode    = XMC_USIC_CH_PARITY_MODE_ODD

	                                      };



	  /*Initialize and configure UART1 on channel 0 */
	  XMC_UART_CH_Init(XMC_UART0_CH1, &uart_config);

	  /*Configure RX*/
	  XMC_GPIO_Init(P3_13, &rx_config);

	  /*Configure TX*/
	  XMC_GPIO_Init(P3_5, &tx_config);

	  /*Set input source path*/
	  XMC_USIC_CH_SetInputSource(XMC_UART0_CH1, XMC_USIC_CH_INPUT_DX0, 1U);

//	  XMC_USIC_CH_SetInputSource(XMC_UART0_CH1, XMC_USIC_CH_INPUT_DX1, 2U);

	  /*Configure transmit FIFO*/
	  XMC_USIC_CH_TXFIFO_Configure(XMC_UART0_CH1, 16U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 1U);

	  /*Configure receive FIFO*/
//	  XMC_USIC_CH_RXFIFO_Configure(XMC_UART0_CH1, 0U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 16U);
//	  XMC_USIC_CH_RXFIFO_Configure(XMC_UART0_CH1, 16U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 1U);

	  XMC_USIC_CH_RXFIFO_Configure(XMC_UART0_CH1, 2U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 1U);

	  /*Start UART */
	  XMC_UART_CH_Start(XMC_UART0_CH1);
}



void xmc_usart1_init(unsigned long baud)
{
	  XMC_GPIO_CONFIG_t rx_config = {
	                                  .mode             = XMC_GPIO_MODE_INPUT_TRISTATE,
	                                  .output_level     = XMC_GPIO_OUTPUT_LEVEL_HIGH,
	                                  .output_strength  = XMC_GPIO_OUTPUT_STRENGTH_STRONG_SOFT_EDGE
	                                };


	  XMC_GPIO_CONFIG_t tx_config = {
	                                   .mode             = XMC_GPIO_MODE_OUTPUT_PUSH_PULL_ALT2,
	                                   .output_level     = XMC_GPIO_OUTPUT_LEVEL_HIGH,
	                                   .output_strength  = XMC_GPIO_OUTPUT_STRENGTH_STRONG_SOFT_EDGE
	                                 };

	  XMC_UART_CH_CONFIG_t uart_config = {
	                                        .baudrate       = baud,
	                                        .data_bits      = 8,
	                                        .frame_length   = 8,
	                                        .stop_bits      = 1,
	                                        .oversampling   = 16,
	                                        .parity_mode    = XMC_USIC_CH_PARITY_MODE_NONE
//											.parity_mode    = XMC_USIC_CH_PARITY_MODE_EVEN
//											.parity_mode    = XMC_USIC_CH_PARITY_MODE_ODD

	                                      };



	  /*Initialize and configure UART1 on channel 0 */
	  XMC_UART_CH_Init(XMC_UART1_CH1, &uart_config);

	  /*Configure RX*/
	  XMC_GPIO_Init(P3_14, &rx_config);

	  /*Configure TX*/
	  XMC_GPIO_Init(P3_15, &tx_config);

	  /*Set input source path*/
	  XMC_USIC_CH_SetInputSource(XMC_UART1_CH1, XMC_USIC_CH_INPUT_DX0, 1U);

//	  XMC_USIC_CH_SetInputSource(XMC_UART1_CH1, XMC_USIC_CH_INPUT_DX1, 2U);

	  /*Configure transmit FIFO*/
	  XMC_USIC_CH_TXFIFO_Configure(XMC_UART1_CH1, 16U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 1U);

	  /*Configure receive FIFO*/
//	  XMC_USIC_CH_RXFIFO_Configure(XMC_UART1_CH1, 0U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 16U);
//	  XMC_USIC_CH_RXFIFO_Configure(XMC_UART1_CH1, 16U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 1U);

	  XMC_USIC_CH_RXFIFO_Configure(XMC_UART1_CH1, 2U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 1U);

	  /*Start UART */
	  XMC_UART_CH_Start(XMC_UART1_CH1);
}


void usart_tx(XMC_USIC_CH_t* USARTx, uint16_t  chr)
{
	//if (chr == '\n') usart_tx(USARTx, '\r');
	XMC_UART_CH_Transmit(USARTx, chr);
  //Wait for transmit buffer interrupt to fill it again with remaining data
   while((XMC_USIC_CH_TXFIFO_GetEvent(USARTx) & XMC_USIC_CH_TXFIFO_EVENT_STANDARD) == 0);
   XMC_USIC_CH_TXFIFO_ClearEvent(USARTx, XMC_USIC_CH_TXFIFO_EVENT_STANDARD);
}

void print_USART(XMC_USIC_CH_t* USARTx, char* str)
{
	 unsigned char i;
	 for (i=0; str[i]!=0; i++) usart_tx(USARTx, str[i]); //single data transmission
}

// The following function is commented out by Dr. C. H. Lee
//void print_USB(char* str)
//{
//	USBD_VCOM_SendData(str, strLen(str));
//}



int usart_rx(XMC_USIC_CH_t* USARTx, uint8_t  *pt_rx)
{
	uint32_t loc_status;
	uint32_t used_flags=((uint32_t)XMC_UART_CH_STATUS_FLAG_RECEIVE_INDICATION | (uint32_t)XMC_UART_CH_STATUS_FLAG_ALTERNATIVE_RECEIVE_INDICATION);
//	uint32_t used_flags=((uint32_t)XMC_UART_CH_STATUS_FLAG_RECEIVE_INDICATION );
//	uint32_t used_flags=((uint32_t)XMC_UART_CH_STATUS_FLAG_ALTERNATIVE_RECEIVE_INDICATION );

	loc_status = XMC_UART_CH_GetStatusFlag(USARTx);

  if (!(loc_status & used_flags))
  {
	return 0;
  }

  XMC_UART_CH_ClearStatusFlag(USARTx, used_flags);

  *pt_rx = (uint8_t)XMC_UART_CH_GetReceivedData(USARTx);

  return 1;

}



int strLen(char s[]){
	int i=0;
	while (s[i]!='\0') ++i;
	return i;
}

int my_atoi(char s[]){
	int i,n=0;
	for(i=0; s[i]>='0' && s[i]<='9'; i++)
		n=10*n+(s[i]-'0');
	return n;
}

void my_reverse(char s[]){
	int i,j;
	char c;
	for(i=0,j=strLen(s)-1;i<j; i++, j--){
		c=s[i];
		s[i]=s[j];
		s[j]=c;
	}
}

int my_itoa(int n, char s[]){ //integer to char
	int i=0, sign=1;
	if (n<0){ sign=-1; n=-n;};
	do{
		s[i++]=n%10+'0';
	} while((n/=10)>0);
	if (sign<0) s[i++]='-';
	s[i]='\0';
	my_reverse(s);
	return i;
}

int my_utoa(uint16_t n, char s[]){ //integer to char
	uint16_t i=0;
	do{
		s[i++]=n%10+'0';
	} while((n/=10)>0);
	s[i]='\0';
	my_reverse(s);
	return i;
}

int my_itoa_32(int32_t n, char s[]){ //integer to char
	int32_t i=0, sign=1;
	if (n<0){ sign=-1; n=-n;};
	do{
		s[i++]=n%10+'0';
	} while((n/=10)>0);
	if (sign<0) s[i++]='-';
	s[i]='\0';
	my_reverse(s);
	return i;
}

int my_utoa_32(uint32_t n, char s[]){ //integer to char
	uint32_t i=0;
	do{
		s[i++]=n%10+'0';
	} while((n/=10)>0);
	s[i]='\0';
	my_reverse(s);
	return i;
}

int my_itoe(int16_t n, char s[]){ //integer to hex char
	int i=0, sign=1, t;
	if (n<0){ sign=-1; n=-n;};
	do{
		t=n%16;
		if(t<10)
			s[i++]=t+'0';
		else
			s[i++]=(t-10)+'a';
	} while((n/=16)>0);
	if(i%2==1) s[i++]='0';
	if (sign<0) s[i++]='-';
	s[i]='\0';
	my_reverse(s);
	return i;
}

int my_utoe(uint16_t n, char s[]){ //integer to hex char
	int i=0, t;
	do{
		t=n%16;
		if(t<10)
			s[i++]=t+'0';
		else
			s[i++]=(t-10)+'a';
	} while((n/=16)>0);
	if(i%2==1) s[i++]='0';
	s[i]='\0';
	my_reverse(s);
	return i;
}

int my_itoE(int16_t n, char s[]){ //integer to hex char
	int i=0, sign=1, t;
	if (n<0){ sign=-1; n=-n;};
	do{
		t=n%16;
		if(t<10)
			s[i++]=t+'0';
		else
			s[i++]=(t-10)+'A';
	} while((n/=16)>0);
	if(i%2==1) s[i++]='0';
	if (sign<0) s[i++]='-';
	s[i]='\0';
	my_reverse(s);
	return i;
}

int my_utoE(uint16_t n, char s[]){ //integer to hex char
	int i=0, t;
	do{
		t=n%16;
		if(t<10)
			s[i++]=t+'0';
		else
			s[i++]=(t-10)+'A';
	} while((n/=16)>0);
	if(i%2==1) s[i++]='0';
	s[i]='\0';
	my_reverse(s);
	return i;
}

//-------------------------------------------------------------
