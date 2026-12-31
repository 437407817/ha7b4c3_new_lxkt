#ifndef __TASKWORKHANDLE_H
#define	__TASKWORKHANDLE_H


#include "stm32_FH_xxx_hal.h"
#include <stdlib.h>
#include "string.h"





void Handle_QUEUE_USART_COMMON_GETBUFF_SCREEN(void);
void Handle_QUEUE_USART_COMMON_GETBUFF_COM485(void);


void Handle_test3(void);


void Handle_watchdog_feed(void);
void Handle_IIC_TOUCH(void);
void Handle_DWT(void);

void Handle_usart(void);


void Handle_led(void);

void Handle_DMA_USART(void);

void Handle_DMA_USART_Save(void);

void Handle_DMA_USART_Send(void);
void Handle_COMMON_DMA_USART_Send(void);

void Handle_QUEUE_USART_COMMON_GETBUFF_PRINT(void);

void Handle_letter_Shell_NoOsWhile(void);

void Handle_COMMON_DMA_USART_COM01_Send(void);
void Handle_COMMON_DMA_USART_COM06_Send(void);
#endif /* __TASKSINGLEWORK_H */




