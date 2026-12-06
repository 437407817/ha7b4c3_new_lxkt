#ifndef __BSP_IO_OUTPUT_H
#define	__BSP_IO_OUTPUT_H

#include "./stm32_FH_xxx_hal.h"

//引脚定义
/*******************************************************/
//R 红色灯
#define LED1_PIN                  GPIO_PIN_1                 
#define LED1_GPIO_PORT            GPIOA                      
#define LED1_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOA_CLK_ENABLE()

//G 绿色灯
#define LED2_PIN                  GPIO_PIN_2                 
#define LED2_GPIO_PORT            GPIOA                      
#define LED2_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOA_CLK_ENABLE()

//B 蓝色灯
#define LED3_PIN                  GPIO_PIN_2                 
#define LED3_GPIO_PORT            GPIOH                       
#define LED3_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOH_CLK_ENABLE()

//小指示灯
#define LED4_PIN                  GPIO_PIN_3                 
#define LED4_GPIO_PORT            GPIOH                       
#define LED4_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOH_CLK_ENABLE()
/************************************************************/


//R 红色灯
#define LED1_BOARD_PIN                  GPIO_PIN_13                 
#define LED1_BOARD_GPIO_PORT            GPIOG                      
#define LED1_BOARD_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOG_CLK_ENABLE()

//G 绿色灯
#define LED2_BOARD_PIN                  GPIO_PIN_12                 
#define LED2_BOARD_GPIO_PORT            GPIOG                      
#define LED2_BOARD_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOG_CLK_ENABLE()

//B 蓝色灯
#define LED3_BOARD_PIN                  GPIO_PIN_11                 
#define LED3_BOARD_GPIO_PORT            GPIOG                       
#define LED3_BOARD_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOG_CLK_ENABLE()

//小指示灯
#define LED4_BOARD_PIN                  GPIO_PIN_10                 
#define LED4_BOARD_GPIO_PORT            GPIOG                       
#define LED4_BOARD_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOG_CLK_ENABLE()

//小指示灯
#define LED5_BOARD_PIN                  GPIO_PIN_9                 
#define LED5_BOARD_GPIO_PORT            GPIOG                       
#define LED5_BOARD_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOG_CLK_ENABLE()



//代码里宏定义示例
#define FAN1_PIN        						GPIO_PIN_15
#define FAN1_GPIO_PORT  						GPIOE
#define FAN1_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOE_CLK_ENABLE()

#define FAN2_PIN        						GPIO_PIN_10
#define FAN2_GPIO_PORT  						GPIOB
#define FAN2_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOB_CLK_ENABLE()

#define FAN3_PIN        						GPIO_PIN_11
#define FAN3_GPIO_PORT  						GPIOB
#define FAN3_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOB_CLK_ENABLE()

#define FAN4_PIN        						GPIO_PIN_6
#define FAN4_GPIO_PORT  						GPIOH
#define FAN4_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOH_CLK_ENABLE()


//#define TurnFan1_ON()    do{HAL_GPIO_WritePin(FAN1_GPIO_PORT, FAN1_PIN, GPIO_PIN_SET);}while(0)
//#define TurnFan1_OFF()   do{HAL_GPIO_WritePin(FAN1_GPIO_PORT, FAN1_PIN, GPIO_PIN_RESET);}while(0)

//#define TurnFan2_ON()    do{HAL_GPIO_WritePin(FAN2_GPIO_PORT, FAN2_PIN, GPIO_PIN_SET);}while(0)
//#define TurnFan2_OFF()   do{HAL_GPIO_WritePin(FAN2_GPIO_PORT, FAN2_PIN, GPIO_PIN_RESET);}while(0)

//#define TurnFan3_ON()    do{HAL_GPIO_WritePin(FAN3_GPIO_PORT, FAN3_PIN, GPIO_PIN_SET);}while(0)
//#define TurnFan3_OFF()   do{HAL_GPIO_WritePin(FAN3_GPIO_PORT, FAN3_PIN, GPIO_PIN_RESET);}while(0)

//#define TurnFan4_ON()    do{HAL_GPIO_WritePin(FAN4_GPIO_PORT, FAN4_PIN, GPIO_PIN_SET);}while(0)
//#define TurnFan4_OFF()   do{HAL_GPIO_WritePin(FAN4_GPIO_PORT, FAN4_PIN, GPIO_PIN_RESET);}while(0)

//#define TurnFan_ON		TurnFan1_ON();TurnFan2_ON();TurnFan3_ON();TurnFan4_ON()
//#define TurnFan_OFF		TurnFan1_OFF();TurnFan2_OFF();TurnFan3_OFF();TurnFan4_OFF()









#define RE1_PIN        						GPIO_PIN_2
#define RE1_GPIO_PORT  						GPIOI
#define RE1_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOI_CLK_ENABLE()

#define RE2_PIN        						GPIO_PIN_1
#define RE2_GPIO_PORT  						GPIOI
#define RE2_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOD_CLK_ENABLE()

#define RE3_PIN        						GPIO_PIN_0
#define RE3_GPIO_PORT  						GPIOI
#define RE3_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOI_CLK_ENABLE()

#define RE4_PIN        						GPIO_PIN_15
#define RE4_GPIO_PORT  						GPIOH
#define RE4_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOH_CLK_ENABLE()


#define IO485_1_PIN        						GPIO_PIN_9
#define IO485_1_GPIO_PORT  						GPIOB
#define IO485_1_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOB_CLK_ENABLE()




#define IO485_2_PIN        						GPIO_PIN_5
#define IO485_2_GPIO_PORT  						GPIOI
#define IO485_2_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOI_CLK_ENABLE()





#define IO485_3_PIN        						GPIO_PIN_4
#define IO485_3_GPIO_PORT  						GPIOI
#define IO485_3_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOI_CLK_ENABLE()


#define IO485_4_PIN        						GPIO_PIN_6
#define IO485_4_GPIO_PORT  						GPIOI
#define IO485_4_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOI_CLK_ENABLE()


#define IO485_5_PIN        						GPIO_PIN_15
#define IO485_5_GPIO_PORT  						GPIOG
#define IO485_5_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOG_CLK_ENABLE()







/** 控制LED灯亮灭的宏，
	* LED低电平亮，设置ON=0，OFF=1
	* 若LED高电平亮，把宏设置成ON=1 ，OFF=0 即可
	*/
#define ON  GPIO_PIN_RESET
#define OFF GPIO_PIN_SET

/* 带参宏，可以像内联函数一样使用 */
#define LED1(a)	HAL_GPIO_WritePin(LED1_GPIO_PORT,LED1_PIN,a)


#define LED2(a)	HAL_GPIO_WritePin(LED2_GPIO_PORT,LED2_PIN,a)


#define LED3(a)	HAL_GPIO_WritePin(LED2_GPIO_PORT,LED3_PIN,a)


#define LED4(a)	HAL_GPIO_WritePin(LED4_GPIO_PORT,LED4_PIN,a)


/* 直接操作寄存器的方法控制IO */
//#define	digitalHi(p,i)			{p->BSRR=i;}			  //设置为高电平		
//#define digitalLo(p,i)			{p->BSRR=(uint32_t)i << 16;}				//输出低电平
//#define digitalToggle(p,i)		{p->ODR ^=i;}			//输出反转状态


/* 定义控制IO的宏 */
#define LED1_TOGGLE		HAL_GPIO_TogglePin(LED1_GPIO_PORT,LED1_PIN)
#define LED1_OFF		HAL_GPIO_WritePin(LED1_GPIO_PORT, LED1_PIN, GPIO_PIN_SET)//digitalHi(LED1_GPIO_PORT,LED1_PIN)
#define LED1_ON			HAL_GPIO_WritePin(LED1_GPIO_PORT, LED1_PIN, GPIO_PIN_RESET) //digitalLo(LED1_GPIO_PORT,LED1_PIN)

#define LED2_TOGGLE		HAL_GPIO_TogglePin(LED2_GPIO_PORT,LED2_PIN)
#define LED2_OFF		HAL_GPIO_WritePin(LED2_GPIO_PORT, LED2_PIN, GPIO_PIN_SET)
#define LED2_ON			HAL_GPIO_WritePin(LED2_GPIO_PORT, LED2_PIN, GPIO_PIN_RESET)

#define LED3_TOGGLE		HAL_GPIO_TogglePin(LED3_GPIO_PORT,LED3_PIN)
#define LED3_OFF		HAL_GPIO_WritePin(LED3_GPIO_PORT, LED3_PIN, GPIO_PIN_SET)
#define LED3_ON			HAL_GPIO_WritePin(LED3_GPIO_PORT, LED3_PIN, GPIO_PIN_RESET)

#define LED4_TOGGLE		digitalToggle(LED4_GPIO_PORT,LED4_PIN)
#define LED4_OFF		HAL_GPIO_WritePin(LED4_GPIO_PORT, LED4_PIN, GPIO_PIN_SET)
#define LED4_ON			HAL_GPIO_WritePin(LED4_GPIO_PORT, LED4_PIN, GPIO_PIN_RESET)






//void Turnled_ON(uint8_t led_no);
//void Turnled_OFF(uint8_t led_no);
//void turnOffAllLights(void);

//uint8_t GetLedState(uint8_t led_no);





/* 基本混色，后面高级用法使用PWM可混出全彩颜色,且效果更好 */
//#define Turnled_OFF(X)   TM_SE_X_OFF(X) 
//#define Turnled_ON(X)   TM_SE_X_ON(X) 






void IO_LED_GPIO_Config(void);
void OUT_Io_GPIO_Config(void);


void Test_Led_RunningWater(void);

#endif /* __LED_H */






