/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    dma.c
  * @brief   This file provides code for the configuration
  *          of all the requested memory to memory DMA transfers.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/

#include "./usart/bsp_usart_common_dma.h"
#include "./sys/sysio.h"
#include "./io/bsp_io_output.h"  
#define DEBUG_DmaUsartPrint 0

//  #include "./usart/bsp_usart.h"
/* USER CODE BEGIN 0 */
DMA_HandleTypeDef hdma_usartx_COM01_rx;
DMA_HandleTypeDef hdma_usartx_COM01_tx;

DMA_HandleTypeDef hdma_usartx_COM02_rx;
DMA_HandleTypeDef hdma_usartx_COM02_tx;

DMA_HandleTypeDef hdma_usartx_COM03_rx;
DMA_HandleTypeDef hdma_usartx_COM03_tx;

DMA_HandleTypeDef hdma_usartx_COM04_rx;
DMA_HandleTypeDef hdma_usartx_COM04_tx;

DMA_HandleTypeDef hdma_usartx_COM05_rx;
DMA_HandleTypeDef hdma_usartx_COM05_tx;

DMA_HandleTypeDef hdma_usartx_COM06_rx;
DMA_HandleTypeDef hdma_usartx_COM06_tx;
//extern UART_HandleTypeDef huart_DMA_Handle;

__ALIGNED(32) static uint8_t COM01_ringBuf[MAX_RING_BUFF_COM01_SIZE];
__ALIGNED(32) static uint8_t COM01_rcvBuf[MAX_BUF_COM01_R_SIZE];
STR_RCV_DMA_que_data RcvDmaQue_COM01_Data={0};


__ALIGNED(32) static uint8_t COM02_ringBuf[MAX_RING_BUFF_COM02_SIZE];
__ALIGNED(32) static uint8_t COM02_rcvBuf[MAX_BUF_COM02_R_SIZE];
STR_RCV_DMA_que_data RcvDmaQue_COM02_Data={0};


__ALIGNED(32) static uint8_t COM03_ringBuf[MAX_RING_BUFF_COM03_SIZE];
__ALIGNED(32) static uint8_t COM03_rcvBuf[MAX_BUF_COM03_R_SIZE];
STR_RCV_DMA_que_data RcvDmaQue_COM03_Data={0};


__ALIGNED(32) static uint8_t COM04_ringBuf[MAX_RING_BUFF_COM04_SIZE];
__ALIGNED(32) static uint8_t COM04_rcvBuf[MAX_BUF_COM04_R_SIZE];
STR_RCV_DMA_que_data RcvDmaQue_COM04_Data={0};


__ALIGNED(32) static uint8_t COM05_ringBuf[MAX_RING_BUFF_COM05_SIZE];
__ALIGNED(32) static uint8_t COM05_rcvBuf[MAX_BUF_COM05_R_SIZE];
STR_RCV_DMA_que_data RcvDmaQue_COM05_Data={0};


__ALIGNED(32) static uint8_t COM06_ringBuf[MAX_RING_BUFF_COM06_SIZE];
__ALIGNED(32) static uint8_t COM06_rcvBuf[MAX_BUF_COM06_R_SIZE];
STR_RCV_DMA_que_data RcvDmaQue_COM06_Data={0};


__ALIGNED(32) static uint8_t s_com01TxBuf[q_QUEUE_NODE_DATA_LEN_GROUP_1];
__ALIGNED(32) static uint8_t s_com02TxBuf[q_QUEUE_NODE_DATA_LEN_GROUP_2];
__ALIGNED(32) static uint8_t s_com03TxBuf[q_QUEUE_NODE_DATA_LEN_GROUP_3];
__ALIGNED(32) static uint8_t s_com04TxBuf[q_QUEUE_NODE_DATA_LEN_GROUP_4];
__ALIGNED(32) static uint8_t s_com05TxBuf[q_QUEUE_NODE_DATA_LEN_GROUP_5];
__ALIGNED(32) static uint8_t s_com06TxBuf[q_QUEUE_NODE_DATA_LEN_GROUP_6]; /* 可按需改成宏或更大值，装得下 184 字节即可 */



//STR_RCV_DMA_que_data Rcv_Common_DmaQueData_Com1;


// 修改缓冲区定义，增加对齐属性
//void USART_RX_DMA_SEGGERprint_OneByte(void);

	#if USE_OS
#include "FreeRTOS.h"	
#include "semphr.h"
extern SemaphoreHandle_t g_com_uart_send_sem;
//extern SemaphoreHandle_t g_com_nextdata_send_sem;
extern __IO uint32_t NowUse_rtos;
	#endif

static void UartDmaTxPreStart_COMMON_COM01_485TxMode(void)
{
    COMMON_COM01_RS485_ENTER_TX;
//	SYSTEM_INFO("Tx-COM01");
}
/**
 * @brief DMA发送完成回调：485切换为接收模式
 * @note 运行在DMA中断上下文，禁止HAL_Delay、printf/SYSTEM_INFO
 */
static void UartDmaTxComplete_COMMON_COM01_485SwitchRx(void)
{
	COMMON_COM01_RS485_ENTER_RX;   //DE/RE拉低，进入接收模式
//	SYSTEM_INFO("Rx-COM01");
}


str_DMA_usart_send GV_usartdmaCOMMON_COM01_Send = {
		.send_data = s_com01TxBuf,
    .send_buf_max_len = sizeof(s_com01TxBuf),
    .uart_tx_justSaveOver = 0,  // 初始化为未保存完成
    .uart_tx_thisdatas_sendover = 0,      // 初始化为未发送完成
    .read_out_len = 0,          // 初始读取长度为0
    .daret = 0,                 // 按需初始化（根据实际用途设值）
    .complete_timeout = TX_WAITTING_TIMEOUT,   // 超时阈值3000ms（可按需调整）
    .current_time = 0,          // 初始时间设0（后续用HAL_GetTick()更新）
    .last_tx_complete_time = 0,  // 初始无上次触发时间
			//====绑定485发送完成切接收回调====
		 .pTxPreStartCallback  = UartDmaTxPreStart_COMMON_COM01_485TxMode,
	.pTxCpltCallback = UartDmaTxComplete_COMMON_COM01_485SwitchRx,
};

static void UartDmaTxPreStart_COMMON_COM02_485TxMode(void)
{
    COMMON_COM02_RS485_ENTER_TX;
//		SYSTEM_INFO("Tx-COM02");
}
static void UartDmaTxComplete_COMMON_COM02_485SwitchRx(void)
{
	COMMON_COM02_RS485_ENTER_RX;   //DE/RE拉低，进入接收模式
//		SYSTEM_INFO("Rx-COM02");
}

str_DMA_usart_send GV_usartdmaCOMMON_COM02_Send = {
    		.send_data = s_com02TxBuf,
    .send_buf_max_len = sizeof(s_com02TxBuf),
    .uart_tx_justSaveOver = 0,  // 初始化为未保存完成
    .uart_tx_thisdatas_sendover = 0,      // 初始化为未发送完成
    .read_out_len = 0,          // 初始读取长度为0
    .daret = 0,                 // 按需初始化（根据实际用途设值）
    .complete_timeout = TX_WAITTING_TIMEOUT,   // 超时阈值3000ms（可按需调整）
    .current_time = 0,          // 初始时间设0（后续用HAL_GetTick()更新）
    .last_tx_complete_time = 0,  // 初始无上次触发时间
				 .pTxPreStartCallback  = UartDmaTxPreStart_COMMON_COM02_485TxMode,
			.pTxCpltCallback = UartDmaTxComplete_COMMON_COM02_485SwitchRx,
};

static void UartDmaTxPreStart_COMMON_COM03_485TxMode(void)
{
    COMMON_COM03_RS485_ENTER_TX;
}
static void UartDmaTxComplete_COMMON_COM03_485SwitchRx(void)
{
	COMMON_COM03_RS485_ENTER_RX;   //DE/RE拉低，进入接收模式
}
str_DMA_usart_send GV_usartdmaCOMMON_COM03_Send = {
		.send_data = s_com03TxBuf,
    .send_buf_max_len = sizeof(s_com03TxBuf),
    .uart_tx_justSaveOver = 0,  // 初始化为未保存完成
    .uart_tx_thisdatas_sendover = 0,      // 初始化为未发送完成
    .read_out_len = 0,          // 初始读取长度为0
    .daret = 0,                 // 按需初始化（根据实际用途设值）
    .complete_timeout = TX_WAITTING_TIMEOUT,   // 超时阈值3000ms（可按需调整）
    .current_time = 0,          // 初始时间设0（后续用HAL_GetTick()更新）
    .last_tx_complete_time = 0 , // 初始无上次触发时间
				 .pTxPreStartCallback  = UartDmaTxPreStart_COMMON_COM03_485TxMode,
			.pTxCpltCallback = UartDmaTxComplete_COMMON_COM03_485SwitchRx,
};

static void UartDmaTxPreStart_COMMON_COM04_485TxMode(void)
{
    COMMON_COM04_RS485_ENTER_TX;
}
static void UartDmaTxComplete_COMMON_COM04_485SwitchRx(void)
{
	COMMON_COM04_RS485_ENTER_RX;   //DE/RE拉低，进入接收模式
}
str_DMA_usart_send GV_usartdmaCOMMON_COM04_Send = {
		.send_data = s_com04TxBuf,
    .send_buf_max_len = sizeof(s_com04TxBuf),
    .uart_tx_justSaveOver = 0,  // 初始化为未保存完成
    .uart_tx_thisdatas_sendover = 0,      // 初始化为未发送完成
    .read_out_len = 0,          // 初始读取长度为0
    .daret = 0,                 // 按需初始化（根据实际用途设值）
    .complete_timeout = TX_WAITTING_TIMEOUT,   // 超时阈值3000ms（可按需调整）
    .current_time = 0,          // 初始时间设0（后续用HAL_GetTick()更新）
    .last_tx_complete_time = 0,  // 初始无上次触发时间
				 .pTxPreStartCallback  = UartDmaTxPreStart_COMMON_COM04_485TxMode,
					.pTxCpltCallback = UartDmaTxComplete_COMMON_COM04_485SwitchRx,
};

static void UartDmaTxPreStart_COMMON_COM05_485TxMode(void)
{
    COMMON_COM05_RS485_ENTER_TX;
}
static void UartDmaTxComplete_COMMON_COM05_485SwitchRx(void)
{
	COMMON_COM05_RS485_ENTER_RX;   //DE/RE拉低，进入接收模式
}
str_DMA_usart_send GV_usartdmaCOMMON_COM05_Send = {
		.send_data = s_com05TxBuf,
    .send_buf_max_len = sizeof(s_com05TxBuf),
    .uart_tx_justSaveOver = 0,  // 初始化为未保存完成
    .uart_tx_thisdatas_sendover = 0,      // 初始化为未发送完成
    .read_out_len = 0,          // 初始读取长度为0
    .daret = 0,                 // 按需初始化（根据实际用途设值）
    .complete_timeout = TX_WAITTING_TIMEOUT,   // 超时阈值3000ms（可按需调整）
    .current_time = 0,          // 初始时间设0（后续用HAL_GetTick()更新）
    .last_tx_complete_time = 0,  // 初始无上次触发时间
								 .pTxPreStartCallback  = UartDmaTxPreStart_COMMON_COM05_485TxMode,
					.pTxCpltCallback = UartDmaTxComplete_COMMON_COM05_485SwitchRx,	
};



str_DMA_usart_send GV_usartdmaCOMMON_COM06_Send = {
		.send_data = s_com06TxBuf,
    .send_buf_max_len = sizeof(s_com06TxBuf),
    .uart_tx_justSaveOver = 0,  // 初始化为未保存完成
    .uart_tx_thisdatas_sendover = 0,      // 初始化为未发送完成
    .read_out_len = 0,          // 初始读取长度为0
    .daret = 0,                 // 按需初始化（根据实际用途设值）
    .complete_timeout = TX_WAITTING_TIMEOUT,   // 超时阈值3000ms（可按需调整）
    .current_time = 0,          // 初始时间设0（后续用HAL_GetTick()更新）
    .last_tx_complete_time = 0  // 初始无上次触发时间
};








//static uint8_t g_rcvDataBuf[MAX_BUF_R_SIZE];
//static uint8_t received_data_len = 0;

// 定义环形缓冲区大小（根据需求调整，此处设为128字节）


void USARTx_COMMON_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();
  __HAL_RCC_DMA2_CLK_ENABLE();
  /* DMA interrupt init */
  /* DMA2_Stream2_IRQn interrupt configuration */
//  HAL_NVIC_SetPriority(DMA2_Stream2_IRQn, 2, 0);
//  HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);
//  /* DMA2_Stream7_IRQn interrupt configuration */
//  HAL_NVIC_SetPriority(DMA2_Stream7_IRQn, 2, 0);
//  HAL_NVIC_EnableIRQ(DMA2_Stream7_IRQn);

}

/**
 * @brief  USART TX DMA通用配置函数
 * @param  uartHandle:    串口句柄指针 &huart1 / &huart4
 * @param  dmaInstance:   DMA流实例，如 DMA1_Stream0
 * @param  dmaIrq:        DMA中断号，如 DMA1_Stream0_IRQn
 * @param  dmaRequest:    DMA请求ID，DMA_REQUEST_USART1_TX / DMA_REQUEST_UART4_TX
 * @note   hdma_usartx_COM1_tx 调用外部DMA句柄变量，调用前注意DeInit释放
 */
void USART_TX_DMA_COMMON_Config(UART_HandleTypeDef* uartHandle,
                         DMA_Stream_TypeDef* dmaInstance,
                         IRQn_Type dmaIrq,
                         uint32_t dmaRequest,
                         DMA_HandleTypeDef* hdma)
{
    hdma->Instance = dmaInstance;
    hdma->Init.Request = dmaRequest;
    hdma->Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma->Init.PeriphInc = DMA_PINC_DISABLE;
    hdma->Init.MemInc = DMA_MINC_ENABLE;
    hdma->Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma->Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma->Init.Mode = DMA_NORMAL;
    hdma->Init.Priority = DMA_PRIORITY_MEDIUM;
    hdma->Init.FIFOMode = DMA_FIFOMODE_DISABLE;

    if (HAL_DMA_Init(hdma) != HAL_OK)
    {
        Error_Handler();
    }
    __HAL_LINKDMA(uartHandle, hdmatx, *hdma);

    // 开启传输完成、传输错误中断
    __HAL_DMA_ENABLE_IT(hdma, DMA_IT_TC | DMA_IT_TE);

    HAL_NVIC_SetPriority(dmaIrq, 2, 0);
    HAL_NVIC_EnableIRQ(dmaIrq);
}


/**
 * @brief  UART RX DMA通用配置函数
 * @param  uartHandle:    串口句柄指针 &huart1 / &huart4
 * @param  dmaInstance:   DMA流实例，如 DMA1_Stream1
 * @param  dmaIrq:        DMA中断号，如 DMA1_Stream1_IRQn
 * @param  dmaRequest:    DMA请求ID，DMA_REQUEST_USART1_RX / DMA_REQUEST_UART4_RX
 * @param  hdma:          DMA接收句柄指针
 */
void USART_RX_DMA_COMMON_Config(UART_HandleTypeDef* uartHandle,
                                DMA_Stream_TypeDef* dmaInstance,
                                IRQn_Type dmaIrq,
                                uint32_t dmaRequest,
                                DMA_HandleTypeDef* hdma)
{
    hdma->Instance = dmaInstance;
    hdma->Init.Request = dmaRequest;
    hdma->Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma->Init.PeriphInc = DMA_PINC_DISABLE;
    hdma->Init.MemInc = DMA_MINC_ENABLE;
    hdma->Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma->Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma->Init.Mode = DMA_NORMAL;
    hdma->Init.Priority = DMA_PRIORITY_LOW;
    hdma->Init.FIFOMode = DMA_FIFOMODE_DISABLE;

    if (HAL_DMA_Init(hdma) != HAL_OK)
    {
        Error_Handler();
    }

    __HAL_LINKDMA(uartHandle, hdmarx, *hdma);

    HAL_NVIC_SetPriority(dmaIrq, 2, 0);
    HAL_NVIC_EnableIRQ(dmaIrq);
}








#if USE_OS
extern SemaphoreHandle_t uart_send_res_sem;
#endif


////DMA传输完成自动调用（发送）
//void HAL_USARTx_DMA_TxCpltCallback(void) {


//      GV_usartdmaSend.uart_tx_thisdatas_sendover  = 1;  // 全部发送完成
//	
////SYSTEM_DEBUG("TX Callback \n");
//		
//	
//	#if USE_OS
//	    // 必须：判断信号量是否有效
//    if(uart_send_res_sem != NULL)
//    {
//        // 【中断上下文 专用】释放二值信号量 / 计数信号量
//        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

//        xSemaphoreGiveFromISR( uart_send_res_sem, &xHigherPriorityTaskWoken);

//        // 强制任务切换（必须加）
//        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
//    }
//	#endif
//	
//  
//}


/**
 * @brief DMA发送完成业务处理，提取原 HAL_USARTx_DMA_TxCpltCallback 逻辑
 * @param pDmaSendCtrl 发送控制结构体指针 str_DMA_usart_send*
 * @param uart_sem     RTOS信号量句柄，不需要RTOS传NULL
 */
void UART_COMMON_DmaTxCpltProcess(str_DMA_usart_send *pDmaSendCtrl)
{
    if(pDmaSendCtrl == NULL)
    {
        return;
    }

    pDmaSendCtrl->uart_tx_thisdatas_sendover  = 1;  // 当前帧发送完成
//	SYSTEM_DEBUG("TX Callback \n");
    // 如果注册了回调函数，则执行回调（中断上下文！）
    if(pDmaSendCtrl->pTxCpltCallback != NULL)
    {
        pDmaSendCtrl->pTxCpltCallback();
    }
}


/*
 * HAL库原生回调，固定原型，不能修改参数；
 * 根据huart实例，分发到上面通用处理函数，传入对应串口的发送控制结构体与信号量
 */

void HAL_UART_COMMON_TxCpltCallback(UART_HandleTypeDef *huart)
{
#if USE_OS
    // 如果每个串口独立信号量，这里替换为对应串口信号量；共用就继续 uart_send_res_sem
#endif

	#if USE_COM01_COM485_FUN
    if(huart->Instance == DMA_COM01_USARTx)
    {
        UART_COMMON_DmaTxCpltProcess(&GV_usartdmaCOMMON_COM01_Send);
//			SYSTEM_INFO("8*");
    }
		
		#endif
	
		#if USE_COM02_COM485_FUN
		 
		if(huart->Instance == DMA_COM02_USARTx)
    {
        UART_COMMON_DmaTxCpltProcess(&GV_usartdmaCOMMON_COM02_Send);
//			SYSTEM_INFO("8*");
    }
		#endif
		#if USE_COM03_COM485_FUN
		 if(huart->Instance == DMA_COM03_USARTx)
    {
        UART_COMMON_DmaTxCpltProcess(&GV_usartdmaCOMMON_COM03_Send);
//			SYSTEM_INFO("8*");
    }
		#endif
		#if USE_COM04_COM485_FUN
		
		if(huart->Instance == DMA_COM04_USARTx)
    {
        UART_COMMON_DmaTxCpltProcess(&GV_usartdmaCOMMON_COM04_Send);
//			SYSTEM_INFO("8*");
    }
				#endif
		#if USE_COM05_COM485_FUN
		 if(huart->Instance == DMA_COM05_USARTx)
    {
        UART_COMMON_DmaTxCpltProcess(&GV_usartdmaCOMMON_COM05_Send);
//			SYSTEM_INFO("8*");
    }
		#endif
		#if USE_COM06_COM485_FUN
		
		if(huart->Instance == DMA_COM06_USARTx)
    {
        UART_COMMON_DmaTxCpltProcess(&GV_usartdmaCOMMON_COM06_Send);
//			SYSTEM_INFO("8*");
    }
				#endif		
//    else if(huart->Instance == UART4)
//    {
//        UART_COMMON_DmaTxCpltProcess(&g_uart4_dmaSendCtrl);
//    }
}





// RingBuffer_t g_uartRingBuf;
// uint8_t g_ringBufData[MAX_RING_BUFF_SIZE];
// uint8_t enableDmaTx,
//                                   uint8_t enableRxneIt,

/**
 * @brief  UART TX+RX DMA一体化通用配置
 * @param  uartHandle        串口句柄指针 &huart1 / &huart4
 * @param  dmaTxInstance     TX DMA流实例，如 DMA1_Stream0
 * @param  dmaTxIrq          TX DMA中断号，如 DMA1_Stream0_IRQn
 * @param  dmaTxRequest      TX DMA请求 ID，DMA_REQUEST_USART1_TX / DMA_REQUEST_UART4_TX
 * @param  hdmaTx            TX DMA句柄指针
 * @param  dmaRxInstance     RX DMA流实例，如 DMA1_Stream1
 * @param  dmaRxIrq          RX DMA中断号，如 DMA1_Stream1_IRQn
 * @param  dmaRxRequest      RX DMA请求 ID，DMA_REQUEST_USART1_RX / DMA_REQUEST_UART4_RX
 * @param  hdmaRx            RX DMA句柄指针
 * @param  usartIrq          串口自身中断号，USART1_IRQn / UART4_IRQn
 *
 * @param  queue             环形队列句柄指针 QueueType_t*
 * @param  ringBuf           环形队列底层buffer uint8_t*
 * @param  ringBufSize       环形队列长度
 * @param  dmaRcvBuf         DMA接收缓冲区指针 uint8_t*
 * @param  dmaRcvBufSize     DMA接收缓冲区长度
 */
void USART_TX_RX_DMA_COMMON_Config2(UART_HandleTypeDef* uartHandle,
                                   DMA_Stream_TypeDef* dmaTxInstance,
                                   IRQn_Type dmaTxIrq,
                                   uint32_t dmaTxRequest,
                                   DMA_HandleTypeDef* hdmaTx,
                                   uint8_t enableDmaTx,

                                   DMA_Stream_TypeDef* dmaRxInstance,
                                   IRQn_Type dmaRxIrq,
                                   uint32_t dmaRxRequest,
                                   DMA_HandleTypeDef* hdmaRx,
                                   uint8_t enableDmaRx,

                                   IRQn_Type usartIrq,

                                   QueueType_t *queue,
                                   uint8_t *ringBuf,
                                   uint32_t ringBufSize,

                                   uint8_t *dmaRcvBuf,
                                   uint32_t dmaRcvBufSize)
{
    // 调用通用TX、RX DMA配置函数
if(enableDmaTx){
		USART_TX_DMA_COMMON_Config(uartHandle, dmaTxInstance, dmaTxIrq, dmaTxRequest, hdmaTx);
}
    
if(enableDmaRx){
    USART_RX_DMA_COMMON_Config(uartHandle, dmaRxInstance, dmaRxIrq, dmaRxRequest, hdmaRx);
	
	#if USE_UART_DMA_RX||1
    // 接收用环形缓冲区初始化（入参传入，不再依赖全局RcvDmaQueData）
    QueueInit(queue, ringBuf, ringBufSize);

    // H7 Cache无效化，DMA接收内存必须做
    SCB_CleanInvalidateDCache_by_Addr((uint32_t *)dmaRcvBuf, dmaRcvBufSize);

    // 开启DMA接收
    HAL_UART_Receive_DMA(uartHandle, dmaRcvBuf, dmaRcvBufSize);

    memset(dmaRcvBuf, 0, dmaRcvBufSize);

    // 清除IDLE标志位
    __HAL_UART_CLEAR_IDLEFLAG(uartHandle);

    // 强制读取ISR、RDR寄存器，清除硬件残留状态
    volatile uint32_t temp_isr = uartHandle->Instance->ISR;
    (void)temp_isr;

    volatile uint32_t temp_rdr = uartHandle->Instance->RDR;
    (void)temp_rdr;

    __HAL_UART_CLEAR_FLAG(uartHandle, UART_FLAG_RXNE);

    // 使能空闲中断 IDLE
    __HAL_UART_ENABLE_IT(uartHandle, UART_IT_IDLE);

    // 串口NVIC配置，使用传入的usartIrq
    HAL_NVIC_SetPriority(usartIrq, 3, 0);
    HAL_NVIC_EnableIRQ(usartIrq);

    HAL_Delay(1); // 关键延时，不可删除
#endif
	
}
	
	

}

void USART_TX_RX_DMA_COMMON_Config(UART_HandleTypeDef* uartHandle,
                                   DMA_Stream_TypeDef* dmaTxInstance,
                                   IRQn_Type dmaTxIrq,
                                   uint32_t dmaTxRequest,
                                   DMA_HandleTypeDef* hdmaTx,
                                   uint8_t enableDmaTx,
                                   DMA_Stream_TypeDef* dmaRxInstance,
                                   IRQn_Type dmaRxIrq,
                                   uint32_t dmaRxRequest,
                                   DMA_HandleTypeDef* hdmaRx,
                                   uint8_t enableDmaRx,
                                   IRQn_Type usartIrq,

                                   //====新增：外部传入两块内存地址与大小====
                                   uint8_t *pExtRingBuf,
                                   uint32_t ringBufSize,
                                   uint8_t *pExtDmaRcvBuf,
                                   uint32_t dmaRcvBufSize,

                                   QueueType_t *queue,
                                   STR_RCV_DMA_que_data *pRcvData)  //传入COM01/COM02的结构体指针
{
    //====================第一步：给结构体指针赋值外部buffer地址====================
    if(pRcvData != NULL)
    {
        pRcvData->g_ringBufData = pExtRingBuf;
        pRcvData->g_rcvDataBuf  = pExtDmaRcvBuf;
        pRcvData->received_data_len = 0U;
    }

    if(enableDmaTx){
		USART_TX_DMA_COMMON_Config(uartHandle, dmaTxInstance, dmaTxIrq, dmaTxRequest, hdmaTx);
    }

    if(enableDmaRx){
        USART_RX_DMA_COMMON_Config(uartHandle, dmaRxInstance, dmaRxIrq, dmaRxRequest, hdmaRx);

        //❗❗❗ QueueInit不再使用结构体内部旧数组，使用外部传进来pExtRingBuf
        QueueInit(queue, pExtRingBuf, ringBufSize);
// Debug code snippet before cache call
SYSTEM_DEBUG("pExtDmaRcvBuf=%p  dmaRcvBufSize=%u\r\n", pExtDmaRcvBuf, (unsigned)dmaRcvBufSize);
if(((uint32_t)pExtDmaRcvBuf & 31U) != 0U)
{
    SYSTEM_DEBUG("!!!Address NOT 32‑byte aligned!!!\r\n");
}

//uint32_t addr = (uint32_t)pExtDmaRcvBuf;
//if(addr >= 0x24000000U && addr < 0x2407FFFFU)
//{
//    SYSTEM_DEBUG("Memory region: D1-SRAM (cacheable)\r\n");
//}
//else if(addr >= 0x30000000U && addr < 0x3004FFFFU)
//{
//    SYSTEM_DEBUG("Memory region: D2-SRAM (cacheable)\r\n");
//}
//else if(addr >= 0x00000000U && addr < 0x0001FFFFU)
//{
//    SYSTEM_DEBUG("Memory region: ITCM — ERROR! Cannot call cache functions!\r\n");
//}
//else if(addr >= 0x20000000U && addr < 0x2001FFFFU)
//{
//    SYSTEM_DEBUG("Memory region: DTCM — ERROR! Cannot call cache functions!\r\n");
//}
//else
//{
//    SYSTEM_DEBUG("Memory region: unknown / peripheral address — WARNING\r\n");
//}



//        SCB_CleanInvalidateDCache_by_Addr((uint32_t *)pExtDmaRcvBuf, dmaRcvBufSize);
		SYSTEM_DEBUG("!!!  1 !!!\r\n");
        HAL_UART_Receive_DMA(uartHandle, pExtDmaRcvBuf, dmaRcvBufSize);
		SYSTEM_DEBUG("!!!  2 !!!\r\n");
        memset(pExtDmaRcvBuf, 0, dmaRcvBufSize);
SYSTEM_DEBUG("!!!  3 !!!\r\n");
        __HAL_UART_CLEAR_IDLEFLAG(uartHandle);
			SYSTEM_DEBUG("!!!  4 !!!\r\n");
        volatile uint32_t temp_isr = uartHandle->Instance->ISR;
        (void)temp_isr;
        volatile uint32_t temp_rdr = uartHandle->Instance->RDR;
        (void)temp_rdr;
				
        __HAL_UART_CLEAR_FLAG(uartHandle, UART_FLAG_RXNE);
        __HAL_UART_ENABLE_IT(uartHandle, UART_IT_IDLE);

        HAL_NVIC_SetPriority(usartIrq, 3, 0);
        HAL_NVIC_EnableIRQ(usartIrq);

SYSTEM_DEBUG("!!!  6 !!!\r\n");
//        HAL_Delay(1);
				
SYSTEM_DEBUG("!!!  7 !!!\r\n");
    }
}



static void RcvDmaQue_SetBuf(STR_RCV_DMA_que_data *pQue,
                             uint8_t *ringBuf,uint32_t ringSize,
                             uint8_t *rcvBuf,uint32_t rcvSize)
{
    pQue->g_ringBufData = ringBuf;
    pQue->g_rcvDataBuf = rcvBuf;
    pQue->received_data_len = 0U;
    QueueInit(&pQue->g_uartRingBuf, ringBuf, ringSize);
}

void USART_COMMON_TX_RX_DMA_ConfigALL(void)
{
//    SYSTEM_DEBUG("DMA_ALL: start\n");
    USARTx_COMMON_DMA_Init();
//    SYSTEM_DEBUG("DMA_ALL: DMA_Init over\n");

#if USE_COM01_COM485_FUN && USE_UART_COMMON_COM01_DMA
//    SYSTEM_DEBUG("DMA_ALL: COM01 start\n");
    RcvDmaQue_SetBuf(&RcvDmaQue_COM01_Data, COM01_ringBuf, MAX_RING_BUFF_COM01_SIZE, COM01_rcvBuf, MAX_BUF_COM01_R_SIZE);
    USART_TX_RX_DMA_COMMON_Config(
        COM01_com485Inst.huart_handle,
        DMA_COM01_STREAMx_TX,
        DMA_COM01_STREAM_IRQ_TX,
        DMA_COM01_REQUEST_USART_TX,
        &hdma_usartx_COM01_tx,
        USE_UART_COMMON_COM01_DMA_TX,
        DMA_COM01_STREAMx_RX,
        DMA_COM01_STREAM_IRQ_RX,
        DMA_COM01_REQUEST_USART_RX,
        &hdma_usartx_COM01_rx,
        USE_UART_COMMON_COM01_DMA_RX,
        USARTx_DMA_COM01_IRQ,
        COM01_ringBuf,
        MAX_RING_BUFF_COM01_SIZE,
        COM01_rcvBuf,
        MAX_BUF_COM01_R_SIZE,
        &RcvDmaQue_COM01_Data.g_uartRingBuf,
        &RcvDmaQue_COM01_Data
    );
//    SYSTEM_DEBUG("DMA_ALL: COM01 over\n");
#endif

#if USE_COM02_COM485_FUN && USE_UART_COMMON_COM02_DMA
//    SYSTEM_DEBUG("DMA_ALL: COM02 start\n");
    RcvDmaQue_SetBuf(&RcvDmaQue_COM02_Data, COM02_ringBuf, MAX_RING_BUFF_COM02_SIZE, COM02_rcvBuf, MAX_BUF_COM02_R_SIZE);
    USART_TX_RX_DMA_COMMON_Config(
        COM02_com485Inst.huart_handle,
        DMA_COM02_STREAMx_TX,
        DMA_COM02_STREAM_IRQ_TX,
        DMA_COM02_REQUEST_USART_TX,
        &hdma_usartx_COM02_tx,
        USE_UART_COMMON_COM02_DMA_TX,
        DMA_COM02_STREAMx_RX,
        DMA_COM02_STREAM_IRQ_RX,
        DMA_COM02_REQUEST_USART_RX,
        &hdma_usartx_COM02_rx,
        USE_UART_COMMON_COM02_DMA_RX,
        USARTx_DMA_COM02_IRQ,
        COM02_ringBuf,
        MAX_RING_BUFF_COM02_SIZE,
        COM02_rcvBuf,
        MAX_BUF_COM02_R_SIZE,
        &RcvDmaQue_COM02_Data.g_uartRingBuf,
        &RcvDmaQue_COM02_Data
    );
//    SYSTEM_DEBUG("DMA_ALL: COM02 over\n");
#endif

#if USE_COM03_COM485_FUN && USE_UART_COMMON_COM03_DMA
//    SYSTEM_DEBUG("DMA_ALL: COM03 start\n");
    RcvDmaQue_SetBuf(&RcvDmaQue_COM03_Data, COM03_ringBuf, MAX_RING_BUFF_COM03_SIZE, COM03_rcvBuf, MAX_BUF_COM03_R_SIZE);
    USART_TX_RX_DMA_COMMON_Config(
        COM03_com485Inst.huart_handle,
        DMA_COM03_STREAMx_TX,
        DMA_COM03_STREAM_IRQ_TX,
        DMA_COM03_REQUEST_USART_TX,
        &hdma_usartx_COM03_tx,
        USE_UART_COMMON_COM03_DMA_TX,
        DMA_COM03_STREAMx_RX,
        DMA_COM03_STREAM_IRQ_RX,
        DMA_COM03_REQUEST_USART_RX,
        &hdma_usartx_COM03_rx,
        USE_UART_COMMON_COM03_DMA_RX,
        USARTx_DMA_COM03_IRQ,
        COM03_ringBuf,
        MAX_RING_BUFF_COM03_SIZE,
        COM03_rcvBuf,
        MAX_BUF_COM03_R_SIZE,
        &RcvDmaQue_COM03_Data.g_uartRingBuf,
        &RcvDmaQue_COM03_Data
    );
//    SYSTEM_DEBUG("DMA_ALL: COM03 over\n");
#endif

#if USE_COM04_COM485_FUN && USE_UART_COMMON_COM04_DMA
//    SYSTEM_DEBUG("DMA_ALL: COM04 start\n");
    RcvDmaQue_SetBuf(&RcvDmaQue_COM04_Data, COM04_ringBuf, MAX_RING_BUFF_COM04_SIZE, COM04_rcvBuf, MAX_BUF_COM04_R_SIZE);
    USART_TX_RX_DMA_COMMON_Config(
        COM04_com485Inst.huart_handle,
        DMA_COM04_STREAMx_TX,
        DMA_COM04_STREAM_IRQ_TX,
        DMA_COM04_REQUEST_USART_TX,
        &hdma_usartx_COM04_tx,
        USE_UART_COMMON_COM04_DMA_TX,
        DMA_COM04_STREAMx_RX,
        DMA_COM04_STREAM_IRQ_RX,
        DMA_COM04_REQUEST_USART_RX,
        &hdma_usartx_COM04_rx,
        USE_UART_COMMON_COM04_DMA_RX,
        USARTx_DMA_COM04_IRQ,
        COM04_ringBuf,
        MAX_RING_BUFF_COM04_SIZE,
        COM04_rcvBuf,
        MAX_BUF_COM04_R_SIZE,
        &RcvDmaQue_COM04_Data.g_uartRingBuf,
        &RcvDmaQue_COM04_Data
    );
//    SYSTEM_DEBUG("DMA_ALL: COM04 over\n");
#endif

#if USE_COM05_COM485_FUN && USE_UART_COMMON_COM05_DMA
//    SYSTEM_DEBUG("DMA_ALL: COM05 start\n");
    RcvDmaQue_SetBuf(&RcvDmaQue_COM05_Data, COM05_ringBuf, MAX_RING_BUFF_COM05_SIZE, COM05_rcvBuf, MAX_BUF_COM05_R_SIZE);
    USART_TX_RX_DMA_COMMON_Config(
        COM05_com485Inst.huart_handle,
        DMA_COM05_STREAMx_TX,
        DMA_COM05_STREAM_IRQ_TX,
        DMA_COM05_REQUEST_USART_TX,
        &hdma_usartx_COM05_tx,
        USE_UART_COMMON_COM05_DMA_TX,
        DMA_COM05_STREAMx_RX,
        DMA_COM05_STREAM_IRQ_RX,
        DMA_COM05_REQUEST_USART_RX,
        &hdma_usartx_COM05_rx,
        USE_UART_COMMON_COM05_DMA_RX,
        USARTx_DMA_COM05_IRQ,
        COM05_ringBuf,
        MAX_RING_BUFF_COM05_SIZE,
        COM05_rcvBuf,
        MAX_BUF_COM05_R_SIZE,
        &RcvDmaQue_COM05_Data.g_uartRingBuf,
        &RcvDmaQue_COM05_Data
    );
//    SYSTEM_DEBUG("DMA_ALL: COM05 over\n");
#endif

//#if USE_COM06_COM485_FUN && USE_UART_COMMON_COM06_DMA
//    SYSTEM_DEBUG("DMA_ALL: COM06 start\n");
//    RcvDmaQue_SetBuf(&RcvDmaQue_COM06_Data, COM06_ringBuf, MAX_RING_BUFF_COM06_SIZE, COM06_rcvBuf, MAX_BUF_COM06_R_SIZE);
//    USART_TX_RX_DMA_COMMON_Config(
//        COM06_com485Inst.huart_handle,
//        DMA_COM06_STREAMx_TX,
//        DMA_COM06_STREAM_IRQ_TX,
//        DMA_COM06_REQUEST_USART_TX,
//        &hdma_usartx_COM06_tx,
//        USE_UART_COMMON_COM06_DMA_TX,
//        DMA_COM06_STREAMx_RX,
//        DMA_COM06_STREAM_IRQ_RX,
//        DMA_COM06_REQUEST_USART_RX,
//        &hdma_usartx_COM06_rx,
//        USE_UART_COMMON_COM06_DMA_RX,
//        USARTx_DMA_COM06_IRQ,
//        COM06_ringBuf,
//        MAX_RING_BUFF_COM06_SIZE,
//        COM06_rcvBuf,
//        MAX_BUF_COM06_R_SIZE,
//        &RcvDmaQue_COM06_Data.g_uartRingBuf,
//        &RcvDmaQue_COM06_Data
//    );
//    SYSTEM_DEBUG("DMA_ALL: COM06 over\n");
//#endif
#if USE_COM06_COM485_FUN && USE_UART_COMMON_COM06_DMA
    SYSTEM_DEBUG("DMA_ALL: COM06 start, huart=%p, rsz=%u, ring=%u\n",
                 COM06_com485Inst.huart_handle,
                 (unsigned)MAX_BUF_COM06_R_SIZE,
                 (unsigned)MAX_RING_BUFF_COM06_SIZE);

    RcvDmaQue_SetBuf(&RcvDmaQue_COM06_Data, COM06_ringBuf, MAX_RING_BUFF_COM06_SIZE, COM06_rcvBuf, MAX_BUF_COM06_R_SIZE);
    SYSTEM_DEBUG("DMA_ALL: COM06 SetBuf ok\n");

    if ((COM06_com485Inst.huart_handle != NULL) && (COM06_com485Inst.huart_handle->Instance != NULL))
    {
			SYSTEM_DEBUG("DMA_ALL: COM06 SetBuf ok2\n");
        USART_TX_RX_DMA_COMMON_Config(
            COM06_com485Inst.huart_handle,
            DMA_COM06_STREAMx_TX,
            DMA_COM06_STREAM_IRQ_TX,
            DMA_COM06_REQUEST_USART_TX,
            &hdma_usartx_COM06_tx,
            USE_UART_COMMON_COM06_DMA_TX,
            DMA_COM06_STREAMx_RX,
            DMA_COM06_STREAM_IRQ_RX,
            DMA_COM06_REQUEST_USART_RX,
            &hdma_usartx_COM06_rx,
            USE_UART_COMMON_COM06_DMA_RX,
            USARTx_DMA_COM06_IRQ,
            COM06_ringBuf,
            MAX_RING_BUFF_COM06_SIZE,
            COM06_rcvBuf,
            MAX_BUF_COM06_R_SIZE,
            &RcvDmaQue_COM06_Data.g_uartRingBuf,
            &RcvDmaQue_COM06_Data
        );
				SYSTEM_DEBUG("DMA_ALL: COM06 SetBuf ok3\n");
    }
    else
    {
        SYSTEM_DEBUG("DMA_ALL: COM06 huart NULL!\n");
    }

    SYSTEM_DEBUG("DMA_ALL: COM06 over\n");
#endif
    SYSTEM_DEBUG("DMA_ALL: before TX_GROUPED_BUFF_init\n");
    P_queue_init_COMMON_TX_GROUPED_BUFF_dma();
    SYSTEM_DEBUG("DMA_ALL: all over\n");
}
///FIRST-----------------------

void USART_COMMON_TX_RX_DMA_ConfigALL2(void){
	
	
	USARTx_COMMON_DMA_Init();
	
#if USE_COM01_COM485_FUN	&& USE_UART_COMMON_COM01_DMA

RcvDmaQue_SetBuf(&RcvDmaQue_COM01_Data, COM01_ringBuf,MAX_RING_BUFF_COM01_SIZE, COM01_rcvBuf,MAX_BUF_COM01_R_SIZE);

USART_TX_RX_DMA_COMMON_Config(
        COM01_com485Inst.huart_handle,
        DMA_COM01_STREAMx_TX,
        DMA_COM01_STREAM_IRQ_TX,
        DMA_COM01_REQUEST_USART_TX,
        &hdma_usartx_COM01_tx,
				USE_UART_COMMON_COM01_DMA_TX,
        DMA_COM01_STREAMx_RX,
        DMA_COM01_STREAM_IRQ_RX,
        DMA_COM01_REQUEST_USART_RX,
        &hdma_usartx_COM01_rx,
				USE_UART_COMMON_COM01_DMA_RX,
        USARTx_DMA_COM01_IRQ,

        //====传入COM01自己的buffer地址与大小====
        COM01_ringBuf,
        MAX_RING_BUFF_COM01_SIZE,
        COM01_rcvBuf,
        MAX_BUF_COM01_R_SIZE,

        &RcvDmaQue_COM01_Data.g_uartRingBuf,
        &RcvDmaQue_COM01_Data   //把COM01的结构体指针传入函数
);
#endif	




#if USE_COM02_COM485_FUN	&& USE_UART_COMMON_COM02_DMA

RcvDmaQue_SetBuf(&RcvDmaQue_COM02_Data, COM02_ringBuf,MAX_RING_BUFF_COM02_SIZE, COM02_rcvBuf,MAX_BUF_COM02_R_SIZE);

USART_TX_RX_DMA_COMMON_Config(
        COM02_com485Inst.huart_handle,
        DMA_COM02_STREAMx_TX,
        DMA_COM02_STREAM_IRQ_TX,
        DMA_COM02_REQUEST_USART_TX,
        &hdma_usartx_COM02_tx,
				USE_UART_COMMON_COM02_DMA_TX,
        DMA_COM02_STREAMx_RX,
        DMA_COM02_STREAM_IRQ_RX,
        DMA_COM02_REQUEST_USART_RX,
        &hdma_usartx_COM02_rx,
				USE_UART_COMMON_COM02_DMA_RX,
        USARTx_DMA_COM02_IRQ,

        //====传入COM02自己的buffer地址与大小====
        COM02_ringBuf,
        MAX_RING_BUFF_COM02_SIZE,
        COM02_rcvBuf,
        MAX_BUF_COM02_R_SIZE,

        &RcvDmaQue_COM02_Data.g_uartRingBuf,
        &RcvDmaQue_COM02_Data   //把COM02的结构体指针传入函数
);
#endif
#if USE_COM03_COM485_FUN && USE_UART_COMMON_COM03_DMA

RcvDmaQue_SetBuf(&RcvDmaQue_COM03_Data, COM03_ringBuf,MAX_RING_BUFF_COM03_SIZE, COM03_rcvBuf,MAX_BUF_COM03_R_SIZE);

USART_TX_RX_DMA_COMMON_Config(
        COM03_com485Inst.huart_handle,
        DMA_COM03_STREAMx_TX,
        DMA_COM03_STREAM_IRQ_TX,
        DMA_COM03_REQUEST_USART_TX,
        &hdma_usartx_COM03_tx,
				USE_UART_COMMON_COM03_DMA_TX,
        DMA_COM03_STREAMx_RX,
        DMA_COM03_STREAM_IRQ_RX,
        DMA_COM03_REQUEST_USART_RX,
        &hdma_usartx_COM03_rx,
				USE_UART_COMMON_COM03_DMA_RX,
        USARTx_DMA_COM03_IRQ,

        //====传入COM03自己的buffer地址与大小====
        COM03_ringBuf,
        MAX_RING_BUFF_COM03_SIZE,
        COM03_rcvBuf,
        MAX_BUF_COM03_R_SIZE,

        &RcvDmaQue_COM03_Data.g_uartRingBuf,
        &RcvDmaQue_COM03_Data   //把COM03的结构体指针传入函数
);
#endif	
#if USE_COM04_COM485_FUN	&& USE_UART_COMMON_COM04_DMA

RcvDmaQue_SetBuf(&RcvDmaQue_COM04_Data, COM04_ringBuf,MAX_RING_BUFF_COM04_SIZE, COM04_rcvBuf,MAX_BUF_COM04_R_SIZE);

USART_TX_RX_DMA_COMMON_Config(
        COM04_com485Inst.huart_handle,
        DMA_COM04_STREAMx_TX,
        DMA_COM04_STREAM_IRQ_TX,
        DMA_COM04_REQUEST_USART_TX,
        &hdma_usartx_COM04_tx,
				USE_UART_COMMON_COM04_DMA_TX,
        DMA_COM04_STREAMx_RX,
        DMA_COM04_STREAM_IRQ_RX,
        DMA_COM04_REQUEST_USART_RX,
        &hdma_usartx_COM04_rx,
				USE_UART_COMMON_COM04_DMA_RX,
        USARTx_DMA_COM04_IRQ,

        //====传入COM04自己的buffer地址与大小====
        COM04_ringBuf,
        MAX_RING_BUFF_COM04_SIZE,
        COM04_rcvBuf,
        MAX_BUF_COM04_R_SIZE,

        &RcvDmaQue_COM04_Data.g_uartRingBuf,
        &RcvDmaQue_COM04_Data   //把COM04的结构体指针传入函数
);
#endif	
#if USE_COM05_COM485_FUN	&& USE_UART_COMMON_COM05_DMA

RcvDmaQue_SetBuf(&RcvDmaQue_COM05_Data, COM05_ringBuf,MAX_RING_BUFF_COM05_SIZE, COM05_rcvBuf,MAX_BUF_COM05_R_SIZE);

USART_TX_RX_DMA_COMMON_Config(
        COM05_com485Inst.huart_handle,
        DMA_COM05_STREAMx_TX,
        DMA_COM05_STREAM_IRQ_TX,
        DMA_COM05_REQUEST_USART_TX,
        &hdma_usartx_COM05_tx,
				USE_UART_COMMON_COM05_DMA_TX,
        DMA_COM05_STREAMx_RX,
        DMA_COM05_STREAM_IRQ_RX,
        DMA_COM05_REQUEST_USART_RX,
        &hdma_usartx_COM05_rx,
				USE_UART_COMMON_COM05_DMA_RX,
        USARTx_DMA_COM05_IRQ,

        //====传入COM05自己的buffer地址与大小====
        COM05_ringBuf,
        MAX_RING_BUFF_COM05_SIZE,
        COM05_rcvBuf,
        MAX_BUF_COM05_R_SIZE,

        &RcvDmaQue_COM05_Data.g_uartRingBuf,
        &RcvDmaQue_COM05_Data   //把COM05的结构体指针传入函数
);
#endif	
#if USE_COM06_COM485_FUN	&& USE_UART_COMMON_COM06_DMA

RcvDmaQue_SetBuf(&RcvDmaQue_COM06_Data, COM06_ringBuf,MAX_RING_BUFF_COM06_SIZE, COM06_rcvBuf,MAX_BUF_COM06_R_SIZE);

USART_TX_RX_DMA_COMMON_Config(
        COM06_com485Inst.huart_handle,
        DMA_COM06_STREAMx_TX,
        DMA_COM06_STREAM_IRQ_TX,
        DMA_COM06_REQUEST_USART_TX,
        &hdma_usartx_COM06_tx,
				USE_UART_COMMON_COM06_DMA_TX,
        DMA_COM06_STREAMx_RX,
        DMA_COM06_STREAM_IRQ_RX,
        DMA_COM06_REQUEST_USART_RX,
        &hdma_usartx_COM06_rx,
				USE_UART_COMMON_COM06_DMA_RX,
        USARTx_DMA_COM06_IRQ,

        //====传入COM06自己的buffer地址与大小====
        COM06_ringBuf,
        MAX_RING_BUFF_COM06_SIZE,
        COM06_rcvBuf,
        MAX_BUF_COM06_R_SIZE,

        &RcvDmaQue_COM06_Data.g_uartRingBuf,
        &RcvDmaQue_COM06_Data   //把COM06的结构体指针传入函数
);
#endif	




P_queue_init_COMMON_TX_GROUPED_BUFF_dma();
}


//void HAL_USARTx_DMA_ErrorCallback(void) {

//    uint32_t error_code = HAL_UART_GetError(&huart_DMA_Handle);  // 获取错误码
//    SYSTEM_DEBUG("UART Error: 0x%lx\n", error_code);  // 打印错误（需重定向printf）
//    // 常见错误：0x04（溢出错误，数据未及时读取导致覆盖）
//  
//}

/**
 * @brief UART DMA错误回调通用处理
 * @param huart 串口句柄指针
 */
void UART_COMMON_DmaErrorProcess(UART_HandleTypeDef *huart)
{
    if(huart == NULL)
    {
        return;
    }
    uint32_t error_code = HAL_UART_GetError(huart);
    SYSTEM_DEBUG("UART Error: 0x%lx\n", error_code);
    // 常见错误：0x04（溢出错误，数据未及时读取导致覆盖）
}


///**
// * @brief HAL库原生错误回调，原型固定不可修改
// */
//void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
//{
//    if(huart->Instance == USART1)
//    {
//        UART_DmaErrorProcess(&huart1);
//    }
//    else if(huart->Instance == UART4)
//    {
//        UART_DmaErrorProcess(&huart4);
//    }
//}







#include "./DataConvert/data_random.h"

#if TEST_COMMON_UsartDMASendSaveAndSend
//(发送)测试发送前保存程序，之后才能从缓冲区取出数据通过dma发送出去
void Test_Usart_DMA_SendSaveFun(void){
uint8_t Senbuff[q_QUEUE_NODE_DATA_LEN_UsartDMAsend] ;
//	fill_data_False_random((char *)Senbuff,20);
//	Senbuff[10]='\0';
//	SYSTEM_DEBUG("ddd =  %d  %d\n",sizeof(Senbuff),strlen((char *)Senbuff));
//	Senbuff[10]='\0';
//	SYSTEM_DEBUG("ddd =  %d  %d\n",sizeof(Senbuff),strlen((char *)Senbuff));
for(uint16_t i=0;i<q_QUEUE_NODE_NUM_UsartDMAsend;i++){
	
fill_data_False_random((char *)Senbuff,QSENDMAXBUFFSIZE);
//SYSTEM_DEBUG("string = %s\n",Senbuff);
	SYSTEM_DEBUG_ARRAY_MESSAGE_HorA(0,Senbuff,QSENDMAXBUFFSIZE,"send string = %s\n",Senbuff);
//	int ret = p_push_data_to_queue2(&q_tx_rx_queue_UsartDMAsend, (char *)Senbuff, sizeof(Senbuff)); // 不含'\0'
	Usart_SendDMA_SaveFun((char *)Senbuff,sizeof(Senbuff));

}
}
#endif



/**
 * @brief  将数据压入发送队列
 * @param pDmaSendCtrl: 发送控制结构体指针
 * @param pTxQueue: 发送队列指针 Q_QueueBuffer*
 * @param Sendbuff: 待发送数据
 * @param buff_len: 数据长度
 */
void Usart_SendDMA_COMMON_SaveFun(str_DMA_usart_send *pDmaSendCtrl,
                           Q_QueueBuffer *pTxQueue,
                           char *Sendbuff,
                           uint16_t buff_len)
{
    if(pDmaSendCtrl == NULL || pTxQueue == NULL)
    {
        return;
    }

    pDmaSendCtrl->dbret = p_push_data_to_queue2(pTxQueue, (char *)Sendbuff, buff_len);
    pDmaSendCtrl->uart_tx_justSaveOver = 1;
    pDmaSendCtrl->uart_tx_alldatas_sendfinish = 0;

#if USE_OS
    //释放信号量
    // if(NowUse_rtos==1){
    //     xSemaphoreGive(g_com_uart_send_sem);
    // }
#endif

#if DEBUG_COMMON_DmaUsartPrint
    if (pDmaSendCtrl->dbret == 1) {
        SYSTEM_DEBUG("p_push_data_to_queue2 full,error\n");
    }
#endif
}







void Usart_SendDMA_COMMON_SendFun(str_DMA_usart_send *pDmaSendCtrl,
                                  Q_QueueBuffer *pTxQueue,
                                  UART_HandleTypeDef *huart_x)
{
    if (pDmaSendCtrl == NULL || pTxQueue == NULL || huart_x == NULL)
    {
        return;
    }

    if (pDmaSendCtrl->send_data == NULL || pDmaSendCtrl->send_buf_max_len == 0U)
    {
        return;
    }

    pDmaSendCtrl->current_time = HAL_GetTick();

    if (pDmaSendCtrl->uart_tx_justSaveOver == 1
        || pDmaSendCtrl->uart_tx_thisdatas_sendover == 1
        || (pDmaSendCtrl->current_time - pDmaSendCtrl->last_tx_complete_time > pDmaSendCtrl->complete_timeout))
    {
        if (pDmaSendCtrl->current_time - pDmaSendCtrl->last_tx_complete_time > pDmaSendCtrl->complete_timeout)
        {
            pDmaSendCtrl->uart_tx_justSaveOver = 0;
#if DEBUG_DmaUsartPrint
            SYSTEM_DEBUG("over time ==:%d\n", pDmaSendCtrl->current_time - pDmaSendCtrl->last_tx_complete_time);
#endif
        }

        pDmaSendCtrl->daret = p_pop_data_from_queue2(pTxQueue,
                                                     (char *)pDmaSendCtrl->send_data,
                                                     pDmaSendCtrl->send_buf_max_len,
                                                     &pDmaSendCtrl->read_out_len);

        if (pDmaSendCtrl->daret == 0)
        {
            pDmaSendCtrl->uart_tx_thisdatas_sendover = 0;

            //========发送前回调：启动DMA发送之前执行========
            if (pDmaSendCtrl->pTxPreStartCallback != NULL)
            {
                pDmaSendCtrl->pTxPreStartCallback();
            }

            if (pDmaSendCtrl->read_out_len > 0U)
            {
                uint32_t alignedAddr = ((uint32_t)pDmaSendCtrl->send_data) & ~31UL;
                uint32_t offset      = ((uint32_t)pDmaSendCtrl->send_data) - alignedAddr;
                int32_t  alignedSize = (int32_t)(((uint32_t)pDmaSendCtrl->read_out_len + offset + 31UL) & ~31UL);

                SCB_CleanDCache_by_Addr((uint32_t *)alignedAddr, alignedSize);
                HAL_UART_Transmit_DMA(huart_x, pDmaSendCtrl->send_data, pDmaSendCtrl->read_out_len);
            }
            else
            {
                pDmaSendCtrl->uart_tx_alldatas_sendfinish = 1;
            }
        }
        else if (pDmaSendCtrl->daret == 1)
        {
#if DEBUG_DmaUsartPrint
            SYSTEM_DEBUG("empty data %d %d %d\n",
                         pDmaSendCtrl->current_time,
                         pDmaSendCtrl->last_tx_complete_time,
                         pDmaSendCtrl->uart_tx_thisdatas_sendover);
#endif
            pDmaSendCtrl->complete_timeout = TX_WAITTING_TIMEOUT;
            pDmaSendCtrl->uart_tx_thisdatas_sendover = 0;
        }
        else if (pDmaSendCtrl->daret == 2)
        {
#if DEBUG_DmaUsartPrint
            SYSTEM_DEBUG("butter too small,cant receive data\n");
#endif
        }

        pDmaSendCtrl->last_tx_complete_time = HAL_GetTick();
    }
}



void Usart_SendDMA_COMMON_SendFun3xxx(str_DMA_usart_send *pDmaSendCtrl,
                                  Q_QueueBuffer *pTxQueue,
                                  UART_HandleTypeDef *huart_x)
{
    if (pDmaSendCtrl == NULL || pTxQueue == NULL || huart_x == NULL)
    {
        return;
    }

    if (pDmaSendCtrl->send_data == NULL || pDmaSendCtrl->send_buf_max_len == 0U)
    {
        return;
    }

    pDmaSendCtrl->current_time = HAL_GetTick();

    if (pDmaSendCtrl->uart_tx_justSaveOver == 1
        || pDmaSendCtrl->uart_tx_thisdatas_sendover == 1
        || (pDmaSendCtrl->current_time - pDmaSendCtrl->last_tx_complete_time > pDmaSendCtrl->complete_timeout))
    {
        if (pDmaSendCtrl->current_time - pDmaSendCtrl->last_tx_complete_time > pDmaSendCtrl->complete_timeout)
        {
            pDmaSendCtrl->uart_tx_justSaveOver = 0;
#if DEBUG_DmaUsartPrint
            SYSTEM_DEBUG("over time ==:%d\n", pDmaSendCtrl->current_time - pDmaSendCtrl->last_tx_complete_time);
#endif
        }

        pDmaSendCtrl->daret = p_pop_data_from_queue2(pTxQueue,
                                                     (char *)pDmaSendCtrl->send_data,
                                                     pDmaSendCtrl->send_buf_max_len,
                                                     &pDmaSendCtrl->read_out_len);

        if (pDmaSendCtrl->daret == 0)
        {
            pDmaSendCtrl->uart_tx_thisdatas_sendover = 0;
            if (pDmaSendCtrl->pTxPreStartCallback != NULL)
            {
                pDmaSendCtrl->pTxPreStartCallback();
            }
            SCB_CleanDCache_by_Addr((uint32_t *)pDmaSendCtrl->send_data, pDmaSendCtrl->read_out_len);
            HAL_UART_Transmit_DMA(huart_x, pDmaSendCtrl->send_data, pDmaSendCtrl->read_out_len);

            if (pDmaSendCtrl->read_out_len == 0)
            {
                pDmaSendCtrl->uart_tx_alldatas_sendfinish = 1;
            }
        }
        else if (pDmaSendCtrl->daret == 1)
        {
#if DEBUG_DmaUsartPrint
            SYSTEM_DEBUG("empty data %d %d %d\n",
                         pDmaSendCtrl->current_time,
                         pDmaSendCtrl->last_tx_complete_time,
                         pDmaSendCtrl->uart_tx_thisdatas_sendover);
#endif
            pDmaSendCtrl->complete_timeout = TX_WAITTING_TIMEOUT;
            pDmaSendCtrl->uart_tx_thisdatas_sendover = 0;
        }
        else if (pDmaSendCtrl->daret == 2)
        {
#if DEBUG_DmaUsartPrint
            SYSTEM_DEBUG("butter too small,cant receive data\n");
#endif
        }

        pDmaSendCtrl->last_tx_complete_time = HAL_GetTick();
    }
}
/**
 * @brief DMA发送：从队列取出数据调用HAL_UART_Transmit_DMA发送
 * @param huart_x: 串口句柄
 * @param pDmaSendCtrl: 发送控制结构体指针
 * @param pTxQueue: 发送队列指针 Q_QueueBuffer*
 */
void Usart_SendDMA_COMMON_SendFun2xxx(str_DMA_usart_send *pDmaSendCtrl,
                           Q_QueueBuffer *pTxQueue,
														UART_HandleTypeDef *huart_x)
{
    if(pDmaSendCtrl == NULL || pTxQueue == NULL || huart_x == NULL)
    {
        return;
    }

    pDmaSendCtrl->current_time = HAL_GetTick();

    if (pDmaSendCtrl->uart_tx_justSaveOver==1
        || pDmaSendCtrl->uart_tx_thisdatas_sendover == 1
        || (pDmaSendCtrl->current_time - pDmaSendCtrl->last_tx_complete_time > pDmaSendCtrl->complete_timeout))
    {
        if(pDmaSendCtrl->current_time - pDmaSendCtrl->last_tx_complete_time > pDmaSendCtrl->complete_timeout)
        {
            pDmaSendCtrl->uart_tx_justSaveOver=0;
#if DEBUG_DmaUsartPrint
            SYSTEM_DEBUG("over time ==:%d\n", pDmaSendCtrl->current_time - pDmaSendCtrl->last_tx_complete_time);
#endif
        }

        // 原型：int p_pop_data_from_queue2(Q_QueueBuffer *qdf, char *dest_dat, uint16_t dest_max_len, uint16_t *out_len);
        pDmaSendCtrl->daret = p_pop_data_from_queue2(pTxQueue,
                                                     (char *)pDmaSendCtrl->send_data,
                                                     sizeof(pDmaSendCtrl->send_data),
                                                     &pDmaSendCtrl->read_out_len);

        if (pDmaSendCtrl->daret == 0)
        {
            pDmaSendCtrl->uart_tx_thisdatas_sendover=0;
					            //========发送前回调：启动DMA发送之前执行========
            if(pDmaSendCtrl->pTxPreStartCallback != NULL)
            {
                pDmaSendCtrl->pTxPreStartCallback();
            }
            HAL_UART_Transmit_DMA(huart_x, pDmaSendCtrl->send_data, pDmaSendCtrl->read_out_len);

            if(pDmaSendCtrl->read_out_len==0)
            {
                pDmaSendCtrl->uart_tx_alldatas_sendfinish = 1;
            }
        }
        else if (pDmaSendCtrl->daret == 1)
        {
#if DEBUG_DmaUsartPrint
            SYSTEM_DEBUG("empty data %d %d %d\n",
                         pDmaSendCtrl->current_time,
                         pDmaSendCtrl->last_tx_complete_time,
                         pDmaSendCtrl->uart_tx_thisdatas_sendover);
#endif
            pDmaSendCtrl->complete_timeout = TX_WAITTING_TIMEOUT;
            pDmaSendCtrl->uart_tx_thisdatas_sendover=0;
        }
        else if (pDmaSendCtrl->daret == 2)
        {
#if DEBUG_DmaUsartPrint
            SYSTEM_DEBUG("butter too small,cant receive data\n");
#endif
        }

        pDmaSendCtrl->last_tx_complete_time = HAL_GetTick();
    }
}




/**
 * @brief 修复版，携带实例指针，支持多路串口
 */
void Wrapper_U485ComSendDmaSaveDataFunc(UartComInstance *pInst, char *buf, uint16_t num)
{
    if(pInst == NULL || pInst->pDmaSendCtrl == NULL || pInst->pTxQueue == NULL)
    {
        return;
    }
    Usart_SendDMA_COMMON_SaveFun(pInst->pDmaSendCtrl, pInst->pTxQueue, buf, num);
		
}

void Wrapper_U485ComSendAllFunc(UartComInstance *pInst, uint8_t *array, uint16_t num)
{
    if(pInst == NULL || pInst->pDmaSendCtrl == NULL || pInst->pTxQueue == NULL || pInst->huart_handle == NULL)
    {
        return;
    }
    Usart_SendDMA_COMMON_SendFun(pInst->pDmaSendCtrl, pInst->pTxQueue, pInst->huart_handle);
}









/****
// USART1
str_DMA_usart_send g_usart1_dmaSendCtrl = {
    .send_data = {0},
    .uart_tx_justSaveOver = 0,
    .uart_tx_thisdatas_sendover = 0,
    .uart_tx_alldatas_sendfinish = 0,
    .read_out_len = 0,
    .daret = 0,
    .dbret = 0,
    .complete_timeout = TX_WAITTING_TIMEOUT,
    .current_time = 0,
    .last_tx_complete_time = 0
};
Q_QueueBuffer q_tx_buf_usart1;

// UART4
str_DMA_usart_send g_uart4_dmaSendCtrl = {
    .send_data = {0},
    .uart_tx_justSaveOver = 0,
    .uart_tx_thisdatas_sendover = 0,
    .uart_tx_alldatas_sendfinish = 0,
    .read_out_len = 0,
    .daret = 0,
    .dbret = 0,
    .complete_timeout = TX_WAITTING_TIMEOUT,
    .current_time = 0,
    .last_tx_complete_time = 0
};
Q_QueueBuffer q_tx_buf_uart4;



// USART1
Usart_SendDMA_COMMON_SaveFun(&g_usart1_dmaSendCtrl, &q_tx_buf_usart1, "test1", 5);
Usart_SendDMA_COMMON_SendFun(&huart1, &g_usart1_dmaSendCtrl, &q_tx_buf_usart1);

// UART4
Usart_SendDMA_COMMON_SaveFun(&g_uart4_dmaSendCtrl, &q_tx_buf_uart4, "test4", 5);
Usart_SendDMA_COMMON_SendFun(&huart4, &g_uart4_dmaSendCtrl, &q_tx_buf_uart4);

***/
	

//p_tx_rx_groupedqueue_init(&q_GROUPqueue_1_UsartDMAsend,&GV_ndb_GROUP_1,q_QUEUE_NODE_NUM_GROUP_1,
//	q_QUEUE_NODE_DATA_LEN_GROUP_1,global_elems_GROUP_1,node_data_GROUP_1,global_node_buff_GROUP_1);

//DMA发送数据(发送)
void Usart_COMMON_DMA_SendFUN_ALL(void){
	
//Usart_SendDMA_COMMON_SaveFun(&GV_usartdmaCOMMON_COM1_Send, &q_tx_rx_queue_GROUP_1, "test2", 5);
//Usart_SendDMA_COMMON_SendFun(&GV_usartdmaCOMMON_COM1_Send, &q_tx_rx_queue_GROUP_1,	COM01_com485Inst.huart_handle);
	
//	uint8_t test_buf[] = "test2";
//UART_COMMON_Instance_SendArray_DMA(&COM01_com485Inst, test_buf, 5U);
	#if USE_COM01_COM485_FUN	
//	UART_COMMON_Instance_SendArray_DMA(&COM01_com485Inst,(uint8_t *)"test1", 5U);
//	UART_COMMON_Instance_SendArray_DMA(&COM01_com485Inst,NULL, 0);
	#endif
	#if USE_COM02_COM485_FUN	
	UART_COMMON_Instance_SendArray_DMA(&COM02_com485Inst,(uint8_t *)"test2", 5U);
	#endif
	#if USE_COM03_COM485_FUN	
	UART_COMMON_Instance_SendArray_DMA(&COM03_com485Inst,(uint8_t *)"test3", 5U);
	#endif
	#if USE_COM04_COM485_FUN	
	UART_COMMON_Instance_SendArray_DMA(&COM04_com485Inst,(uint8_t *)"test4", 5U);
	#endif
	#if USE_COM05_COM485_FUN	
	UART_COMMON_Instance_SendArray_DMA(&COM05_com485Inst,(uint8_t *)"test5", 5U);
	#endif
	#if USE_COM06_COM485_FUN	
	UART_COMMON_Instance_SendArray_DMA(&COM06_com485Inst,NULL, 0);
	#endif
//	HAL_UART_Transmit_DMA(COM01_com485Inst.huart_handle,(uint8_t *)"test3", 5U);
//	COM01_485_cbCfg.U485ComSendAllFunc(&COM01_com485Inst,NULL, 0U);
	
	
//Usart_SendDMA_SendFun(&huart_DMA_Handle);

}



#if TEST_COMMON_UsartDMASendSaveAndSend
void TEST_Usart_SendFUN_ALL(void){
	Test_Usart_DMA_SendSaveFun();
	 SYSTEM_DEBUG("send----------------");
	for(uint16_t i=0;i<q_QUEUE_NODE_NUM_UsartDMAsend;i++){
	Usart_SendFUN_ALL();
		HAL_Delay(1000);
	}
}
#endif	

///--------------------------


//一个一个字节读取BUFF数据
/**
 * @brief  逐个字节从环形队列读出并打印
 * @param  queue         环形队列指针 QueueType_t*
 */
//一个一个字节读取BUFF数据
/**
 * @brief  逐个字节从环形队列读出并打印
 * @param  queue 环形队列指针 QueueType_t*
 */
void USART_RX_DMA_COMMON_SEGGERprint_OneByte(QueueType_t *queue)
{
    if(queue == NULL)
    {
        return;
    }
    uint8_t recv_data; // 临时存储读取到的数据
//	SYSTEM_INFO("Read: %d, Write: %d\n", queue->read_idx, queue->write_idx);
    while (QueuePop(queue, &recv_data)==QUEUE_OK)
    {
        // 以十六进制和ASCII格式打印（根据需求选择）
        SYSTEM_INFO("Received: 0x%02X (%c)\n", recv_data, (recv_data >= 0x20 && recv_data <= 0x7E) ? recv_data : '.');
    }
}


//多个字节读取BUFF数据
/**
 * @brief  批量从环形队列读出并打印数组
 * @param  queue 环形队列指针 QueueType_t*
 */
void USART_RX_DMA_COMMON_SEGGERprint_MultByte(QueueType_t *queue)
{
    if(queue == NULL)
    {
        return;
    }
	uint8_t RDataBuf[MAX_RING_BUFF_SIZE];
	uint8_t R_data_len;
	R_data_len = QueuePopArray(queue, RDataBuf, MAX_RING_BUFF_SIZE);
	
	if(R_data_len>0){
		SYSTEM_DEBUG_ARRAY_MESSAGE_HorA(1,RDataBuf,R_data_len," R DMA D : %d",R_data_len);
	}
}

/**
// 原来全局：USART_RX_DMA_SEGGERprint_OneByte();
// 现在传入对应串口的环形队列指针
USART_RX_DMA_SEGGERprint_OneByte(&uart1_ringQueue);
USART_RX_DMA_SEGGERprint_MultByte(&uart1_ringQueue);

USART_RX_DMA_SEGGERprint_OneByte(&uart4_ringQueue);
USART_RX_DMA_SEGGERprint_MultByte(&uart4_ringQueue);
**/


#if TEST_COMMON_DMA_RB_READ
void TEST_USART_RX_DMA_ALL(void){
//	需要先初始化USART_TX_RX_DMA_ConfigALL
//Test_Usart_QueueSaveFun();//存入buff
	#if 1
USART_RX_DMA_SEGGERprint_OneByte();
	#else
USART_RX_DMA_SEGGERprint_MultByte();	
	#endif
}



void TEST_USART_RX_DMA_ALL_while(void){

while(1){

TEST_USART_RX_DMA_ALL();
	HAL_Delay(200);
}
}
#endif

///--------------------------
//weak void HAL_USARTx_DMA_RxCpltCallback(void){}





/**
 * @brief DMA接收完成回调业务处理
 * @param huart        UART句柄
 * @param hdma_rx      RX DMA句柄
 * @param pRcvData     接收集合结构体指针 STR_RCV_DMA_que_data*
 */
void UART_COMMON_DmaRxCpltProcess(UART_HandleTypeDef *huart,
                           DMA_HandleTypeDef *hdma_rx,
                           STR_RCV_DMA_que_data *pRcvData)
{
    if(huart == NULL || hdma_rx == NULL || pRcvData == NULL)
    {
        return;
    }

    pRcvData->received_data_len = MAX_BUF_R_SIZE - __HAL_DMA_GET_COUNTER(hdma_rx);

    if (pRcvData->received_data_len > 0)
    {
        QueuePushArray(&pRcvData->g_uartRingBuf, pRcvData->g_rcvDataBuf, pRcvData->received_data_len);
    }

    //SYSTEM_DEBUG_ARRAY_MESSAGE_HorA(0,pRcvData->g_rcvDataBuf,5,"finish %d",pRcvData->received_data_len);

    HAL_UART_Receive_DMA(huart, pRcvData->g_rcvDataBuf, MAX_BUF_R_SIZE);
}


/**
 * @brief IDLE空闲中断业务处理
 * @param huart        UART句柄
 * @param hdma_rx      RX DMA句柄
 * @param pRcvData     接收集合结构体指针 STR_RCV_DMA_que_data*
 */
void UART_COMMON_DmaIdleProcess(UART_HandleTypeDef *huart,
                         DMA_HandleTypeDef *hdma_rx,
                         STR_RCV_DMA_que_data *pRcvData, uint16_t dmaBufSize)
{
    if(huart == NULL || hdma_rx == NULL || pRcvData == NULL)
    {
        return;
    }

    if (__HAL_UART_GET_FLAG(huart, UART_FLAG_IDLE) != RESET)
    {
        __HAL_UART_CLEAR_IDLEFLAG(huart);
        HAL_UART_DMAStop(huart);

        SCB_InvalidateDCache_by_Addr((uint32_t *)pRcvData->g_rcvDataBuf, dmaBufSize);

        pRcvData->received_data_len = dmaBufSize - __HAL_DMA_GET_COUNTER(hdma_rx);

        SCB_InvalidateDCache_by_Addr((uint32_t *)pRcvData->g_rcvDataBuf, dmaBufSize);

        if (pRcvData->received_data_len > 0)
        {
            QueuePushArray(&pRcvData->g_uartRingBuf, pRcvData->g_rcvDataBuf, pRcvData->received_data_len);
        }

        HAL_UART_Receive_DMA(huart, pRcvData->g_rcvDataBuf, dmaBufSize);
    }
}



#if (USE_UART_COMMON_COM01_DMA_RX&&USE_COM01_COM485_FUN)
void USARTx_DMA_COM01_IRQHandler(void)
{
    UART_COMMON_DmaIdleProcess(COM01_com485Inst.huart_handle, &hdma_usartx_COM01_rx, &RcvDmaQue_COM01_Data,MAX_BUF_COM01_R_SIZE);
    HAL_UART_IRQHandler(COM01_com485Inst.huart_handle);
}
#endif

#if (USE_UART_COMMON_COM02_DMA_RX&&USE_COM02_COM485_FUN)
void USARTx_DMA_COM02_IRQHandler(void)
{
    UART_COMMON_DmaIdleProcess(COM02_com485Inst.huart_handle, &hdma_usartx_COM02_rx, &RcvDmaQue_COM02_Data,MAX_BUF_COM02_R_SIZE);
    HAL_UART_IRQHandler(COM02_com485Inst.huart_handle);
//	SYSTEM_INFO("PPPP");
}
#endif

#if (USE_UART_COMMON_COM03_DMA_RX&&USE_COM03_COM485_FUN)
void USARTx_DMA_COM03_IRQHandler(void)
{
    UART_COMMON_DmaIdleProcess(COM03_com485Inst.huart_handle, &hdma_usartx_COM03_rx, &RcvDmaQue_COM03_Data,MAX_BUF_COM03_R_SIZE);
    HAL_UART_IRQHandler(COM03_com485Inst.huart_handle);
}
#endif

#if (USE_UART_COMMON_COM04_DMA_RX&&USE_COM04_COM485_FUN)
void USARTx_DMA_COM04_IRQHandler(void)
{
    UART_COMMON_DmaIdleProcess(COM04_com485Inst.huart_handle, &hdma_usartx_COM04_rx, &RcvDmaQue_COM04_Data,MAX_BUF_COM04_R_SIZE);
    HAL_UART_IRQHandler(COM04_com485Inst.huart_handle);
}
#endif

#if (USE_UART_COMMON_COM05_DMA_RX&&USE_COM05_COM485_FUN)
void USARTx_DMA_COM05_IRQHandler(void)
{
    UART_COMMON_DmaIdleProcess(COM05_com485Inst.huart_handle, &hdma_usartx_COM05_rx, &RcvDmaQue_COM05_Data,MAX_BUF_COM05_R_SIZE);
    HAL_UART_IRQHandler(COM05_com485Inst.huart_handle);
}
#endif

#if (USE_UART_COMMON_COM06_DMA_RX&&USE_COM06_COM485_FUN)
void USARTx_DMA_COM06_IRQHandler(void)
{
    UART_COMMON_DmaIdleProcess(COM06_com485Inst.huart_handle, &hdma_usartx_COM06_rx, &RcvDmaQue_COM06_Data,MAX_BUF_COM06_R_SIZE);
    HAL_UART_IRQHandler(COM06_com485Inst.huart_handle);
}
#endif

//void USARTx_DMA_COM02_IRQHandler(void)
//{
//    UART_COMMON_DmaIdleProcess(&huart_DMA_COM02_Handle, &hdma_usartx_COM2_rx, &RcvDmaQue_COM2_Data);
//    HAL_UART_IRQHandler(&huart_DMA_COM02_Handle);
//}
//void USART1_IRQHandler(void)
//{
//    UART_DmaIdleProcess(&huart1, &hdma_usart1_rx, &g_usart1_RcvQueData);
//    HAL_UART_IRQHandler(&huart1);
//}

//void UART4_IRQHandler(void)
//{
//    UART_DmaIdleProcess(&huart4, &hdma_uart4_rx, &g_uart4_RcvQueData);
//    HAL_UART_IRQHandler(&huart4);
//}





//void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
//{
//#if (USE_UART_DMA)
//#if (USE_UART_DMA_RX)
//    if(huart->Instance == USART1)
//    {
//        UART_DmaRxCpltProcess(&huart1, &hdma_usart1_rx, &g_usart1_RcvQueData);
//    }
//    else if(huart->Instance == UART4)
//    {
//        UART_DmaRxCpltProcess(&huart4, &hdma_uart4_rx, &g_uart4_RcvQueData);
//    }
//#endif
//#endif
//}


#if (USE_UART_COMMON_COM01_DMA_RX && USE_COM01_COM485_FUN)

void DMA_COM01_rx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM01_rx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}

#endif



#if (USE_UART_COMMON_COM01_DMA_TX && USE_COM01_COM485_FUN)
void DMA_COM01_tx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM01_tx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}
#endif


#if (USE_UART_COMMON_COM02_DMA_RX && USE_COM02_COM485_FUN)

void DMA_COM02_rx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM02_rx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}

#endif



#if (USE_UART_COMMON_COM02_DMA_TX && USE_COM02_COM485_FUN)
void DMA_COM02_tx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM02_tx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}
#endif

#if (USE_UART_COMMON_COM03_DMA_RX && USE_COM03_COM485_FUN)

void DMA_COM03_rx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM03_rx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}

#endif



#if (USE_UART_COMMON_COM03_DMA_TX && USE_COM03_COM485_FUN)
void DMA_COM03_tx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM03_tx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}
#endif


#if (USE_UART_COMMON_COM04_DMA_RX && USE_COM04_COM485_FUN)

void DMA_COM04_rx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM04_rx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}

#endif



#if (USE_UART_COMMON_COM04_DMA_TX && USE_COM04_COM485_FUN)
void DMA_COM04_tx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM04_tx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}
#endif


#if (USE_UART_COMMON_COM05_DMA_RX && USE_COM05_COM485_FUN)

void DMA_COM05_rx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM05_rx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}

#endif



#if (USE_UART_COMMON_COM05_DMA_TX && USE_COM05_COM485_FUN)
void DMA_COM05_tx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM05_tx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}
#endif

#if (USE_UART_COMMON_COM06_DMA_RX && USE_COM06_COM485_FUN)

void DMA_COM06_rx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM06_rx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}

#endif


#if (USE_UART_COMMON_COM06_DMA_TX && USE_COM06_COM485_FUN)
void DMA_COM06_tx_Streamx_IRQHandler(void)
{
  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

  /* USER CODE END DMA2_Stream2_IRQn 0 */
  HAL_DMA_IRQHandler(&hdma_usartx_COM06_tx);
  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

  /* USER CODE END DMA2_Stream2_IRQn 1 */
}
#endif
/**
  * @brief This function handles DMA2 stream2 global interrupt.
  */
//void DMA1_Stream1_IRQHandler(void)
//{
//  /* USER CODE BEGIN DMA2_Stream2_IRQn 0 */

//  /* USER CODE END DMA2_Stream2_IRQn 0 */
//  HAL_DMA_IRQHandler(&hdma_usartx_COM1_rx);
//  /* USER CODE BEGIN DMA2_Stream2_IRQn 1 */

//  /* USER CODE END DMA2_Stream2_IRQn 1 */
//}

///**
//  * @brief This function handles DMA2 stream7 global interrupt.
//  */
//void DMA1_Stream0_IRQHandler(void)
//{
//  /* USER CODE BEGIN DMA2_Stream7_IRQn 0 */

//  /* USER CODE END DMA2_Stream7_IRQn 0 */
//  HAL_DMA_IRQHandler(&hdma_usartx_COM1_tx);
//  /* USER CODE BEGIN DMA2_Stream7_IRQn 1 */

//  /* USER CODE END DMA2_Stream7_IRQn 1 */
//}
//#endif











/* USER CODE END 1 */



