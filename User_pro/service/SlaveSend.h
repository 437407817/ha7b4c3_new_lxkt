#ifndef __SLAVESEND_H
#define	__SLAVESEND_H


#include "stm32_FH_xxx.h"

#include "./global/GV_variable.h" 


void comu_SendslaveRectifydata(void);
void comu_SendslaveAskdata(void);
void SendToSlaveCommu485data(void);

#endif /* __WORKLED_H */

