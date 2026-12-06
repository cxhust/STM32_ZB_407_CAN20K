//modbus.c

#include  "prj.h"
#include "queue2.h"
#include "sci.h"
#include "stdint.h"

#define uchar   unsigned char
#define uint    unsigned int
#define BUFF_SIZE     40


//	typedef struct{
//		 uchar group_id;
//		 uchar sw_update_flag;
//		 uchar sw[6];
//		 	}APP_DATA;
//	extern APP_DATA app_data;

//void modbus_back(Queue *q,uchar buff[],uchar lamp_sw[])

/////////////////////////////////////////////////////////
 #define  U16    unsigned  int
#define  U8     unsigned char

 U16 Get_CRC16(U8 *value, U8 length)
{
    U16 crc16 = 0xFFFF;/* ?????????lJ?????????0xFFFF */
    U8 i;
    U8 j;
    for(j = 0; j < length; j++)/* ???????ÿ???????????????? */
    {
        crc16 = crc16 ^ value[j];/* ?J???????????????? */
        for(i = 0; i < 8; i++)/* 8????????? */
        {
            if(crc16 & 1)/* CRC?J????????????? */
            {                        
                crc16 >>= 1;/* CRC?J??????????h? */
                crc16 ^= 0xA001;/* CRC?J??????????????? */
            }                    
            else
            {    
                crc16 >>= 1;/* CRC?J??????????h? */
            }
        }        
     }

     crc16=(crc16/256)+((crc16%256)<<8);
    return crc16;/* ????CRC???? */
}

/////////////////////////////////////////////////////////

void ack_cmd_0x10(uchar buf[],uchar ack[])
{
 int i;
 uint crc_result;
 uchar CRC_L,CRC_H;
 
 for(i=0;i<6;i++)
 	{
 	 ack[i]=buf[i];
 	 }
 crc_result= Get_CRC16(buf, 6);//·µ»ØÖµ£¬µÍ×Ö½ÚÔÚÇ°
 CRC_L=crc_result/256;
 CRC_H=crc_result%256;
 ack[6]=CRC_L;
 ack[7]=CRC_H;
 
 }

void ack_cmd_0x03(uchar lamp_sw[],uchar ack[])
{
 int i;
 uint crc_result;
// uchar CRC_L,CRC_H;

 for(i=0;i<30;i++)
 	{ack[i]=0;}
 
 
 ack[0]=0x01;
 ack[1]=0x03;
 ack[2]=0x0c;//12
 
 for(i=0;i<6;i++)
		{
			 // buff_send[4+i*2]=sys_data.lamp_sw[i];
			 ack[4+i*2]=lamp_sw[i];
		  } 	  //	
		  //, 
 crc_result= Get_CRC16(ack, 15);
 ack[15]=crc_result/256;
 ack[16]=crc_result%256;

 }


void sw_test(uchar sw[])//Ä£Äâ²âÊÔ¿ª¹ØÊý¾Ý±ä»¯
{
 static int cnt;
 int i;
 cnt++;
 if(cnt>10)
 	{cnt=0;}
 if(cnt<5)
 	{
 	  for(i=0;i<6;i++)
 	  	{sw[i]=0;}
 	 }
 else
 	{
 	  for(i=0;i<6;i++)
 	  	{sw[i]=100;}
 	 }
 }



#define SYS_TIME_ADDR        0x07
#define SYS_TIME_DATA_CNT    0X03
#define WORK_MODE    0X0A
#define WORK_MODE_DATA_CNT     0X01
#define GROUP_ID    0X3E
#define GROUP_ID_CNT     0X01





extern void sys_time_set(uint8_t  hour,uint8_t min,uint8_t sec);

void modbus_back(Queue *q,uchar lamp_sw[])

{
 //³ö¶ÓÁÐ³É¹¦
 uchar  buf[BUFF_SIZE];
 uchar back485[30]={0x01,0x10,0x00,0x00,0x00,0x07,0x81,0xcb};
 uchar n_byte;
 uint crc_result;
 uchar CRC_L,CRC_H;
 uchar i;
 uint add_fr,ndata_fr;
 uint add_temp;

 //if(de_queue(&_485_queque,buf)!=-1)
 if(de_queue(q,buf)!=-1)
 	{
      __nop();
	   //crc Ð£Ñé³É¹¦
	   n_byte=buf[BUFF_SIZE-1];
       //CRC TEST
	   crc_result= Get_CRC16(buf, n_byte-2);
	   CRC_L=crc_result/256;
	   CRC_H=crc_result%256;	
	   if((CRC_L=buf[n_byte-2])&&(CRC_H==buf[n_byte-1]))
	    	{
	    	  __nop();

              //  sw_test(lamp_sw);
				
			  if((buf[0]==0x01)&&(buf[1]==0x10))//modbus write cmd
			  	{
                 //addresss  and  n_data
                 add_fr=((uint)buf[2]<<8)+buf[3];
				 ndata_fr=((uint)buf[4]<<8)+buf[5];
				 if((add_fr==0)&&(ndata_fr==7))//Ð´µÆ¿ª¹Ø×´Ì¬
				 	{
				      for(i=0;i<6;i++)
					   {
						 lamp_sw[i]=buf[i*2+8];
					    }

					  app_data.sw_update_flag=TRUE;
				
			  	    }
				 if((add_fr==SYS_TIME_ADDR)&&(ndata_fr==SYS_TIME_DATA_CNT))//Ð£Ê±
				 	{
				 	 app_data.sys_hour=((uint)buf[7]<<8)+buf[8];
					 app_data.sys_min=((uint)buf[9]<<8)+buf[10];
					 app_data.sys_sec=((uint)buf[7]<<11)+buf[12];
					 sys_time_set(app_data.sys_hour,app_data.sys_min,app_data.sys_sec);
					 __nop();
				 	}
				 if((add_fr==WORK_MODE)&&(ndata_fr==WORK_MODE_DATA_CNT))//ÔËÐÐÄ£Ê½
				 	{
				 	 app_data.work_mode=((uint)buf[7]<<8)+buf[8];
					// app_data.sys_min=((uint)buf[9]<<8)+buf[10];
					// app_data.sys_sec=((uint)buf[7]<<11)+buf[12];
					// sys_time_set(app_data.sys_hour,app_data.sys_min,app_data.sys_sec);

					para_save_work_mode(&app_data);
					
					 __nop();
				 	}
				 if((add_fr==GROUP_ID)&&(ndata_fr==GROUP_ID_CNT))//·Ö×éºÅÉèÖÃ
				 	{
				 	 app_data.group_id=((uint)buf[7]<<8)+buf[8];
					// app_data.sys_min=((uint)buf[9]<<8)+buf[10];
					// app_data.sys_sec=((uint)buf[7]<<11)+buf[12];
					// sys_time_set(app_data.sys_hour,app_data.sys_min,app_data.sys_sec);
					para_save_group_id(&app_data);
					 __nop();
				 	}
                 if((add_fr==0x0B)&&(ndata_fr==1))//¸ÐÓ¦ÑÓÊ±ÉèÖÃ
                 	{
                 	 app_data.delay=((uint)buf[7]<<8)+buf[8];
					 para_save_delay(&app_data);
					 __nop();
                 	 }

				   if((add_fr==0x06)&&(ndata_fr==1))//·Ö×éÉèÖÃ
                 	{
                 	 app_data.group_set=((uint)buf[7]<<8)+buf[8];
					 para_save_group_set(&app_data);
					 __nop();
                 	 }
				 
				  if((add_fr>=12)&&(add_fr<=57)&&(ndata_fr==5))//Ê±¼äÉèÖÃ1 10×é
				 	{
				 	 //app_data.group_id=((uint)buf[7]<<8)+buf[8];
					// app_data.sys_min=((uint)buf[9]<<8)+buf[10];
					// app_data.sys_sec=((uint)buf[7]<<11)+buf[12];
					// sys_time_set(app_data.sys_hour,app_data.sys_min,app_data.sys_sec);
					//app_data.delay=((uint)buf[7]<<8)+buf[8];
					add_temp=(add_fr-12)/5;
					app_data.tb[add_temp].en=((uint)buf[7]<<8)+(uint)buf[8];
					app_data.tb[add_temp].on_h=((uint)buf[9]<<8)+(uint)buf[10];
					app_data.tb[add_temp].on_m=((uint)buf[11]<<8)+(uint)buf[12];
					app_data.tb[add_temp].off_h=((uint)buf[13]<<8)+(uint)buf[14];
					app_data.tb[add_temp].off_m=((uint)buf[15]<<8)+(uint)buf[16];
					if(para_save_onoff_time(&app_data,add_temp)==-1);
						{__nop();}//error
					 __nop();
				 	}
			     ack_cmd_0x10(buf, back485);
			     RS485_Send_Data(back485,8); //???????????y?Y????3???
			  	}
             //ÅÐ¶Ï¶ÁÖ¸Áî
             if((buf[0]==0x01)&&(buf[1]==0x03))//modbus  read cmd
             	{
             	 add_fr=((uint)buf[2]<<8)+buf[3];
				 ndata_fr=((uint)buf[4]<<8)+buf[5];
				 if((add_fr==0)&&(ndata_fr==6))//
				 	{
				      //
				      ack_cmd_0x03(lamp_sw, back485);
				      RS485_Send_Data(back485,17); //???????????y?Y????3???
			  	    }
             	}
             //ÅÐ¶ÏÐ´Ö¸Áî
	    	 }

      // RS485_Send_Data(back485,8); //???????????y?Y????3???
	  };
	   
 __nop();

}


