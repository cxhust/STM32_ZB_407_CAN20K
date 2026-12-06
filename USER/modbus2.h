/*------------------------------ModBus.h------------------------------*/
//void Uart_Initial(void);
//void io_init(void);
//void Send1Byte(void);
//void UartSend(void);
//void uart_err_todo(void);
//void UartGetReturn(void);
#include  "stdint.h"
#define N_REG_MODBUS    6400
#define N_GETBUF        10
#define N_TX_BUF       450
typedef struct{

  uint16_t  reg[N_REG_MODBUS];
  unsigned char get_buf[N_GETBUF];
  unsigned char now_cnt_get;
	unsigned  char tx_buf[N_TX_BUF];
	unsigned char tx_buff_len;
	unsigned char echo_flag;
  unsigned char modbus_flag;
 }MODBUS_DATA;
extern MODBUS_DATA  modbus_data;
extern void modbus_data_save(MODBUS_DATA *p,unsigned char data);
extern void modbus_data_init(MODBUS_DATA *p);
extern void modbus_echo(MODBUS_DATA *p,unsigned char id);
extern void  modbus_echo_485(MODBUS_DATA *p);
extern void modbus_data_init2(MODBUS_DATA *p);
//extern void get_struct(MODBUS_DATA *p);
 