///////////////////////////////
#ifndef  _PRJ_H
#define  _PRJ_H
	#define TRUE      1
    #define FALSE     0	 
	extern char FLAG_ALL_ON;//=FALSE;
	extern  char FLAG_ALL_OFF;//=FALSE;
  
	#define uchar   unsigned char
  #define uint    unsigned int

  #define  HAND_MODE    0
  #define  REMOTE_MODE  1 
  #define  TIMER_MODE   2 
  #define  SENSE_MODE   3

  #define   GROUP_1     100
  #define   GROUP_2     101
  #define   GROUP_3     102
  #define   GROUP_6     103

  #define   GLOBAL_ID_0XFF    0XFF
  #define   GLOBAL_ID_0XFE    0XFE
  #define   MAIN_ID_0XF0      0XF0
  #define   RELAY_ID_0XF1     0XF1
  #define   SENSE_ID_0xF2     0xf2
  
		
  #ifndef APP_DATA_DEFINE

  typedef struct{
     uint en;
	 uint on_h;
	 uint on_m;
	 uint off_h;
	 uint off_m;
  	}TIME_TABLE;
	
	 typedef struct{
		 uchar group_id;
		 uchar sw_update_flag;
		 uchar sw[6];
		 uchar flag_1s;
		 uint sec_cnt;
		 uint off_sec_cnt[6];
		 
		    uint sys_hour;
			uint sys_min;
			uint sys_sec;
			uint work_mode;
		    uint delay;
			uint group_set;
			TIME_TABLE  tb[10];

			}APP_DATA;

 #define APP_DATA_DEFINE
	
	#endif

	extern APP_DATA app_data;
	
	void lamp_all_diyong(void);
	int main_uart_485(void);
	void rs485_echo(void);

	extern void para_save_work_mode(APP_DATA *p);
	extern void para_save_delay(APP_DATA *p);
	extern void para_save_group_id(APP_DATA *p);
	extern void para_save_group_set(APP_DATA * p);
	extern int para_save_onoff_time(APP_DATA *p,uint n);
	
#endif
