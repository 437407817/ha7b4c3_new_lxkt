

#ifndef __COMU485DATAFUN_H
#define	__COMU485DATAFUN_H





#include "stm32_FH_xxx.h"




void s485GetData_Dispose(uint8_t** p_data,uint8_t num);





void s485_SendSlaveAskdataAfter50MS(void);

uint8_t FindNextBattAllGroup(uint8_t A_Addr);











#endif /* __COMU485DATAFUN_H */



