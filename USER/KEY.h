
#ifndef _KEY_H_
#define _KEY_H_

#define KEY_ON_CAN	  0
#define KEY_OFF_CAN 	1


void Key_Configuration(void);
u8 Key_Scan(GPIO_TypeDef* GPIOx,u16 GPIO_Pin);


#endif
