
#ifndef  _SCI_H_
#define  _SCI_H_

#define RS_485_RX_EN 	GPIO_ResetBits(GPIOB , GPIO_Pin_15)	//接收使能
#define RS_485_TX_EN 	GPIO_SetBits(GPIOB , GPIO_Pin_15) 	//发送使能
#define RS485_REC_BUFF_SIZE				100

#define RS485_END_FLAG1	'#'			//RS485一桢数据结束标志1 
#define RS485_END_FLAG2	'*'			//RS485一桢数据结束标志2 

//typedef signed     long    s32_t;
//typedef unsigned   long    u32_t;
//typedef unsigned   long    uint32_t;

extern unsigned char RS485_REC_Flag ;
extern unsigned char RS485_buff[RS485_REC_BUFF_SIZE] ;//用于接收数据
extern unsigned int RS485_rec_counter ;//用于RS485接收计数

void RS485_Send_Data(unsigned char *send_buff,unsigned int length);
static void RS485_Delay(unsigned   long  nCount);
void USART_Configuration(void);

#endif
