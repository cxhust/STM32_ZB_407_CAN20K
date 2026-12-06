#ifndef  _SCI1_H_
#define  _SCI1_H_


#define RS232_REC_BUFF_SIZE				100
#define RS232_END_FLAG1	'#'			//RS232一桢数据结束标志1 
#define RS232_END_FLAG2	'*'			//RS232一桢数据结束标志2 


extern  unsigned char RS232_REC_Flag ;
extern  unsigned char RS232_buff[RS232_REC_BUFF_SIZE] ;//用于接收数据
extern  unsigned int RS232_rec_counter ;//用于RS232接收计数

extern void RS232_Send_Data(unsigned char *send_buff,unsigned int length);
extern void USART1_Configuration(void);
extern void NVIC1_Configuration(void);
#endif
