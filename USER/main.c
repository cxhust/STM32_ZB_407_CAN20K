/**
  ******************************************************************************
  *  TCP server例程  
  * 实验平台:  STM32 F407 开发板  
  ******************************************************************************
  */
#include "stm32f4xx.h"
#include "./Bsp/led/bsp_led.h" 
#include "./Bsp/usart/bsp_debug_usart.h"
#include "./Bsp/systick/bsp_SysTick.h"
#include "./Bsp/key/bsp_key.h"
#include "lwip/tcp.h"
#include "netconf.h"
#include "LAN8742A.h"
#include "tcp_echoserver.h"

#include "sys_data.h"

//#include "math.h"
#include "nvic.h"
#include "key.h"
#include "can.h"

#include "tcp_modbus.h"
#include "prj.h"

#include "queue2.h"

#include "24c02.h"

#include "cc.h"

#include "led.h"

#include  "sci1.h"
#include  "modbus2.h"


SYS_data_def  SYS_data[16];


/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
KEY Key1,Key2;
extern __IO uint8_t EthLinkStatus;
__IO uint32_t LocalTime = 0; /* this variable is used to create a time reference incremented by 10ms */
/* Private function prototypes -----------------------------------------------*/
static void TIM3_Config(uint16_t period,uint16_t prescaler);
/* Private functions ---------------------------------------------------------*/
/**
  * @brief  主函数
  * @param  无
  * @retval 无
  */
	
	void   SYS_data_init(void)
	{
		int i;
		for(i=0;i<16;i++)
		 {
			 SYS_data[i].id=0x0;
			 SYS_data[i].lamp=0x0;
			 SYS_data[i].sensor[0]=0x00;
			 SYS_data[i].sensor[1]=0x00;
			 SYS_data[i].sensor[2]=0x00;
			 SYS_data[i].sensor[3]=0x00;
			 
		  }
	 }
	
	extern unsigned char lamp_state[64];//={0};//定义64位灯的状态 
	 
	void TCP_send_data_update(void)
	{
		char i;
		for(i=0;i<16;i++)
		   {
				 lamp_state[i*8]=SYS_data[i].id/256;
				 lamp_state[i*8+1]=SYS_data[i].id%256;
				 lamp_state[i*8+2]=SYS_data[i].lamp/256;
				 lamp_state[i*8+3]=SYS_data[i].lamp%256;
				 lamp_state[i*8+4]=SYS_data[i].sensor[0];
				 lamp_state[i*8+5]=SYS_data[i].sensor[1];
				 lamp_state[i*8+6]=SYS_data[i].sensor[2];
				 lamp_state[i*8+7]=SYS_data[i].sensor[3];
			  }
	 }
	/////////////////////////////////////////////////////////////////////////////////////
	extern void can1_tx3(unsigned char Data1,unsigned char  Data2,unsigned char  Data3); 
	//////////////////////////////////////////////////////////////////////////////////////
	#define TRUE      1
  #define FALSE     0	 
	char FLAG_ALL_ON=FALSE;
	char FLAG_ALL_OFF=FALSE;
	 
	 void lamp_control(void)
	 {
		 if(FLAG_ALL_ON==TRUE)
		 {
			FLAG_ALL_ON=FALSE;
       can1_tx3(0xff,0xaa,0xaa);			 
		  }
		  if(FLAG_ALL_OFF==TRUE)
		 {
			FLAG_ALL_OFF=FALSE;
      can1_tx3(0xff,0x55,0x55);			 
		  }
	  }
	///////////////////////////////////////// 
		 void modbus_back(Queue *q,uchar lamp_sw[]);
		 void can_queue_init(void);
		 //void can_echo(uchar sw[]);

		 void run_led(void)
		 	{
		 	 static int cnt=0;
			 cnt++;
			 if(cnt>20000)
			 	{cnt=0;}
			 if(cnt<10000)
			 	{LED1_ON;}
			 else
			 	{LED1_OFF;}
		 	 }
/////////////////////////////////////////////////
//		 #ifndef APP_DATA_DEFINE
//	
//			 typedef struct{
//				 uchar group_id;
//				 uchar sw_update_flag;
//				 uchar sw[6];

//				 uint sys_hour;
//				 uint sys_min;
//				 uint sys_sec;
//				 
//				 	}APP_DATA;

//			#define APP_DATA_DEFINE
//			
//			#endif

			APP_DATA app_data;
			
		void app_data_init(APP_DATA *p,uchar id)
			{
			 p->group_id=id;
			 p->sw_update_flag=FALSE;
			}
		/////////////////////////////////////////////////
void RS485_Send_Data(unsigned char *send_buff,unsigned int length);
		void _485_key_test(void)
			{
			 uchar buff[8];
			 int i;
			 for(i=0;i<8;i++)
			 	{buff[i]=0xf0;}
			 RS485_Send_Data(buff,8);
			 
			 }
			
//////////////////////////////////////////////////////////////////////
//??EEPROM
void I2C_Test(void)
{	
	//unsigned char WriteBuffer[]={" 24C02 TEST OK ---???????????"};
	//unsigned char ReadBuffer[sizeof(WriteBuffer)];
	
	unsigned char WriteBuffer[200];//={" 24C02 TEST OK ---???????????"};
	unsigned char ReadBuffer[200];
	int i;
	//init data
	for(i=0;i<200;i++)
	  {
			WriteBuffer[i]=i;
		 }
	
	//printf(" I2C ??????24C02??\n\r");
	//printf("???24C02..... \r\n");
	I2C_Write(I2C1,ADDR_24LC02,0,WriteBuffer,sizeof(WriteBuffer));	//?EEPROM???
	//printf("24C02???..... \r\n");
	//printf("???24C02..... \r\n");
	I2C_Read(I2C1,ADDR_24LC02,0,ReadBuffer,sizeof(WriteBuffer));	//?EEPROM???
	//printf("?24C02??????:");	//??????
	//printf("%s",ReadBuffer);	//???????  
  
}


#define  EE_DATA_N    120
void para_read(APP_DATA *p)
{
  unsigned char ReadBuffer[EE_DATA_N];
  uint i;
  I2C_Read(I2C1,ADDR_24LC02,0,ReadBuffer,sizeof(ReadBuffer));	//?EEPROM???
  if((ReadBuffer[118]==0xaa)&&(ReadBuffer[119]==0x55))
  	{
  	 p->work_mode=((uint)ReadBuffer[100]<<8)+((uint)ReadBuffer[101]);
	 p->delay=((uint)ReadBuffer[102]<<8)+((uint)ReadBuffer[103]);
	 p->group_id=ReadBuffer[104];
	 p->group_set=((uint)ReadBuffer[105]<<8)+((uint)ReadBuffer[106]);
	 ////////////////////////////////////////
	 for(i=0;i<10;i++)
	 	{
	 	 p->tb[i].en=((uint)ReadBuffer[i*10+0]<<8)+((uint)ReadBuffer[i*10+1]);
		 p->tb[i].on_h=((uint)ReadBuffer[i*10+2]<<8)+((uint)ReadBuffer[i*10+3]);
		 p->tb[i].on_m=((uint)ReadBuffer[i*10+4]<<8)+((uint)ReadBuffer[i*10+5]);
		 p->tb[i].off_h=((uint)ReadBuffer[i*10+6]<<8)+((uint)ReadBuffer[i*10+7]);
		 p->tb[i].off_m=((uint)ReadBuffer[i*10+8]<<8)+((uint)ReadBuffer[i*10+9]);
	 	 }
	 __nop();
  	 }
 }

void para_save(APP_DATA *p)
{
    u8_t wbuff[2];
	  p->work_mode=0x1234;
 	  wbuff[0]=p->work_mode/256;
    wbuff[1]=p->work_mode%256;
	//I2C_Write(I2C1,ADDR_24LC02,0,WriteBuffer,sizeof(WriteBuffer));	//?EEPROM???
	I2C_Write(I2C1,ADDR_24LC02,100,wbuff,sizeof(wbuff));	//?EEPROM???
	__nop();
	wbuff[0]=0xaa;
	wbuff[1]=0x55;
	I2C_Write(I2C1,ADDR_24LC02,118,wbuff,sizeof(wbuff));	//?EEPROM???
	__nop();
 }

void para_save_work_mode(APP_DATA *p)
{
    u8_t wbuff[2];
	  //p->work_mode=0x1234;
 	wbuff[0]=p->work_mode/256;
    wbuff[1]=p->work_mode%256;
	//I2C_Write(I2C1,ADDR_24LC02,0,WriteBuffer,sizeof(WriteBuffer));	//?EEPROM???
	I2C_Write(I2C1,ADDR_24LC02,100,wbuff,sizeof(wbuff));	//?EEPROM???
	__nop();
	wbuff[0]=0xaa;
	wbuff[1]=0x55;
	I2C_Write(I2C1,ADDR_24LC02,118,wbuff,sizeof(wbuff));	//?EEPROM???
	__nop();
 }

void para_save_delay(APP_DATA *p)
{
    u8_t wbuff[2];
	//  p->work_mode=0x1234;
 	wbuff[0]=p->delay/256;
    wbuff[1]=p->delay%256;
	//I2C_Write(I2C1,ADDR_24LC02,0,WriteBuffer,sizeof(WriteBuffer));	//?EEPROM???
	I2C_Write(I2C1,ADDR_24LC02,102,wbuff,sizeof(wbuff));	//?EEPROM???
	__nop();
	wbuff[0]=0xaa;
	wbuff[1]=0x55;
	I2C_Write(I2C1,ADDR_24LC02,118,wbuff,sizeof(wbuff));	//?EEPROM???
	__nop();
 }


void para_save_group_id(APP_DATA *p)
{
    u8_t wbuff[2];
	  //p->work_mode=0x1234;
 	wbuff[0]=p->group_id;
    //wbuff[1]=p->work_mode%256;
	//I2C_Write(I2C1,ADDR_24LC02,0,WriteBuffer,sizeof(WriteBuffer));	//?EEPROM???
	I2C_Write(I2C1,ADDR_24LC02,104,wbuff,1);	//?EEPROM???
	__nop();
	wbuff[0]=0xaa;
	wbuff[1]=0x55;
	I2C_Write(I2C1,ADDR_24LC02,118,wbuff,sizeof(wbuff));	//?EEPROM???
	__nop();
 }

int para_save_onoff_time(APP_DATA *p,uint n)
{
 u8_t wbuff[2];
 u8_t tbuff[10];
 if((n<10)&&(n>=0))
 	{
 	 tbuff[0]=p->tb[n].en/256;
	 tbuff[1]=p->tb[n].en%256;
	 tbuff[2]=p->tb[n].on_h/256;
	 tbuff[3]=p->tb[n].on_h%256;
	 tbuff[4]=p->tb[n].on_m/256;
	 tbuff[5]=p->tb[n].on_m%256;
	 tbuff[6]=p->tb[n].off_h/256;
	 tbuff[7]=p->tb[n].off_h%256;
	 tbuff[8]=p->tb[n].off_m/256;
	 tbuff[9]=p->tb[n].off_m%256;

	 I2C_Write(I2C1,ADDR_24LC02,n*10,tbuff,10);	//?EEPROM???

	wbuff[0]=0xaa;
	wbuff[1]=0x55;
	I2C_Write(I2C1,ADDR_24LC02,118,wbuff,sizeof(wbuff));	//?EEPROM???
	__nop();
	return 0;
 	 }
    return -1; 
 }

void para_save_group_set(APP_DATA *p)
{
    u8_t wbuff[2];
	//  p->work_mode=0x1234;
 	wbuff[0]=p->group_set/256;
    wbuff[1]=p->group_set%256;
	//I2C_Write(I2C1,ADDR_24LC02,0,WriteBuffer,sizeof(WriteBuffer));	//?EEPROM???
	I2C_Write(I2C1,ADDR_24LC02,105,wbuff,sizeof(wbuff));	//?EEPROM???
	__nop();
	wbuff[0]=0xaa;
	wbuff[1]=0x55;
	I2C_Write(I2C1,ADDR_24LC02,118,wbuff,sizeof(wbuff));	//?EEPROM???
	__nop();
 }



///////////////////////////////////////////////////////////////////////////
extern void can1_tx8(unsigned char cmd,unsigned char  id,unsigned char sw[]);

void sw_update(APP_DATA *p)
{
 if(p->sw_update_flag==TRUE)
 	{
 	 p->sw_update_flag=FALSE;
	 can1_tx8(0xfe,app_data.group_id,app_data.sw);
 	 }
}
			

extern void RTC_Config(void);
extern 	void RTC_TimeShow(void);
extern void sys_time_update(APP_DATA *p);


extern void can_echo(APP_DATA *p);

void SENSE_MODE_lamp_off_control(APP_DATA *p)//1s
{
  int i;
  for(i=0;i<6;i++)
  	{
  	 if(p->off_sec_cnt[i]<2000)
  	 	{p->off_sec_cnt[i]++;}
  	 }
 if(p->group_set==GROUP_1)
 	{
 	 if(p->off_sec_cnt[0]>(p->delay*60))
 	 	{
 	 	 //close 6 lamp
 	 	 p->off_sec_cnt[0]=0;
         //////////////////////////////
         for(i=0;i<6;i++)
			 {
				 //sw[i]=0x05;
				 p->sw[i]=0x00;
			  }
		  p->sw_update_flag=TRUE;
		 ///////////////////////////////
		 __nop();
 	 	 }
 	}
  else//其他分组情况
  	{
  	 for(i=0;i<6;i++)
  	 	{
  	 	 if(p->off_sec_cnt[i]>(p->delay*60))
  	 	 	{
  	 	 	 p->off_sec_cnt[i]=0;
			 p->sw[i]=0x00;
			 p->sw_update_flag=TRUE;
  	 	 	 }
  	 	 }
	 __nop();
  	 }
 
 }


void lamp_sw_on(void)//6 sw
{
 int i;
 for(i=0;i<6;i++)
 	{
 	 app_data.sw[i]=0xaa;
 	 }
 app_data.sw_update_flag=TRUE;
 
 }
void lamp_sw_off(void)//6 sw
{
	int i;
	 for(i=0;i<6;i++)
		{
		 app_data.sw[i]=0x0;
		 }
	 app_data.sw_update_flag=TRUE;

 }

void TIMER_MODE_lamp_off_control(APP_DATA *p)//1s
{
  uint flag;
  uint t_now;
  uint t_on;
  uint t_off;

  static uint cnt;
  int i;
  
  cnt++;
 //begin simulate data set
 /*
 flag=TRUE;
 
 if(cnt%2==0)
   {t_now=200;}
   else
   	{t_now=50;}
 
 t_on=300;
 t_off=100;
*/
 //end simulat data set

 for(i=0;i<10;i++)
 	{
     //data
     __nop();
	 flag=p->tb[i].en;
	 t_now=p->sec_cnt;
	 t_on=p->tb[i].on_h*3600+p->tb[i].on_m*60;
	 t_off=p->tb[i].off_h*3600+p->tb[i].off_m*60;
	 __nop();
	 // model
 
  if(flag==TRUE)
  	{
  	 if(t_on<t_off)//开关灯时间设置情况
  	 	{
  	 	 //开灯
  	 	 if((t_now>t_on)&&(t_now<t_off)&&(p->sw[0]<20))
  	 	 	{
  	 	 	 lamp_sw_on();
             __nop();
		     }
  	 	 //关灯
  	 	 if(((t_now<t_on)||(t_now>t_off))&&(p->sw[0]>20))
  	 	 	{
  	 	 	 lamp_sw_off();
			 __nop();
  	 	 	 }
  	 	 }
	 if(t_on>t_off)
	 	{
	     //开灯
  	 	 if(((t_now>t_on)||(t_now<t_off))&&(p->sw[0]<20))
  	 	 	{
  	 	 	 lamp_sw_on();
             __nop();
		     }
  	 	 //关灯
  	 	 if(((t_now<t_on)&&(t_now>t_off))&&(p->sw[0]>20))
  	 	 	{
  	 	 	 lamp_sw_off();
			 __nop();
  	 	 	 }
	 	 }
  	 }
 	}
   __nop();
  
 }


void net_reg_update(APP_DATA *p,u16_t reg[])//1s  cycle
{
 uchar buf[6];
 u16_t temp;
 int i;
 
 /*
 buf[0]=0xaa;
 buf[1]=0;
 buf[2]=0xaa;
 buf[3]=0;
 buf[4]=0xaa;
 buf[5]=0;
 */
 //数据关联
 for(i=0;i<6;i++)
 	{
 	 buf[i]=p->sw[i];
 	 }
 
 temp=0;
 //运算模型
 for(i=0;i<6;i++)
 	{
 	 if(buf[i]>20)
 	 	{temp|=(1<<i);
	    }
     else
     	{
     	 temp&=~(1<<i);
     	 }
	 
 	 }
 //数据输出
 reg[p->group_id]=temp;
 
 __nop();
 
 }

void net_control(APP_DATA *p,u16_t reg[])
{
 u16_t temp=0x0f;
 uchar buf[6];
 int i;
 int j;
 //model

 for(j=0;j<16;j++)
 	{
 	  temp=reg[100+j];
	  
		 for(i=0;i<6;i++)
		 	{
		 	 if(((temp&((u16_t)1<<i))==((u16_t)1<<i)))
		 	 	{
		 	 	buf[i]=0xaa;
		 	 	 }
			 else
			 	{buf[i]=0x00;}
		 	 }

     //can1_tx8(0xfe,app_data.group_id,app_data.sw);

	 //跟新sw[]开关的状态
	 if(j==p->group_id)
	 	{
	 	for(i=0;i<6;i++)
	 		{
	 		 p->sw[i]=buf[i];
	 		 }
	 	 }
	 if(p->group_id==0)
	 	{
          can1_tx8(0xfe,j,buf);
	 	}
     }
 
// for(i=0;i<6;i++)
// 	{
// 	 p->sw[i]=buf[i];
// 	 }
// p->sw_update_flag=TRUE;
// 
 __nop();

 }

//状态机设计
//
 
#define ID1 (*(unsigned long *)0x1FFF7A10)
#define ID2 (*(unsigned long *)0x1FFF7A14)
#define ID3 (*(unsigned long *)0x1FFF7A18)
////////////////////////////////////////////////////	
//#define MCU_ID1   0x00460026
//#define MCU_ID2   0x53335015
//#define MCU_ID3   0x20353730

#define MCU_ID1   0x0047001f
#define MCU_ID2   0x53335015
#define MCU_ID3   0x20353730
//////////////////////////////////////////////////////
void  mcu_id_read(void)
{
	uint32_t *id = (uint32_t *)0x1FFF7a10;
	uint32_t  mcu_id1,mcu_id2,mcu_id3;
	int i;
	mcu_id1=ID1;
	mcu_id2=ID2;
	mcu_id3=ID3;
	
	printf("ID1=%08x\r\n",mcu_id1);
	printf("ID2=%08x\r\n",mcu_id2);
	printf("ID3=%08x\r\n",mcu_id3);
	
	if((mcu_id1!=MCU_ID1)||(MCU_ID2!=mcu_id2)||(MCU_ID3!=mcu_id3))
	{
		printf("The MCU ID is not match 脉澳特 ID 出厂设置，系统闭锁\r\n");
		while(1)
		{
		   if(app_data.flag_1s==TRUE)
			{
			  app_data.flag_1s=FALSE;
			  printf("The MCU ID is not match 脉澳特 ID 出厂设置，系统闭锁\r\n");
			}
		}
	 }
	else
	{
	  printf("The MCU ID is match 脉澳特 ID 出厂设置，系统解锁\r\n");	 
	 }
//	int i;
//   for(i=0;i<3;i++)
//	 {
//        //printf("%x \r\n", *（uint8_t *）(id+i));
//		  printf("%04x \r\n",*(uint8_t *)(id+i));
//   }
 }

 extern RTC_TimeTypeDef  RTC_TimeStructure;
void run_monitor_3s(APP_DATA *p)
{
	 static int cnt=0,cnt1=0;
	 char aShowTime[50];
	 int i;
	 cnt++;
	
	 //cnt1++;
	 if(cnt>3)
	 {
		 cnt=0;
		 cnt1++;
		 printf("----------------------------------------\r\n");
		 printf("脉澳特智能照明运行后台监视数据 2023 v2.1\r\n");
		 sprintf(aShowTime,"%0.2d:%0.2d:%0.2d",RTC_TimeStructure.RTC_Hours, 
	                                           RTC_TimeStructure.RTC_Minutes, 
	                                           RTC_TimeStructure.RTC_Seconds);
		 printf("系统主控ID与脉澳特ID出厂设置匹配，系统解锁运行状态\r\n");	 
		 printf("----------------------------------------\r\n");
		//		 
		//  #define  HAND_MODE    0
		//  #define  REMOTE_MODE  1 
		//  #define  TIMER_MODE   2 
		//  #define  SENSE_MODE   3
		 printf("0.系统时钟为:%s\r\n",aShowTime);
		 switch(p->work_mode)
		 {
			 case HAND_MODE:
				      printf("1.当前为手动控制模式\r\n"); 
			        break;
			 case SENSE_MODE:
				      printf("1.当前为感应控制模式\r\n");
			        break;
			  case TIMER_MODE:
				      printf("1.当前为定时控制模式\r\n"); 
			        break;
			 case   REMOTE_MODE:
				      printf("1.当前为远程控制模式\r\n");
			        break;
			 default:
				      printf("1.当前控制模式设置异常，请重新设置！！！\r\n"); 
              break;				 
		  }
		 	  
			switch(p->group_set)
			{
				case GROUP_1:
					        printf("2.控制箱号:%04d    箱内组号：1组\r\n",p->group_id);
					         break;
			  case GROUP_2:
					        printf("2.控制箱号:%04d    箱内组号：2组\r\n",p->group_id);
					         break;
			  case GROUP_3:
					        printf("2.控制箱号:%04d    箱内组号：3组\r\n",p->group_id);
					         break;
			  case GROUP_6:
					        printf("2.控制箱号:%04d    箱内组号：6组\r\n",p->group_id);
					         break;
				default:
					       printf("2.控制箱号:%04d    箱内组号设置异常！请重新设置",p->group_id);
					       break;
			 }
		//	printf("2.控制箱号:%04d    箱内组号：%04d组\r\n",p->group_id,p->group_set);
			
			printf("3.控制开关状态\r\n");
			for(i=0;i<6;i++)
			{
				 if(p->sw[i]==0x00)
				 {
					  printf("     %02d号开关关断\r\n",i+1);
				  }
				 else
				 {
					  printf("     %02d号开关接通\r\n",i+1);
				  }
			 }
			
			printf("4.定时开关灯参数设置\r\n");
   
      for(i=0;i<10;i++)
       {
				  if(p->tb[i].en==0)
					{
						printf("   第%d组设置关闭，开灯时间%02d:%02d，关灯时间%02d:%02d\r\n",i+1,p->tb[i].on_h,p->tb[i].on_m,p->tb[i].off_h,p->tb[i].off_m);
					 }
					else
					{
						printf("   第%d组设置使能，开灯时间%02d:%02d，关灯时间%02d:%02d\r\n",i+1,p->tb[i].on_h,p->tb[i].on_m,p->tb[i].off_h,p->tb[i].off_m);
					 }
			  }			 
			 
			printf("5.延时关灯时间%02d分钟\r\n",p->delay);
			printf("6.等待感应头X组XX号感应有效......\r\n");
			//printf("3.")
	                                          //*/
//		 if(p->work_mode==SENSE_MODE)
//		 {
//			 printf("1.当前为感应控制模式\r\n");
//		   100
//		 }
//		 else if(p->work_mode==TIMER_MODE)
//		 {
//			 printf("1.当前为定时控制模式\r\n"); 
//		  }
//		 else if(p->work_mode==REMOTE_MODE)
//		 {
//			 printf("1.当前为远程控制模式\r\n"); 
//		  } 
//		 else
//		 {
//			 printf("1.当前为手动控制模式\r\n"); 
//		  }
		 printf("\r\n");
	  }
 }
//////////////////////////////////////////////////////////////
  typedef union
 {
	 uint32_t  mcu_id[3];
	 uint8_t   byte[12];
  }XBYTE;
 
	
 XBYTE  xxb;
	
	
	#define  MCU_ID_EEADDR   150
	
  void ee_mcu_id_read(XBYTE *p)
	{
		I2C_Read(I2C1,ADDR_24LC02, MCU_ID_EEADDR,&(p->byte[0]),12);	//?EEPROM???
	}
 	void ee_mcu_id_write(XBYTE *p)
	{
		I2C_Write(I2C1,ADDR_24LC02,MCU_ID_EEADDR,&(p->byte[0]),12);	//?EEPROM???
	 }		
	
	 void ee_mcu_id_wrtest(XBYTE *p)
	 {
		 __nop();
		 ee_mcu_id_read(p);
		 __nop();
		 ee_mcu_id_write(p);
		 __nop();
		  ee_mcu_id_read(p);
		 __nop();
	  }

////////////////////////////////////////////////////////////////////////////////////		

 
//////////////////////////////////////////////////////////////
 
#define ID1 (*(unsigned long *)0x1FFF7A10)
#define ID2 (*(unsigned long *)0x1FFF7A14)
#define ID3 (*(unsigned long *)0x1FFF7A18)
	
 
unsigned char  lock_test(void)
 {
	  //read id  from  eeprom
	   uint32_t  mcu_id1,mcu_id2,mcu_id3;
	   //read mcu id 
   	 mcu_id1=ID1;
     mcu_id2=ID2;
	   mcu_id3=ID3;
	   //read id  from  eeprom
	   ee_mcu_id_read(&xxb); 	 
	  //compare
	   if((mcu_id1==xxb.mcu_id[0])&&(mcu_id2==xxb.mcu_id[1])&&(mcu_id3==xxb.mcu_id[2]))
		 {
			 return(TRUE);
		  }
		 else
		 {
			 return(FALSE);
		  }
  }
 
unsigned char unlock(void)
{
	 //write id to eeprom
	   uint32_t  mcu_id1,mcu_id2,mcu_id3;
	   //read mcu id 
   	 mcu_id1=ID1;
     mcu_id2=ID2;
	   mcu_id3=ID3;
	
	   xxb.mcu_id[0]=mcu_id1;
		 xxb.mcu_id[1]=mcu_id2;
     xxb.mcu_id[2]=mcu_id3;							 
							 
		 ee_mcu_id_write(&xxb);
	
	   if(lock_test()==TRUE)
		 {
			  printf("This Soft activate sucess!\r\n");
			  return TRUE;
		  }
		 else
		 {
			  printf("This Soft activate NOT sucess!\r\n");
			  return FALSE;
		  }
	
	 //read id from eeprom
	  //if(lock_test==TRUE)
    //      return(TRUE)
    //    //else
    //       return (FALSE)			
 }

 void mcu_id_wr_test(void)
 {
	    while(1)
			{
	     lock_test();
	     unlock();
	     __nop();
			}
	 
  }
//		xxb.mcu_id[0]=mcu_id1;
//							xxb.mcu_id[1]=mcu_id2;
//              xxb.mcu_id[2]=mcu_id3;							 
//							 
//							ee_mcu_id_write(&xxb);
//	
//	    mcu_id1=ID1;
//    	mcu_id2=ID2;
//	    mcu_id3=ID3;
	
//	if((mcu_id1==xxb.mcu_id[0])&&(mcu_id2==xxb.mcu_id[1])&&(mcu_id3==xxb.mcu_id[2]))
	#define SOFT_PROTECT_TIME    3600    //1 hour
//	void  soft_protect(void)//
//	{
//		 static uint16_t   cnt=0;
//     cnt++;
//     if(cnt>=SOFT_PROTECT_TIME)
//		 {
//			 cnt=0;
//       printf("Soft protect Test.......\r\n");			 
//			 if(lock_test()==TRUE)
//			 {
//				  printf("This SoftWare has been activated!");
//			  }
//			 else
//			 {
//				  printf("This SoftWare has NOT  been activated!");
//				  while(1)
//					{;}//lock
//			  }
//		  }			 
//	 }
/////////////////////////////////////////////////
//		 #ifndef APP_DATA_DEFINE
//	
//			 typedef struct{
//				 uchar group_id;
//				 uchar sw_update_flag;
//				 uchar sw[6];

//				 uint sys_hour;
//				 uint sys_min;
//				 uint sys_sec;
//				 
//				 	}APP_DATA;

//			#define APP_DATA_DEFINE
//			
//			#endif	
//	typedef struct{

//  uint16_t  reg[N_REG_MODBUS];
//  unsigned char get_buf[N_GETBUF];
//  unsigned char now_cnt_get;
//	unsigned  char tx_buf[N_TX_BUF];
//	unsigned char tx_buff_len;
//	unsigned char echo_flag;
//  unsigned char modbus_flag;
// }MODBUS_DATA; 



//  typedef struct{
//     uint en;
//	 uint on_h;
//	 uint on_m;
//	 uint off_h;
//	 uint off_m;
//  	}TIME_TABLE;
//	
//	 typedef struct{
//		 uchar group_id;
//		 uchar sw_update_flag;
//		 uchar sw[6];
//		 uchar flag_1s;
//		 uint sec_cnt;
//		 uint off_sec_cnt[6];
//		 
//		    uint sys_hour;
//			uint sys_min;
//			uint sys_sec;
//			uint work_mode;
//		    uint delay;
//			uint group_set;
//			TIME_TABLE  tb[10];

//			}APP_DATA;

void modbus_echo_p(MODBUS_DATA *p_m_data,APP_DATA *p_app_data)
{
	 int i;
	 p_m_data->reg[0]=p_app_data->group_id;
	 p_m_data->reg[1]=p_app_data->sys_hour;
	 p_m_data->reg[2]=p_app_data->sys_min;
	 p_m_data->reg[3]=p_app_data->sys_sec;
	 p_m_data->reg[4]=p_app_data->group_set;
	 p_m_data->reg[5]=p_app_data->work_mode;
	 p_m_data->reg[6]=p_app_data->delay;
	 for(i=0;i<10;i++)
	 {
		  p_m_data->reg[7+5*i+0]=p_app_data->tb->en;
		  p_m_data->reg[7+5*i+1]=p_app_data->tb->on_h;
		  p_m_data->reg[7+5*i+2]=p_app_data->tb->on_m;
		  p_m_data->reg[7+5*i+3]=p_app_data->tb->off_h;
		  p_m_data->reg[7+5*i+4]=p_app_data->tb->off_m;
	  }
	 for(i=0;i<6;i++)
		{
			p_m_data->reg[57+i]=p_app_data->sw[i];
		 }
	 
 }
	 
int main(void)
{
	uint8_t flag=0;
	uint8_t lamp_sw[40];
	int cnt=0;
	/* 初始化LED */
	LED_GPIO_Config();
	
	Key1_GPIO_Config();
	Key2_GPIO_Config();
	KeyCreate(&Key1,GetPinStateOfKey1);
	KeyCreate(&Key2,GetPinStateOfKey2);
	
	/* 初始化调试串口，一般为串口1 */
	Debug_USART_Config();
	
	/* 初始化系统滴答定时器 */	
	SysTick_Init();
	
	TIM3_Config(999,899);//10ms定时器
	printf("LAN8720A Ethernet Demo\n");

//	/* Configure ethernet (GPIOs, clocks, MAC, DMA) */
//  ETH_BSP_Config();	
//  printf("LAN8720A BSP INIT AND COMFIGURE SUCCESS\n");
//	
//  /* Initilaize the LwIP stack */
//  LwIP_Init();	
//  
//  printf("    KEY1: 启动TCP连接\n");
//  printf("    KEY2: 断开TCP连接\n");
//  
//  //IP地址和端口可在netconf.h文件修改，或者使用DHCP服务自动获取IP(需要路由器支持)
//  printf("本地IP和端口: %d.%d.%d.%d:%d\n",IP_ADDR0,IP_ADDR1,IP_ADDR2,IP_ADDR3,LOCAL_SERVER_PORT);
	///////////////////////////////////////////////////////////////////////////////
	NVIC_Configuration();
	CAN1_Configuration();	
	LED_GPIO_Config();
	Key_Configuration();
	///////////////////////////////////////////////////////////////////////////////
	
  SYS_data_init();
	
	reg_data_init(lamp_reg);
	
	main_uart_485();//测试485通讯功能
	
	buff485_frame_init();
	
	can_queue_init();	
	
	app_data_init(&app_data, 0);
	
	I2C_Configuration();
	//I2C_Test();
	//para_save(&app_data);
	para_read(&app_data);
	
	RTC_Config();
	
	
	//mcu_id_read();
	
USART1_Configuration();
NVIC1_Configuration();
modbus_data_init(&modbus_data);

  //mcu_id_wr_test();//代码单元测试


	while(1)
	{
	    //run_led();
		LED1_FLASH;
			//RS232_REC_Flag = 1;
//		if(RS232_REC_Flag==1)//软件激活
//		{
//			 RS232_REC_Flag=0;
//			 unlock();		
//		 }
		//----------------------------------------------------------
		//modbus part
		//----------------------------------------------------------
		cnt=modbus_data.now_cnt_get;
		Delay_ms(100);//delay 10ms  帧间隔判断
		if((cnt==modbus_data.now_cnt_get)&&(cnt>0))//modbus get data handle
		{	
			modbus_echo_p(&modbus_data,&app_data);
			modbus_echo(&modbus_data,0x01);		
			modbus_echo_485(&modbus_data);
			//modbus_echo_p(&modbus_data,&sys_data);
//			modbus_data.now_cnt_get=0;		
      modbus_data.now_cnt_get=0;
      __nop();			
		 }
		/////////////////////////////////////////////////////////////
		

		if(app_data.flag_1s==TRUE)
			{
			app_data.flag_1s=FALSE;
			 
      //soft_protect();//软件激活状态监测
				
			if(modbus_data.modbus_flag==FALSE)
			   {run_monitor_3s(&app_data);}
				
			LED1_FLASH;
			
			if(app_data.work_mode==SENSE_MODE)
				{
                   SENSE_MODE_lamp_off_control(&app_data);//感应模式下 定时关灯
                   __nop();
				}
			if(app_data.work_mode==TIMER_MODE)
				{
			     TIMER_MODE_lamp_off_control(&app_data);
				}

			if(app_data.work_mode==REMOTE_MODE)
				{
				 net_control(&app_data, lamp_reg);
				 __nop();
				 }
			net_reg_update(&app_data, lamp_reg);
			
			 }
		
		
		//RTC_TimeShow();
		
		sys_time_update(&app_data);
		
		lamp_all_diyong();
		lamp_control();
		rs485_echo();
		
		//modbus_back(&_485_queque,lamp_sw);
		//can_echo(lamp_sw);

		modbus_back(&_485_queque,app_data.sw);
		can_echo(&app_data);
		sw_update(&app_data);
		
		//can1_tx(0x11,0xaa); 
		
	  TCP_send_data_update()	;
		
 //////////////////////////////////////////////////////////////
	if( Key_Scan(GPIOE,GPIO_Pin_4) == KEY_ON_CAN  )	 //判断KEY1是否按下
	{			
        // can1_tx(0x11,0xaa); 
		can1_tx3(0xf0,0xf0,app_data.group_id);
		_485_key_test();
		//LED1_OFF;	LED2_OFF;	LED3_OFF;
	} 
	
	if( Key_Scan(GPIOE,GPIO_Pin_3) == KEY_ON_CAN ) //判断KEY2是否按下
	{			
        //can1_tx(0x22,0xbb); 
		//can1_tx3(0xff,0x55,0x55);
		//LED1_OFF;	LED2_OFF;	LED3_OFF;
		can1_tx3(0xf0,0xf0,app_data.group_id);
		_485_key_test();
	} 
	
	if( Key_Scan(GPIOE,GPIO_Pin_2) == KEY_ON_CAN  )	 //判断KEY3是否按下
	{			
        //can1_tx(0x33,0xcc); 
		//LED1_OFF;	LED2_OFF;	LED3_OFF;
		can1_tx3(0xf0,0xf0,app_data.group_id);
		_485_key_test();
	}     
	/////////////////////////////////////////////////////////////////////////////////////
		
		
		Key_RefreshState(&Key1);//刷新按键状态
		Key_RefreshState(&Key2);//刷新按键状态
    
		
//		if((Key_AccessTimes(&Key1,KEY_ACCESS_READ)!=0)&&(flag==0))//按键被按下过
//		{
//			LED2_ON;
//			if (EthLinkStatus == 0)
//			{
//				/*create tcp server */ 
//        tcp_echoserver_init();
//				flag=1;
//			}
//			Key_AccessTimes(&Key1,KEY_ACCESS_WRITE_CLEAR);
//		}
		
		
		if(flag==0)//按键被按下过
		{
			LED2_ON;
			if (EthLinkStatus == 0)
			{
				/*create tcp server */ 
        //tcp_echoserver_init();
				flag=1;
			}
			//Key_AccessTimes(&Key1,KEY_ACCESS_WRITE_CLEAR);
		}
		
		
		
		
		if((Key_AccessTimes(&Key2,KEY_ACCESS_READ)!=0)&&(flag==1))//按键被按下过
		{
			LED2_OFF;
			//tcp_echoserver_close();
			flag=0;
			Key_AccessTimes(&Key2,KEY_ACCESS_WRITE_CLEAR);
		}
//		/* check if any packet received */
//    if (ETH_CheckFrameReceived())
//    { 
//      /* process received ethernet packet */
//      LwIP_Pkt_Handle();
//    }
//    /* handle periodic timers for LwIP */
//    LwIP_Periodic_Handle(LocalTime);
	}
}

/**
  * @brief  通用定时器3中断初始化
  * @param  period : 自动重装值。
  * @param  prescaler : 时钟预分频数
  * @retval 无
  * @note   定时器溢出时间计算方法:Tout=((period+1)*(prescaler+1))/Ft us.
  *          Ft=定时器工作频率,为SystemCoreClock/2=90,单位:Mhz
  */
static void TIM3_Config(uint16_t period,uint16_t prescaler)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);  ///使能TIM3时钟
	
	TIM_TimeBaseInitStructure.TIM_Prescaler=prescaler;  //定时器分频
	TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseInitStructure.TIM_Period=period;   //自动重装载值
	TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructure);
	
	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE); //允许定时器3更新中断
	TIM_Cmd(TIM3,ENABLE); //使能定时器3
	
	NVIC_InitStructure.NVIC_IRQChannel=TIM3_IRQn; //定时器3中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0x01; //抢占优先级1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=0x03; //子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}

/**
  * @brief  定时器3中断服务函数
  * @param  无
  * @retval 无
  */

int sec_cnt=0;
void TIM3_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM3,TIM_IT_Update)==SET) //溢出中断
	{
		LocalTime+=10;//10ms增量
		buff485_enqueue(&_485_queque,&buff485);
		sec_cnt++;
		if(sec_cnt>99)
			{
			  sec_cnt=0;
			  app_data.flag_1s=TRUE;

		}
	}
	TIM_ClearITPendingBit(TIM3,TIM_IT_Update);  //清除中断标志位
}
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
