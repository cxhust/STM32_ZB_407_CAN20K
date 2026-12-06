//tcp_modbus
#include "prj.h"
#define    uchar   unsigned char
#define    uint       unsigned int    
	
typedef unsigned   char    u8_t;
typedef signed     char    s8_t;
typedef unsigned   short   u16_t;
typedef signed     short   s16_t;
typedef unsigned   long    u32_t;
typedef signed     long    s32_t;
/////////////////////////////////////////////////////////////
//寄存器数据
//地址       数据         内容
//0000     xxxx       0#控制器灯状态            bit5-bot0 有效
//......
//000F     xxxx       15#控制器灯状态           bit5-bot0 有效
////////////////////////////////////////////////////////////
//0x03
//00 01 00 00 00 06 01 03 00 00 00 01  //地址0000   个数0001
//00 01 00 00 00 05 01 03 02 55 55
//0x06
//00 01 00 00 00 06 01 06 00 00 00 0a
//00 01 00 00 00 06 01 06 00 00 00 0a
//0  1  2  3  4  5  6  7  8  9  10  11

//单寄存器读写协议
#define SIZE_REG   1100
u16_t lamp_reg[SIZE_REG];

void reg_data_init(u16_t reg[])
{
 int i;
 for(i=0;i<SIZE_REG;i++)
 	{
 	 reg[i]=256+i;
 	 }
 }

int  tcp_modbus(uchar get[],u16_t reg[],uchar back[],u16_t *n)// n data to back[]
{
    //test this function
    int i;
	u16_t  add;
	u16_t  n_data;
	u8_t   id;
	u8_t   f_code;

    id=get[6];
	f_code=get[7];
	add=((u16_t)get[8]<<8)+get[9];
	n_data=((u16_t)get[10]<<8)+get[11];
	__nop();
	if((id==0x01)&&(f_code==0x03)&&(n_data==1))
		{
		 back[0]=get[0];
		 back[1]=get[1];
		 back[2]=back[3]=0;
		 back[4]=0;
		 back[5]=5;
		 back[6]=0x01;
		 back[7]=0x03;
		 back[8]=0x02;
		 back[9]=reg[add]/256;//reg h
		 back[10]=reg[add]%256;//reg l
		 *n=11;
		 }
   if((id==0x01)&&(f_code==0x06))//&&(n_data==1))
     {
      for(i=0;i<12;i++)
      	{
      	 back[i]=get[i];
      	 }
	   reg[add]=((u16_t)get[10]<<8)+get[11];
      }
	
	if((get[0]==0x00)&&(get[1]==0x01)&&(get[2]==0x02))
		{
		 //back[0]=100;
		 //back[1]=101;
		 //back[2]=102;
		 //n=3;
		 for(i=0;i<8;i++)
		 	{back[i]=100+i;}
		 *n=8;
		 }
	//0x03  cmd

	//0x06  cmd
    


	return 0;

 }
//全关  全开  
void lamp_all_on()
{}
void lamp_all_off()
{}

#define REG_ALL_CONTROL    1000
void lamp_all_control(u16_t reg[],char *flag1,char *flag2)
{
   if(reg[REG_ALL_CONTROL]==0xaaaa)
   	{
   	 reg[REG_ALL_CONTROL]=0;
	 *flag1=TRUE;
   	 }
   if(reg[REG_ALL_CONTROL]==0x5555)
   	{
   	 reg[REG_ALL_CONTROL]=0;
	 *flag2=TRUE;
   	 }

 }

void lamp_all_diyong(void)
{
	lamp_all_control(lamp_reg, &FLAG_ALL_ON, &FLAG_ALL_OFF);

 }

