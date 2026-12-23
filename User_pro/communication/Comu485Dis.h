#ifndef __COMU485DIS_H
#define	__COMU485DIS_H


#include "stm32_FH_xxx.h"
//#include "./usart/p_data_queue.h"

//void comu_SendslaveRectifydata(void);




void s485dataswitch(uint8_t** p_data,uint8_t num,uint8_t command_num);




#endif /* __Comu485Dis_H */
