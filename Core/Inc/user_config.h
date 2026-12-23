/**
  ******************************************************************************
  * @file    SysTick/TimeBase/main.h 
  * @author  MCD Application Team
  * @version V3.6.0
  * @date    20-September-2021
  * @brief   Header for main.c module
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2011 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USER_CONFIG_H
#define __USER_CONFIG_H

/* Includes ------------------------------------------------------------------*/
//#include "FreeRTOSConfig.h" 
//#include "freerotspro.h" 




#define USE_FREERTOS                    0 //¿ªÆôfreertos


/* Exported types ------------------------------------------------------------*/
#if  USE_FREERTOS  

#define USE_OS  1
#endif



#define USE_LVGL 0


#ifndef USE_OS
#define USE_OS  0
#define USE_LVGL_OS 0
#else

#define USE_LVGL_OS 0
#endif


#define USE_UART_DMA 0
#define USE_UART_DMA_RX 0
#define USE_UART_DMA_TX 0


#if USE_OS
#define USE_LETTER_SHELL 1
#else
#define USE_LETTER_SHELL 1
#endif



#define USE_SERIAL_IT 0




#if (USE_LETTER_SHELL)
#define USE_SHELL 1
#else
#define USE_SHELL 0
#endif




#define USE_TOUCH_IIC 0



/* ==================== 迪文屏 / COM06 协议统一最大帧长基准 ==================== */
/* 以后只需修改这一个数值（建议为 32 的整数倍，且 >= 实际最大整帧长度） */
#define COM06_UNIFIED_FRAME_MAX_LEN     (256U)

#define COM06_UNIFIED_SEND_MAX_LEN     (256U)


//为什么128以上可以，而64往下就不行
#define COM01_UNIFIED_FRAME_MAX_LEN     (128U)
#define COM01_UNIFIED_SEND_MAX_LEN     (128U)
//#define HAL_GPIO_MODULE_ENABLED
//#define HAL_I2C_MODULE_ENABLED






/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */


#endif /* __USER_CONFIG_H */

