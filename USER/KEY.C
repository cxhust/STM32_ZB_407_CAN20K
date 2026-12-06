
#include "main.h"	

/*不精确的延时 */
 void Delay(__IO u32 nCount)
{
  for(; nCount != 0; nCount--);
} 

/*	 配置按键用到的I/O口 */
void Key_Configuration(void)
{

	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_AHB1PeriphClockCmd( RCC_AHB1Periph_GPIOE, ENABLE);
	/********************按键输入***************************/
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 ;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN; 
	GPIO_Init(GPIOE, &GPIO_InitStructure);	
}

/* 检测是否有按键按下 */
u8 Key_Scan(GPIO_TypeDef* GPIOx,u16 GPIO_Pin)
{			
		/*检测是否有按键按下 */
   	if(GPIO_ReadInputDataBit(GPIOx,GPIO_Pin) == KEY_ON_CAN ) 
	  {	   
	 	 /*延时消抖*/
	  	Delay(50000);	
	   		if(GPIO_ReadInputDataBit(GPIOx,GPIO_Pin) == KEY_ON_CAN )  
					{	 
						/*等待按键释放 */
						while(GPIO_ReadInputDataBit(GPIOx,GPIO_Pin) == KEY_ON_CAN);   
			 			return 	KEY_ON_CAN;	 
					}
			else
			return KEY_OFF_CAN;
		}
	  else
		return KEY_OFF_CAN;
}

