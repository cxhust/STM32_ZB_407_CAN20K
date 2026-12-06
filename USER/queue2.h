#ifndef  QUEUE2_H
#define  QUEUE2_H


#include "prj.h"

#define uchar   unsigned char

typedef struct{
    uchar buff[40];
	  uchar wp;
	  uchar cnt_1ms;
	  uchar buff_size;
	  uchar fr_time;
}BUFF485;

	extern BUFF485 buff485;

	typedef struct{
     uchar *buf;
	   uchar rp;
	   uchar wp;
	   uchar fr_size;
	   uchar q_size;
}Queue;

  extern Queue key_queque,_485_queque;
  extern Queue can_queue;

	void buff485_save(BUFF485 *p,uchar x );
	void buff485_enqueue(Queue *q,BUFF485 *p);//1ms

  void onebyte_q_test(void);
	void buff485_test(void);
	void buff485_frame_init(void);

  int queue_len(Queue *q);//queue_len(&_485_queque);
  void _485_queue_de_test(void);

  int de_queue(Queue *q,uchar *dat);
  void modbus_back(Queue *q,uchar lamp_sw[]);

  void can_queue_init(void);
  int en_queque(Queue *q,uchar *dat);
  //void can_echo(uchar sw[]);
  void can_echo(APP_DATA *p);
	
#endif
