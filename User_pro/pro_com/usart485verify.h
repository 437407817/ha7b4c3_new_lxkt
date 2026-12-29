#ifndef _USART485VERIFY_H_
#define _USART485VERIFY_H_

#include <stdint.h>



#include "./pro_com/usart_485_232_send.h"


#if c485_232_CRC16
#define PACKET_DATA_LEN_MIN             20
#define PACKET_DATA_LEN_MAX             (COM01_UNIFIED_FRAME_MAX_LEN - 4U)  /* 留4字节冗余，readBuf[PACKET_DATA_LEN_MAX + 4U] 正好等于基准值 */
#define PACKET_SCREEN_DATA_LEN_MIN      11
#define PACKET_SCREEN_DATA_LEN_MAX      COM06_UNIFIED_FRAME_MAX_LEN




#else
#define PACKET_DATA_LEN_MIN             10
#define PACKET_DATA_LEN_MAX             (COM06_UNIFIED_FRAME_MAX_LEN - 4U)
#define PACKET_SCREEN_DATA_LEN_MIN      11
#define PACKET_SCREEN_DATA_LEN_MAX      COM06_UNIFIED_FRAME_MAX_LEN
#endif







#define MAX_BUF_SIZE           (PACKET_DATA_LEN_MAX * 2)										//


//void s485_convert_queue(uint8_t **outalldata,uint8_t** OutData,uint8_t* Datanum,uint8_t* Command_num);
void s485_convert_queue(uint8_t **outalldata,uint16_t* Command_address,uint8_t** OutData,uint8_t* Datanum);

/**
***********************************************************
* @brief USB转串口应用初始化函数
* @param
* @return 
***********************************************************
*/
void Usart485ComAppInit(void);

/**
***********************************************************
* @brief USB转串口任务处理函数
* @param
* @return 
***********************************************************
*/
void Usart485ComTask(void);

#endif
