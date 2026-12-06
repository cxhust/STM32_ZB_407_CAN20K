#include "modbus2.h"
#include "stdint.h"
#include "stm32f4xx_usart.h"

MODBUS_DATA  modbus_data;

#define TRUE    1
#define FALSE   0
/*
#define N_REG_MODBUS    100
#define N_GETBUF        20
typedef struct{

  int reg[N_REG_MODBUS];
  unsigned char get_buf[N_GETBUF];
  unsigned char now_cnt_get;
	unsigned  char tx_buf[N_TX_BUF];
	unsigned char tx_buff_len;
	unsigned char echo_flag;
	
	
 }MODBUS_DATA;
*/

void modbus_data_init2(MODBUS_DATA *p)
{
	int i;
	for(i=0;i<N_REG_MODBUS;i++)
	{
		p->reg[i]=i;
	 }
 }
void modbus_data_save(MODBUS_DATA *p,unsigned char data)
{
 	 p->get_buf[p->now_cnt_get++]=data;
	 if(p->now_cnt_get>=N_GETBUF)
	 {
		p->now_cnt_get=0; 
	  }
 }

void modbus_data_init(MODBUS_DATA *p)
{
	int i;
	for(i=0;i<N_REG_MODBUS;i++)
	  {
			 p->reg[i]=i;
		 }
   p->now_cnt_get=0;
	 p->echo_flag=FALSE;
	 p->modbus_flag=FALSE;
		 
 }
//return TRUE   echo
//return FALSE   not echo
 #define U16 unsigned int  //  U16
 #define U8 unsigned char //  U8

  U16 CRC16(U8 *p,U8 n)
 {
  U16 temp=0xffff;
  U16 crc_result;
  U8 i,j;
  for(j=0;j<n;j++)
    {
	 temp^=(*p);
	 for(i=0;i<8;i++)
	  {
       /*
       temp>>=1;
       if(STATUSbits.C==1)
		  {temp^=0xa001;}*/
       
	   if((temp&0x0001)==0x0000)
		  {temp>>=1;}
	   else
		  {temp>>=1;
		   temp^=0xa001;	
		   }
        
	   }
     p++;
     }
   crc_result=(temp/256)+(temp%256)*256;
   return(crc_result);
  }
 

void modbus_echo(MODBUS_DATA *p,unsigned char id)
{
	// id  fun_code  addr_h  addr_l num_h  num_l  crc_l  crc_h
  static  unsigned int id_get,fun_code,addr,num,crc_l,crc_h;
	unsigned int crc16;
	int i;
	if(p->get_buf[0]==id)
	{
		// 03  function
     if(p->get_buf[1]==0x03)
     {
			  addr=(p->get_buf[2]<<8)+(p->get_buf[3]);
			  num=(p->get_buf[4]<<8)+(p->get_buf[5]);
			  //crc test
			  //crc??
        crc16=CRC16(p->get_buf,p->now_cnt_get-2);
        crc_l=crc16>>8;
        crc_h=crc16&0xff;
			  if((p->get_buf[6]==crc_l)&&(p->get_buf[7]==crc_h))
				{
					 __nop();
					
					p->tx_buf[0]=id;
					p->tx_buf[1]=0x03;
					p->tx_buf[2]=num*2;
					for(i=0;i<num;i++)
					{
						p->tx_buf[3+i*2]=p->reg[i+addr]>>8;
						p->tx_buf[4+i*2]=p->reg[i+addr]&0xff;
					 }
					crc16=CRC16(p->tx_buf,3+num*2);
          crc_l=crc16>>8;
          crc_h=crc16&0xff;
					p->tx_buf[3+num*2]=crc_l;
				  p->tx_buf[3+num*2+1]=crc_h;
					p->tx_buff_len=3+num*2+2;
          p->echo_flag=TRUE;
					__nop(); 
				 }
		  }	//03 function
     //case 0x06 function
	  if(p->get_buf[1]==0x06)
     {
			  addr=(p->get_buf[2]<<8)+(p->get_buf[3]);
			  num=(p->get_buf[4]<<8)+(p->get_buf[5]);
			  //crc test
			  //crc??
        crc16=CRC16(p->get_buf,p->now_cnt_get-2);
        crc_l=crc16>>8;
        crc_h=crc16&0xff;
			  if((p->get_buf[6]==crc_l)&&(p->get_buf[7]==crc_h))
				{
					 __nop();
					//write value  to reg[]
					p->reg[addr]=num;
					for(i=0;i<8;i++)
					{
						 p->tx_buf[i]=p->get_buf[i];
					 }
//					p->tx_buf[0]=id;
//					p->tx_buf[1]=0x03;
//					p->tx_buf[2]=num*2;
//					for(i=0;i<num;i++)
//					{
//						p->tx_buf[3+i*2]=p->reg[i]>>8;
//						p->tx_buf[4+i*2]=p->reg[i]&0xff;
//					 }
//					crc16=CRC16(p->tx_buf,3+num*2);
//          crc_l=crc16>>8;
//          crc_h=crc16&0xff;
//					p->tx_buf[3+num*2]=crc_l;
//				  p->tx_buf[3+num*2+1]=crc_h;
					p->tx_buff_len=8;
          p->echo_flag=TRUE;
					__nop(); 
				 }
			 }
     //case 0x10   function			
	 }
	
 }

 //////////////////////////////////////////////////////
 void  modbus_echo_485(MODBUS_DATA *p)
 {
  int i;
  if(p->echo_flag==TRUE)
	{
		 p->modbus_flag=TRUE;
		 p->echo_flag=FALSE;
		 for(i=0;i<p->tx_buff_len;i++)
		  {
				USART_SendData(USART1,p->tx_buf[i]);
		    while(!USART_GetFlagStatus(USART1,USART_FLAG_TXE)); 
			 }
	 }		
  }