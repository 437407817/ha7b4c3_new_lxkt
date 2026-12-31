

#include "./TaskWorkHandle.h"
#include "./sys/sysio.h"
#include "./sys/systick.h"


#include "./buffer/p_data_queue_outer.h"

//#include "./usart/p_data_queue.h"
//#include "./usart/p_data_queue_outer.h"

#include "./Sys/sys_dwt.h"
//#include "./iwdg/bsp_iwdg.h"   
//#include "./io/OUT_io/bsp_gpio_out.h"   

//extern str_ComuBoardState GV_ComuBoardState;
#include "./shell_port.h"
 #include "./touch/touch_drv.h"
#include "./DataCache/data_heap.h"

void Handle_letter_Shell_NoOsWhile(void){

	 letter_Shell_NoOsWhileTask();
//	SYSTEM_DEBUG("----ssss---");
	
}

 void Handle_test3(void){
static uint16_t i=0;
	uint64_t ii=0;
	ii=(uint64_t)GetSysRunTime();
//	SYSTEM_DEBUG("Handle_test2 is i=%d---%llu",i++,ii);
//	 SYSTEM_DEBUG("Handle_test2 is i=%d---0x%08X%08X", i++, (uint32_t)(ii >> 32), (uint32_t)ii);
//	
//	SYSTEM_BIGNUM_HEX(ii,"");
	SYSTEM_DEBUG("");
  SYSTEM_BIGNUM_DEC(1,ii,"Handle_test2 is i=%d  ",i++);
//	printf("Handle_test2 is i=%d---%llu",i++,ii);
//printf("xxxxxxxxxxxxxxxxx------------- ");
}


void Handle_IIC_TOUCH(void){

//	printf("----ssss---\r\n");
	touch_drv_while_test();
	
}
void Handle_pwd(void){

	
	
	
}

void Handle_DWT(void){
uint32_t ia=dwt_getCurrentTick();
	
	
	SYSTEM_DEBUG("dwt1= %u", ia);
	DWT_Delay_us(10);
	ia=dwt_getCurrentTick();
	SYSTEM_DEBUG("dwt2= %u", ia);
	
}

void Handle_watchdog_feed(void){

//	IWDG_Feed();
}


void Handle_usart(void){

//Test_get_all_data_from_queue(USARTx_A);
Test_all_queue();
	
}
#include "./io/bsp_io_output.h"   
#include "./DataCache/data_heap.h"
#include "./rtosprintf/frtos_printf.h"
void Handle_led(void){

//	Test_Led_RunningWater();
//LED00_Toggle;
//	SYSTEM_I_PRINT("******SYSTEM_I_PRINT**************\r\n");
//	test_heap_change();
}



#include "./usart/bsp_usart_dma.h"

void Handle_DMA_USART_Save(void){//success
#if TESTUsartDMASendSaveAndSend	
	Test_Usart_DMA_SendSaveFun();
	
#endif	
	
	
	
	
//	SYSTEM_I_PRINT("***********Handle_DMA_USART_Save********************\r\n");
// UartSendDataDMAtest01();
//	IWDG_Feed();
//	SYSTEM_DEBUG("xxxxxx 3dd\n");
	
}
void Handle_DMA_USART_Send(void){//success
#if TESTUsartDMASendSaveAndSend	
	Usart_SendFUN_ALL();
#endif
//	static uint8_t txBuffer[] = "Hello from STM32F429 UART1 DMA!\r\n";
	
//	HAL_UART_Transmit_DMA(&huart_shell_Handle, txBuffer, strlen((char*)txBuffer));
// UartSendDataDMAtest01();
//	IWDG_Feed();
}


#include "./pro_com/usart485_common_verify.h"


void Handle_QUEUE_USART_COMMON_GETBUFF_PRINT(void){//success
//#if TESTUsartDMASendSaveAndSend	
//	Usart_SendFUN_ALL();
//#endif
	
	
	
//#if (USE_COM01_COM485_FUN)
//	Usart485CommonComTask(&COM01_com485Inst, NULL, 0);
//#endif
	
#if (USE_COM02_COM485_FUN)	
	Usart485CommonComTask(&COM02_com485Inst, NULL, 0);
#endif
	
#if (USE_COM03_COM485_FUN)
	Usart485CommonComTask(&COM03_com485Inst, NULL, 0);
#endif
	
#if (USE_COM04_COM485_FUN)	
	Usart485CommonComTask(&COM04_com485Inst, NULL, 0);
#endif
	
#if (USE_COM05_COM485_FUN)
	Usart485CommonComTask(&COM05_com485Inst, NULL, 0);
#endif
	
//#if (USE_COM06_COM485_FUN)	
//	UsartScreen485CommonComTask(&COM06_com485Inst, NULL, 0);
//#endif
		
	

	
}


void Handle_QUEUE_USART_COMMON_GETBUFF_SCREEN(void){


#if (USE_COM06_COM485_FUN)	
	UsartScreen485CommonComTask(&COM06_com485Inst, NULL, 0);
#endif


}
void Handle_QUEUE_USART_COMMON_GETBUFF_COM485(void){


#if (USE_COM01_COM485_FUN)
	Usart485CommonComTask(&COM01_com485Inst, NULL, 0);
#endif


}
#include "./usart/bsp_usart_common_dma.h"


void Handle_COMMON_DMA_USART_Send(void){


Usart_COMMON_DMA_SendFUN_ALL();
//UART_COMMON_SendAllFunc();

//SYSTEM_DEBUG("UART_COMMON_SendAllFunc --00-");
}




void Handle_COMMON_DMA_USART_COM01_Send(void){

	#if USE_COM01_COM485_FUN	
//	UART_COMMON_Instance_SendArray_DMA(&COM01_com485Inst,(uint8_t *)"test1", 5U);
	UART_COMMON_Instance_SendArray_DMA(&COM01_com485Inst,NULL, 0);
	#endif

//UART_COMMON_SendAllFunc();

//SYSTEM_DEBUG("UART_COMMON_SendAllFunc --00-");
}

void Handle_COMMON_DMA_USART_COM06_Send(void){


	#if USE_COM06_COM485_FUN	
//	UART_COMMON_Instance_SendArray_DMA(&COM01_com485Inst,(uint8_t *)"test1", 5U);
	UART_COMMON_Instance_SendArray_DMA(&COM06_com485Inst,NULL, 0);
	#endif
//UART_COMMON_SendAllFunc();

//SYSTEM_DEBUG("UART_COMMON_SendAllFunc --00-");
}








#include "./test/bsp_usart_test.h"
void Handle_DMA_USART(void){
	
	
	
// UartSendDataDMAtest01();
//	IWDG_Feed();
}
