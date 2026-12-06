//--------------------------------------------------------------------------------------
//??????
//--------------------------------------------------------------------------------------
#include "string.h"
#include "stdlib.h"

#include "prj.h"
#include "tcp_modbus.h"
#include "stdio.h"

#include "modbus2.h"
extern MODBUS_DATA  modbus_data;

#define  uchar    unsigned char
typedef struct{
     uchar *buf;
	   uchar rp;
	   uchar wp;
	   uchar fr_size;
	   uchar q_size;
}Queue;

Queue key_queque,_485_queque;

void queue_init(Queue *q,uchar fr_n,uchar fu_n)
{
 q->fr_size=fr_n;
 q->q_size=fu_n;
 q->rp=q->wp=0;
 q->buf=(uchar *)malloc((int)q->fr_size*((int)q->q_size));
  }
int queue_len(Queue *q)
{
 return((q->wp+q->q_size-q->rp)%q->q_size);
 }

int en_queque(Queue *q,uchar *dat)
{
 //? full return -1
 if(((q->wp+1)%q->q_size)==q->rp)
 	return -1;
 memcpy(q->buf+(q->wp*(q->fr_size)),dat,q->fr_size);
 q->wp=(q->wp+1)%(q->q_size);
 return 0;
}
int de_queue(Queue *q,uchar *dat)
{
//?null return -1
if(q->rp==q->wp)
	return -1;
memcpy(dat,q->buf+(q->rp*(q->fr_size)),q->fr_size);
q->rp=(q->rp+1)%q->q_size;
return 0;
}

/////////////////////////////////////////////////////////////////////////

void onebyte_q_test(void)
{
 uchar temp,dat;
 uchar dat485[8],dat_read[8];
 int i;
 ////////////////////////////////
 queue_init(&key_queque,1,4);
 temp=0x11;
 en_queque(&key_queque, &temp);
 temp=0x22;
 en_queque(&key_queque, &temp);
 temp=0x33;
 en_queque(&key_queque, &temp);
 temp=queue_len(&key_queque);
 ///////////////////////////////
 temp=de_queue(&key_queque, &dat);
 temp=queue_len(&key_queque);
	
 temp=0x44;
 en_queque(&key_queque, &temp);
	
	
 temp=de_queue(&key_queque, &dat);
 temp=queue_len(&key_queque);
 temp=de_queue(&key_queque, &dat);
 temp=queue_len(&key_queque);
 temp=de_queue(&key_queque, &dat);
 temp=queue_len(&key_queque);
 
 
 queue_init(&_485_queque, 8, 3);
 for(i=0;i<8;i++)
 	{dat485[i]=0x11;}
 en_queque(&_485_queque, dat485);
 for(i=0;i<8;i++)
 	{dat485[i]=0x22;}
 en_queque(&_485_queque, dat485);
 //en_queque(&_485_queque, dat485);
 de_queue(&_485_queque,dat_read);	
 for(i=0;i<8;i++)
 	{dat485[i]=0x55;}
 en_queque(&_485_queque, dat485);
 de_queue(&_485_queque,dat_read);
 de_queue(&_485_queque,dat_read);
 de_queue(&_485_queque,dat_read);
 
}


//////////////////////////////////////////////////////////////
//485 get  modbus
/////////////////////////////////////////////////////////////
typedef struct{
    uchar buff[40];
	  uchar wp;
	  uchar cnt_1ms;
	  uchar buff_size;
	  uchar fr_time;
}BUFF485;
BUFF485 buff485;

void buff485_init(BUFF485 *p,uchar n ,uchar time )
{
 p->wp=0;
 p->cnt_1ms=0;
 p->buff_size=n;
 p->fr_time=time;
 }
 void buff485_save(BUFF485 *p,uchar x )
{
 p->buff[p->wp]=x;
 p->wp=(p->wp+1)%(p->buff_size);
 p->cnt_1ms=0;
}
void buff485_enqueue(Queue *q,BUFF485 *p)//1ms
 	{
 	 p->cnt_1ms++;
	 if((p->cnt_1ms>p->fr_time)&&(p->wp>0))
	 	{
	 	   //en_queque(&_485_queque, dat485);
	 	    p->buff[q->fr_size-1]=p->wp;
	 	    en_queque(q,p->buff);
			p->wp=0;
	 	 }
 	 }
//////////////////////////////////////////////////////////////////////
//this is a test
void buff485_test()
{
	uchar buff[10];
	
  queue_init(&_485_queque,8,4);//帧8字节，队列4
	
  buff485_init(&buff485, 8, 3);//
  buff485_save(&buff485, 0x11);
  buff485_save(&buff485, 0x22);
  buff485_save(&buff485, 0x33);
	
	buff485_enqueue(&_485_queque,&buff485);
	buff485_enqueue(&_485_queque,&buff485);
	buff485_enqueue(&_485_queque,&buff485);
	buff485_enqueue(&_485_queque,&buff485);
	buff485_enqueue(&_485_queque,&buff485);
	
	//第二组入队
	buff485_save(&buff485, 0x55);
  buff485_save(&buff485, 0x66);
  buff485_save(&buff485, 0x77);
	
	buff485_enqueue(&_485_queque,&buff485);
	buff485_enqueue(&_485_queque,&buff485);
	buff485_enqueue(&_485_queque,&buff485);
	buff485_enqueue(&_485_queque,&buff485);
	buff485_enqueue(&_485_queque,&buff485);
	
	
	de_queue(&_485_queque,buff);
	de_queue(&_485_queque,buff);
	de_queue(&_485_queque,buff);
	
	
//  en_queque(&_485_queque,buff485.buff);
//  en_queque(&_485_queque,buff485.buff);
//  en_queque(&_485_queque,buff485.buff);
//  en_queque(&_485_queque,buff485.buff);
 
 }
//////////////////////////////////////////////////////////
#define BUFF_SIZE     40
#define FRAME_TIME    10   //100ms
#define QUEUE_SIZE    10
//////////////////////////////////////////////////////////
void buff485_frame_init()
{
 buff485_init(&buff485, BUFF_SIZE, FRAME_TIME);//
 queue_init(&_485_queque,BUFF_SIZE,QUEUE_SIZE);//帧8字节，队列4
}

void _485_queue_de_test(void)
{

 uchar  buf[BUFF_SIZE];
 if(de_queue(&_485_queque,buf)!=-1)
 	{
      __nop();
	  };
 __nop();
 
}
//////////////////////////////////////////////
//can queue  code
//////////////////////////////////////////////
Queue can_queue;

void can_queue_init(void)
{
	queue_init(&can_queue, 8, 10);

}

//void can_echo(uchar sw[])
void can_echo(APP_DATA *p)
{
 uchar buf[10];
 u16_t temp;
 int i;
 int n;
 if(de_queue(&can_queue,buf)!=-1)
 	{
      __nop();
	  /*
	 if((RxMessage.Data[0]==0xFF)&&(RxMessage.Data[1]==0xaa)&&(RxMessage.Data[1]==0xaa))   
		{ 
		 //LED1(0);LED2(1);
			for(i=0;i<6;i++)
			 {
				 sys_data.lamp_sw[i]=0xaa;
			  }
		} 
	if((RxMessage.Data[0]==0xFF)&&(RxMessage.Data[1]==0x55)&&(RxMessage.Data[1]==0x55))   
		{ 
		 //LED1(0);LED2(1);
			for(i=0;i<6;i++)
			 {
				 sys_data.lamp_sw[i]=0x05;
			  }
		} 
		*/


	 //if((buf[0]==0xf2)&&(buf[1]==0xf2)&&(p->work_mode==3)) //感应模式
	 if(buf[0]==0xfe)//系统开关状态更新  for 上位机
	 	{
	 	 __nop();
         temp=0;
		 //运算模型
		 for(i=2;i<8;i++)
		 	{
		 	 if(buf[i]>20)
		 	 	{
					 temp|=(1<<(i-2));
			    }
		     else
		     	{
		     	 temp&=~(1<<(i-2));
		     	 }
	 
          }
            //数据输出
         lamp_reg[buf[1]]=temp;
		 __nop();
		 
	 	 }
	//	printf("6.")
		 if((buf[0]==SENSE_ID_0xF2)&&(buf[1]==SENSE_ID_0xF2))
		 {
			 	printf("6.感应头%02d箱%02d号感应有效！\r\n",buf[2],buf[3]);
			 //update modbus reg[]
			 if((200*buf[2]+63+buf[3])<N_REG_MODBUS )
			 {
			   modbus_data.reg[200*buf[2]+63+buf[3]]=buf[4];
			 }
		  }
		 
	 if((buf[0]==SENSE_ID_0xF2)&&(buf[1]==SENSE_ID_0xF2)&&(buf[2]==p->group_id)&&(p->group_set==GROUP_1)&&(p->work_mode==SENSE_MODE))
	 	{

		 if(buf[4]==0xff)
		 	{
		 	for(i=0;i<6;i++)
			 {
				 //sw[i]=0xaa;
				 p->sw[i]=0xaa;
				 p->off_sec_cnt[i]=0;
			  }

			
		 	 }
		 /*
		 if(buf[4]==0x00)
		 	{
		 	 for(i=0;i<6;i++)
			 {
				 //sw[i]=0x05;
				 p->sw[i]=0x00;
			  }
		 	 }
		 	 */
		 p->sw_update_flag=TRUE;
	 	__nop();
	 	 }

	  if((buf[0]==SENSE_ID_0xF2)&&(buf[1]==SENSE_ID_0xF2)&&(buf[2]==p->group_id)&&(p->group_set==GROUP_2)&&(p->work_mode==SENSE_MODE))
	 	{

		 if(buf[4]==0xff)
		 	{
		 	   if(buf[3]<=31)//分组1
		 	   	{
		 	     for(i=0;i<3;i++)
			     {
				   //sw[i]=0xaa;
				   p->sw[i]=0xaa;
				    p->off_sec_cnt[i]=0;
			      }
		 	   	}
			   else//组内号 32-63  属于分组2号
			   	{
			   	 for(i=3;i<6;i++)
			     {
				   //sw[i]=0xaa;
				   p->sw[i]=0xaa;
				   p->off_sec_cnt[i]=0;
			      }
			   	 }
		 	 }
		 /*
		 if(buf[4]==0x00)
		 	{
		 	 for(i=0;i<6;i++)
			 {
				 //sw[i]=0x05;
				 p->sw[i]=0x00;
			  }
		 	 }
		 	 */
		 p->sw_update_flag=TRUE;
	 	__nop();
	 	 }
	   if((buf[0]==SENSE_ID_0xF2)&&(buf[1]==SENSE_ID_0xF2)&&(buf[2]==p->group_id)&&(p->group_set==GROUP_3)&&(p->work_mode==SENSE_MODE))
	 	{

		 if(buf[4]==0xff)
		 	{
             //0-19     组1
              if(buf[3]<=19)//分组1
		 	   	{
		 	   	/*
		 	     for(i=0;i<2;i++)
			     {
				   //sw[i]=0xaa;
				   p->sw[i]=0xaa;
				   p->off_sec_cnt[i]=0;
			      }
			      */
			      p->sw[0]=0xaa;
				  p->sw[3]=0xaa;
				  p->off_sec_cnt[0]=0;
				  p->off_sec_cnt[3]=0;
		 	   	}
             //20-39    组2
             else if((buf[3]>=20)&&(buf[3]<=39))
             	{
             	 p->sw[1]=0xaa;
				  p->sw[4]=0xaa;
				  p->off_sec_cnt[1]=0;
				  p->off_sec_cnt[4]=0;
             	 }
             //40-63    组3
			else
				{
				  p->sw[2]=0xaa;
				  p->sw[5]=0xaa;
				  p->off_sec_cnt[2]=0;
				  p->off_sec_cnt[5]=0;
		 	 }
		 /*
		 if(buf[4]==0x00)
		 	{
		 	 for(i=0;i<6;i++)
			 {
				 //sw[i]=0x05;
				 p->sw[i]=0x00;
			  }
		 	 }
		 	 */
		 p->sw_update_flag=TRUE;
	 	 __nop();
	 	 }
	 }
	    if((buf[0]==SENSE_ID_0xF2)&&(buf[1]==SENSE_ID_0xF2)&&(buf[2]==p->group_id)&&(p->group_set==GROUP_6)&&(p->work_mode==SENSE_MODE))
	 	{

		 if(buf[4]==0xff)
		 	{

			n=buf[3]/10;//取分组号
			if(n>5)
				{n=5;}

			p->sw[n]=0xaa;
		    p->off_sec_cnt[n]=0;
				   
					 
		 	 }
		 /*
		 if(buf[4]==0x00)
		 	{
		 	 for(i=0;i<6;i++)
			 {
				 //sw[i]=0x05;
				 p->sw[i]=0x00;
			  }
		 	 }
		 	 */
		 p->sw_update_flag=TRUE;
	 	__nop();
	 	 }
	 /*
	 if((buf[0]==0xFF)&&(buf[1]==0xaa)&&(buf[2]==0xaa))   
		{ 
		 //LED1(0);LED2(1);
			for(i=0;i<6;i++)
			 {
				 sw[i]=0xaa;
			  }
		} 
	 if((buf[0]==0xFF)&&(buf[1]==0x55)&&(buf[2]==0x55))   
		{ 
		 //LED1(0);LED2(1);
			for(i=0;i<6;i++)
			 {
				 sw[i]=0x05;
			  }
		} 
		*/
		//*/
	  };
 }
//}

