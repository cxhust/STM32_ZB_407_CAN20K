#ifndef _CAN_H_
#define _CAN_H_

#define CAN_BAUD_NUM    18		//可用配置波特率个数

extern unsigned char CAN1_data[8];
extern unsigned char can1_rec_flag;
void CAN1_Configuration(void);
void can1_tx(unsigned char Data1,unsigned char  Data2); 
void CAN1_WriteData(unsigned int ID);
void CAN_Baud_Process(unsigned int Baud,CAN_InitTypeDef *CAN_InitStructure);
#endif
