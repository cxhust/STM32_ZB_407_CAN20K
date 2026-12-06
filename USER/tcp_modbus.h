////////////////////////////////////////////////
//tcp_modbus.h
#ifndef __TCP_MODBUS
#define __TCP_MODBUS
    #define    uchar   unsigned char
    #define    uint       unsigned int    
			
		typedef unsigned   char    u8_t;
        typedef signed     char    s8_t;
        typedef unsigned   short   u16_t;
        typedef signed     short   s16_t;
        typedef unsigned   long    u32_t;
        typedef signed     long    s32_t;
		
    int  tcp_modbus(uchar get[],u16_t reg[],uchar back[],u16_t *n);// n data to back[]

   // #define SIZE_REG   100
	#define SIZE_REG   1100
	extern u16_t lamp_reg[SIZE_REG];
	
	void reg_data_init(u16_t reg[]);
	


#endif


