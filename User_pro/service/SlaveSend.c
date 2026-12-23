#include "./service/SlaveSend.h"

#include "./sys/bsp_systime.h"   


 #include "./sys/sysio.h"
  
#include "./TaskWorkHandle.h"
#include "./io/bsp_io_output.h" 

#include "./project_API/hardware_interface_api.h"   


#include <stdint.h>


#include <stdio.h>
#include "string.h"
#include <stdlib.h>

#include "./DataConvert/data_convert.h"
#include "./global/GV_variable.h" 
#include "./global/GV_enum.h"
#include "./pro_com/usart_485_232_send.h"

//#include "./TaskFun_Outer.h"
#include "./TaskFun.h"
#include "./TaskSingleWork.h"

extern str_CommSlaveAskState GV_CommSlaveAskState;

void SendToSlaveCommu485data(void){



}

/**
  * @brief  从485访问来询问从机数据（每4秒询问一次）
  * @param  
  * @retval 无
  */
void comu_SendslaveAskdata(void){
GV_CommSlaveAskState.A_Addr=0xFE;
//	SYSTEM_DEBUG(" ==s485_SendSlaveAskdataAfter50MS   1");
	com_uart485_write_cmd_print(&GV_CommSlaveAskState.A_Addr, sizeof(GV_CommSlaveAskState), CTRL_CODE_ASK,1,99);
	ResumeTaskHandler(&Handle_SendSlaveAskdataAfter50MS);
	ResumeTaskHandler(&Handle_COMMON_DMA_USART_COM01_Send);
//SYSTEM_INFO("\n 485-FE-ask T=%d\n",GetSysRunTime());
}
/**
 * @brief 拷贝下载状态结构体，并转换成大端版本存入GV_BigD_SendSlaveDownloadState
 * @param pSrc 源小端结构体指针（STM32H7本地）
 * @retval 无
 */
 //发送前准备（大小端颠倒）
void CopySlaveDownloadStateToBigD(str_SendSlaveDownloadState *pSrc)
{
    uint16_t i;
    // 1. 先整体内存拷贝：源 → GV_BigD_SendSlaveDownloadState
    memmove(&GV_BigD_SendSlaveDownloadState, pSrc, sizeof(str_SendSlaveDownloadState));

    // 2. 处理 uint32_t SingleBattRun[4] 每个元素32位字节反转
    for(i = 0; i < 4; i++)
    {
        EndianSwap_VpChange32HL_common(&GV_BigD_SendSlaveDownloadState.SingleBattRun[i]);
    }

    // 3. 处理所有uint16_t成员，批量调用你写好的EndianSwap_VpChange16HL
    // 起始地址：&GV_BigD_SendSlaveDownloadState.Run，一共32个uint16_t
    EndianSwap_VpChange16HL(GV_BigD_SendSlaveDownloadState.Run, 32 * sizeof(uint16_t));
}




void CopySlaveDownloadStateToBigD_UseApi(str_SendSlaveDownloadState *pSrc)
{
    uint8_t *p16Base = (uint8_t *)GV_BigD_SendSlaveDownloadState.Run;

    StructCopyAndVpReserve(
        (uint8_t *)&GV_BigD_SendSlaveDownloadState,
        (uint8_t *)pSrc,
        sizeof(str_SendSlaveDownloadState),
        (uint16_t *)p16Base,
        32 * sizeof(uint16_t)
    );

    for(uint16_t i = 0; i < 4; i++)
    {
        EndianSwap_VpChange32HL_common(&GV_BigD_SendSlaveDownloadState.SingleBattRun[i]);
    }
}





void comu_SendslaveRectifydata(void){
_485_A_TX_EN();Delay(200);
	for(uint16_t i=0;i<5;i++){
//	c485_write_cmd(&BigD_GV_BatterySetCalibration.cal_Addr, sizeof(BigD_GV_BatterySetCalibration), CTRL_CODE_rectify,1);
		delay_ms(200);
	}
//	SYSTEM_DEBUG_ARRAY_MESSAGE((uint8_t *)GV_ScreenSetRunBoardState.Set_ChargeStateSelect,8,"----////=====");
//	SYSTEM_DEBUG_ARRAY_MESSAGE((uint8_t *)&BigD_GV_BatterySetCalibration.cal_Addr,sizeof(BigD_GV_BatterySetCalibration),"BigD_GV_BatterySetCalibration=***");
SYSTEM_INFO("\n 485----rectify\n");

}


































/*********************************************END OF FILE**********************/
