#include "./service/Comu485DataFun.h"

//#include "./service/Comu485.h"

//#include "./converter/data_convert.h"
#include "./global/GV_variable.h" 
#include "./global/GV_enum.h"
//#include "./controller/TaskFun.h"
//#include "./defines.h"
#include "./sys/sysio.h"
#include "./communication/Comu485Dis.h"
#include "./service/DisposeDataFun.h"
//#include "./Converter/data_find.h"
//#include "./defines.h"
#include "./pro_com/usart_485_232_send.h"
#include "./TaskFun_Outer.h"
#include "./TaskFun.h"
#include "./TaskWorkHandle.h"

//extern str_CommSlaveUpdloadState GV_CommSlaveUpdloadState[BOARD_COUNT];
extern str_ComuBoardState GV_ComuBoardState;

extern str_CommSendToSlaveBoardState GV_CommSendToSlaveBoardState;

extern str_GetSlaveUpdloadState BigD_GV_getSlaveUpdloadState[BOARD_COUNT];

extern str_CommSlaveAskState GV_CommSlaveAskState;

extern str_HardwareState GV_HardwareState; 

extern str_GetSlaveBatState	GV_GetSlaveBatState[48];

extern str_ScreenSettingDataState GV_ScreenSettingDataState;

//typedef struct {
//str_GetSlaveUpdloadState getSlaveUpdloadState[BOARD_COUNT];
//str_ScreenBatVolComuState screenBatVolComuState[BOARD_COUNT];  //发送给屏幕的
//str_ScreenBatCapComuState  screenBatCapComuState[BOARD_COUNT];
////uint16_t  com_   ///多少次接收从机数据未收到中，则报某机通信故障.
//uint8_t	commu_overtime[BOARD_COUNT];
////uint8_t commu_ErrorOvertimeBOARD;   ///0通信正常,其他：板号
//uint16_t commu_ErrorBatteryNo;	///故障电池号
////uint16_t commu_SC_ErrorType[4];	//其他故障类型	故障类型。0=正常；1=并充过压；2=并放欠压；3=电池断线；4=并充过流；5=并放过流；6=串充过流；7=串充过压；8=串放过流；9=串放过压

//	
//uint16_t commu_ErrorBoardNo;	///故障板号	
//uint16_t commu_MachineStateMessage[4];	///机器工作信息	
//uint16_t commu_MachineStateMessage_English[ETE_Size];	
////-----------------
//uint8_t	commu_OT_scrShowErrorMess_flag[BOARD_COUNT];	//超时时间标识，目的是在超时时间里放入超时信息，屏蔽以免与正常模式方法冲突
//uint16_t commu_F_ErrorBoardNo_FLAG[BOARD_COUNT];//故障板号是否被使用	
//uint16_t commu_F_ErrorBoardNo_EnterInFLAG[BOARD_COUNT];	
//	
//uint16_t	commu_overtime_FLAG;	

//uint16_t	commu_needfinishwork_FLAG;	//启动哪个，置1哪个
//	uint16_t	commu_finishwork_Old_FLAG;	//完成一个，置1一个
//uint16_t	commu_finishwork_FLAG;	//完成一个，置1一个
//	
//	
//uint16_t	check_ErrorType_Nomal_FLAG;		//进入4次正常状态，则无通信获取异常
//uint16_t	check_isOverTimeStop[BOARD_COUNT];
//	
//uint8_t	  check_TimeStop_BoardNo;	//未使用

////uint8_t	  check_overtime_askdata_timesflag[BOARD_COUNT];	//超时次数	
////uint16_t	check_overtime_askdata;	//超时时间（第一次发送询问数据到返回数据的时间）

//}str_ComuBoardState;


//#define BOARD_COUNT 4U

void Convert_BatState_To_BoardState(void)
{
    uint8_t boardIdx;
    uint8_t batIdxInBoard;
    uint8_t globalBatIdx;
    uint8_t firstErrIdx;
    uint8_t foundErr = 0U;

    for (boardIdx = 0U; boardIdx < BOARD_COUNT_CHANGE; boardIdx++)
    {
        str_GetSlaveUpdloadState *pBoard = &GV_ComuBoardState.getSlaveUpdloadState[boardIdx];
        pBoard->BS_BattWrokingStatus    = 0U;
        pBoard->BS_BattDischargeStatus  = 0U;
        pBoard->BS_BattCompleteStatus   = 0U;
        pBoard->BS_ErrorType            = 0U;
        pBoard->BS_ErrorBattNo          = 0U;
    }

    // 找全局第一个故障
    for (globalBatIdx = 0U; globalBatIdx < 48U; globalBatIdx++)
    {
        if (GV_GetSlaveBatState[globalBatIdx].ErrorType != 0U)
        {
            firstErrIdx = globalBatIdx;
            foundErr = 1U;
            break;
        }
    }

    for (globalBatIdx = 0U; globalBatIdx < 48U; globalBatIdx++)
    {
        boardIdx = globalBatIdx / 12U;
        batIdxInBoard = globalBatIdx % 12U;
        uint16_t bitMask = 1U << batIdxInBoard;

        str_GetSlaveBatState *pSrc = &GV_GetSlaveBatState[globalBatIdx];
        str_GetSlaveUpdloadState *pDst = &GV_ComuBoardState.getSlaveUpdloadState[boardIdx];

        pDst->BS_Vol[batIdxInBoard]    = pSrc->Vol;
        pDst->BS_Cur[batIdxInBoard]    = pSrc->Cur;
        pDst->BS_Cap[batIdxInBoard]    = pSrc->Cap;
        pDst->BS_Energy[batIdxInBoard] = pSrc->Energy;

        if (pSrc->WorkStatus == 4U || pSrc->WorkStatus == 5U ||
            pSrc->WorkStatus == 6U || pSrc->WorkStatus == 8U)
        {
            pDst->BS_BattCompleteStatus   |= bitMask;
            pDst->BS_BattWrokingStatus    &= ~bitMask;
            pDst->BS_BattDischargeStatus  &= ~bitMask;
        }
        else
        {
            if (pSrc->Cur > 0)
            {
                pDst->BS_BattWrokingStatus   |= bitMask;
                pDst->BS_BattDischargeStatus &= ~bitMask;
                pDst->BS_BattCompleteStatus  &= ~bitMask;
            }
            else if (pSrc->Cur < 0)
            {
                pDst->BS_BattDischargeStatus |= bitMask;
                pDst->BS_BattWrokingStatus   &= ~bitMask;
                pDst->BS_BattCompleteStatus  &= ~bitMask;
            }
            else
            {
                // 电流等于0，全部清除该位
                pDst->BS_BattWrokingStatus   &= ~bitMask;
                pDst->BS_BattDischargeStatus &= ~bitMask;
                pDst->BS_BattCompleteStatus  &= ~bitMask;
            }
        }
    }

    if (foundErr)
    {
        str_GetSlaveBatState *pErrBat = &GV_GetSlaveBatState[firstErrIdx];
        uint8_t errBoardIdx = firstErrIdx / 12U;
        str_GetSlaveUpdloadState *pErrBoard = &GV_ComuBoardState.getSlaveUpdloadState[errBoardIdx];
        pErrBoard->BS_ErrorType = pErrBat->ErrorType;
        pErrBoard->BS_ErrorBattNo = pErrBat->Addr;
    }
}

//#define BOARD_COUNT 4U
#define BAT_PER_BOARD 12U
#define TOTAL_BAT_COUNT (BOARD_COUNT_CHANGE * BAT_PER_BOARD)

/**
 * @brief 更新指定电池的数据和状态位
 * @param battNo 电池号，范围 1~48
 * @return 0=成功；1=电池号非法
 */
uint8_t Convert_BatState_To_BoardStatebyID(uint8_t battNo)
{
    uint8_t globalBatIdx;
    uint8_t boardIdx;
    uint8_t batIdxInBoard;
    uint16_t bitMask;
    str_GetSlaveBatState *pSrc;
    str_GetSlaveUpdloadState *pDst;

    uint8_t firstErrIdx = 0U;
    uint8_t foundErr = 0U;

    /* 电池号必须是 1~48 */
    if ((battNo < 1U) || (battNo > TOTAL_BAT_COUNT))
    {
        return 1U;
    }

    globalBatIdx = (uint8_t)(battNo - 1U);
    boardIdx = globalBatIdx / BAT_PER_BOARD;
    batIdxInBoard = globalBatIdx % BAT_PER_BOARD;
    bitMask = (uint16_t)(1U << batIdxInBoard);

    pSrc = &GV_GetSlaveBatState[globalBatIdx];
    pDst = &GV_ComuBoardState.getSlaveUpdloadState[boardIdx];

    /* 更新电压、电流、容量、能量 */
    pDst->BS_Vol[batIdxInBoard]    = pSrc->Vol;
    pDst->BS_Cur[batIdxInBoard]    = pSrc->Cur;
    pDst->BS_Cap[batIdxInBoard]    = pSrc->Cap;
    pDst->BS_Energy[batIdxInBoard] = pSrc->Energy;
		
SYSTEM_DEBUG(" pSrc->Vol: %d %d %d %d",pSrc->Vol,boardIdx,batIdxInBoard,(uint16_t)(GV_ComuBoardState.getSlaveUpdloadState[boardIdx].BS_Vol[batIdxInBoard]));
		
    /* 先清除该电池原来的三个状态位，保证互斥 */
    pDst->BS_BattWrokingStatus   &= (uint16_t)~bitMask;
    pDst->BS_BattDischargeStatus &= (uint16_t)~bitMask;
    pDst->BS_BattCompleteStatus  &= (uint16_t)~bitMask;

    /* 按当前电池状态重新设置 */
    if ((pSrc->WorkStatus == 4U) ||
        (pSrc->WorkStatus == 5U) ||
        (pSrc->WorkStatus == 6U) ||
        (pSrc->WorkStatus == 8U))
    {
        pDst->BS_BattCompleteStatus |= bitMask;
    }
    else if (pSrc->Cur > 0)
    {
        pDst->BS_BattWrokingStatus |= bitMask;
    }
    else if (pSrc->Cur < 0)
    {
        pDst->BS_BattDischargeStatus |= bitMask;
    }
    else
    {
        /* Cur == 0：三个状态位保持清除 */
    }

    /* 每次更新后重新查找全局第一个故障 */
    for (globalBatIdx = 0U; globalBatIdx < TOTAL_BAT_COUNT; globalBatIdx++)
    {
        if (GV_GetSlaveBatState[globalBatIdx].ErrorType != 0U)
        {
            firstErrIdx = globalBatIdx;
            foundErr = 1U;
            break;
        }
    }

    /* 先清除四块板的故障信息，再写入全局第一个故障 */
    for (boardIdx = 0U; boardIdx < BOARD_COUNT_CHANGE; boardIdx++)
    {
        GV_ComuBoardState.getSlaveUpdloadState[boardIdx].BS_ErrorType = 0U;
        GV_ComuBoardState.getSlaveUpdloadState[boardIdx].BS_ErrorBattNo = 0U;
    }

    if (foundErr != 0U)
    {
        uint8_t errBoardIdx = firstErrIdx / BAT_PER_BOARD;
        str_GetSlaveBatState *pErrBat =
            &GV_GetSlaveBatState[firstErrIdx];

        GV_ComuBoardState.getSlaveUpdloadState[errBoardIdx].BS_ErrorType =
            pErrBat->ErrorType;

        GV_ComuBoardState.getSlaveUpdloadState[errBoardIdx].BS_ErrorBattNo =
            pErrBat->Addr;
    }

    return 0U;
}



// 输入：A_Addr 范围 1~48
// 返回：大于 A_Addr 的最小选中电池号；全部没有返回 0
//uint8_t FindNextBattAllGroup2(uint8_t A_Addr)
//{
//    // 从当前所在组开始向后搜，直到第 3 组
//    uint8_t startGroup = (A_Addr - 1U) / 12U;

//    for (uint8_t grp = startGroup; grp < 4U; grp++)
//    {
//        uint16_t mask = GV_ScreenSettingDataState.Set_Bat_SingleBattRun[grp] & 0x0FFFU;
//			
//        uint8_t groupBase = grp * 12U + 1U;
//        uint8_t startBit;
//SYSTEM_DEBUG_ARRAY_MESSAGE_HorA(1,(uint8_t*)GV_ScreenSettingDataState.Set_Bat_SingleBattRun[grp],sizeof(GV_ScreenSettingDataState.Set_Bat_SingleBattRun[grp]),
//	"FindNextBattAllGroup =%d=%d=\n",A_Addr,groupBase);
//        if (grp == startGroup)
//        {
//            // 同一组：只找比 A_Addr 大的
//            startBit = (A_Addr - groupBase) + 1U;
//        }
//        else
//        {
//            // 后面新组：从本组第一个 bit 开始找
//            startBit = 0U;
//        }

//        for (uint8_t bit = startBit; bit < 12U; bit++)
//        {
//            if (mask & (1U << bit))
//            {
//                return groupBase + bit;
//            }
//        }
//    }

//    // 全部找完没有更大的
//    return 0U;
//}


uint8_t FindNextBattAllGroup(uint8_t A_Addr)
{
    uint8_t start_group;
    int16_t start_bit;
    uint8_t g, b;
    uint16_t bitval;

    if (A_Addr == 0)
    {
        start_group = 0;
        start_bit = -1; // 下一个就是 bit 0
    }
    else
    {
        start_group = (A_Addr - 1) / 12;
        start_bit   = (A_Addr - 1) % 12;
    }

    for (g = start_group; g < 4; g++)
    {
        bitval = GV_ScreenSettingDataState.Set_Bat_SingleBattRun[g] & 0x0FFF;
        b = (g == start_group) ? (start_bit + 1) : 0;

        for (; b < 12; b++)
        {
            if (bitval & (1U << b))
            {
                return g * 12 + b + 1;
            }
        }
    }
    return 0;
}






//0x5A 0xA5 0x13 0x10 0x01 0x00 0x00 0x00 0x1C 0x0B 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x16 0x00 0x46 0x8E

void s485GetData_Dispose(uint8_t** p_data,uint8_t num){

if((**p_data)>48){
	SYSTEM_DEBUG(" error==**p_data: %d",**p_data-1);
return;
}
memmove(&GV_GetSlaveBatState[(**p_data)-1].Addr,*p_data,num);


SYSTEM_DEBUG_ARRAY_MESSAGE_HorA(0,(uint8_t *)&GV_GetSlaveBatState[(**p_data)-1].Addr,sizeof(GV_GetSlaveBatState[0]),"GV_ComuBoardState -0 ---%d \n",num);




//StructCopyAndVpReserve((uint8_t *)&GV_ComuBoardState.getSlaveUpdloadState[(**p_data)-1].BS_Addr,(uint8_t *)&GV_GetSlaveBatState[(**p_data)-1].BS_Addr,sizeof(GV_ComuBoardState.getSlaveUpdloadState[0]),
//GV_ComuBoardState.getSlaveUpdloadState[(**p_data)-1].BS_Vol,102);

//SYSTEM_DEBUG_ARRAY_MESSAGE_HorA(0,(uint8_t *)&GV_ComuBoardState.getSlaveUpdloadState[(**p_data)-1].BS_Addr,sizeof(GV_ComuBoardState.getSlaveUpdloadState[0]),"GV_ComuBoardState ---\n");


if((GV_GetSlaveBatState[(**p_data)-1].ErrorType!=0)){

SYSTEM_ERROR("\n  error Addr= %d, BS_ErrorType=%d \n",GV_GetSlaveBatState[(**p_data)-1].Addr,GV_GetSlaveBatState[(**p_data)-1].ErrorType);
	
}


GV_ComuBoardState.commu_overtime[(**p_data)-1]=0;



GV_CommSlaveAskState.A_Addr=(**p_data);
Convert_BatState_To_BoardStatebyID(GV_CommSlaveAskState.A_Addr);
//SYSTEM_DEBUG(" pSrc->Vol: %d %d %d %d",pSrc->Vol,boardIdx,batIdxInBoard,(uint16_t)(GV_ComuBoardState.getSlaveUpdloadState[boardIdx].BS_Vol[batIdxInBoard]));
//SYSTEM_DEBUG(" pSrc->-----: %d ",(uint16_t)(GV_ComuBoardState.getSlaveUpdloadState[0].BS_Vol[0]));
//SYSTEM_DEBUG_ARRAY_MESSAGE(&GV_GetSlaveBatState[(**p_data)-1].Addr,num,"   GV_CommSlaveAskState.A_Addr =%d, ",GV_CommSlaveAskState.A_Addr);
//int i;
//	SYSTEM_DEBUG("\n ----ppp  ,%d ,%d \n",GV_HardwareState.hard_board_nowActive,GV_HardwareState.hard_board_whichIsActiveBit);
//    for ( i = 0; i < GV_HardwareState.hard_board_count; i++) {

//        if ((GV_HardwareState.hard_board_whichIsActiveBit & (1 << i)) != 0 && i > (GV_HardwareState.hard_board_nowActive-1)) {//找到下一个被激活的板，GV_HardwareState.hard_board_nowActive这里必定从1开始，不可能是0，0代表空闲，所以i必定从1开始
//            break;//找到下一个被激活的板
//        }

//    }
GV_CommSlaveAskState.A_DataType=0x00;
uint8_t nextBatt = FindNextBattAllGroup(GV_CommSlaveAskState.A_Addr);
if (nextBatt != 0U)
{
	GV_CommSlaveAskState.A_Addr=nextBatt;
    // nextBatt 就是结果
		com_uart485_write_cmd_print(&GV_CommSlaveAskState.A_Addr, sizeof(GV_CommSlaveAskState), CTRL_CODE_ASK,0,3);
//c485_write_cmd(&GV_CommSlaveAskState.A_Addr, sizeof(GV_CommSlaveAskState), CTRL_CODE_ASK,1);
	ResumeTaskHandler(&AskUploadDataovertimefun);
	ResumeTaskHandler(&Handle_COMMON_DMA_USART_COM01_Send);
}
else
{
	
	GV_HardwareState.hard_board_nowActive=0;
GV_CommSlaveAskState.A_Addr=0xfd;
//c485_write_cmd(&GV_CommSlaveAskState.A_Addr, sizeof(GV_CommSlaveAskState), CTRL_CODE_ASK,1);
	com_uart485_write_cmd_print(&GV_CommSlaveAskState.A_Addr, sizeof(GV_CommSlaveAskState), CTRL_CODE_ASK,0,4);
	SuspendTaskHandler(&AskUploadDataovertimefun);
	SuspendTaskHandler(&Handle_COMMON_DMA_USART_COM01_Send);
	
//	SYSTEM_DEBUG("\n  +++++++++error    %d   %d \n",GV_CommSlaveAskState.A_Addr,GV_HardwareState.hard_board_nowActive);
    // 没有比它更大的选中电池
}


//	SYSTEM_DEBUG_BINARY(GV_ComuBoardState.commu_needfinishwork_FLAG,"PPPPk ");


//GV_CommSlaveAskState.A_Addr=(**p_data)+1;


//GV_CommSlaveAskState.A_DataType=0x00;
//	SYSTEM_DEBUG("\n ----xxx  ,%d  \n",GV_CommSlaveAskState.A_Addr);
//if(GV_CommSlaveAskState.A_Addr==GV_HardwareState.hard_board_nowActive){
//	
//GV_HardwareState.hard_board_nowActive = i+1;//找到下一个被激活的板，给i,重要
//	GV_CommSlaveAskState.A_Addr=GV_HardwareState.hard_board_nowActive;//发送下一个地址
//	
////	SYSTEM_DEBUG("\n hard_board_nowActive  ,%d \n",GV_HardwareState.hard_board_nowActive);
////	SYSTEM_DEBUG_BINARY(GV_HardwareState.hard_board_whichIsActiveBit,"*****%d ",GV_HardwareState.hard_board_whichIsActiveBit);



//}else{
//	
//		GV_HardwareState.hard_board_nowActive = i+1;
//GV_CommSlaveAskState.A_Addr=GV_HardwareState.hard_board_nowActive;
//SYSTEM_DEBUG("\n 4s  ask get err    %d   %d \n",GV_CommSlaveAskState.A_Addr,GV_HardwareState.hard_board_nowActive);


//}

//findHighestSetBit
//	SYSTEM_DEBUG("\n hard_board_HightActiveBitNum  ,%d,%d \n", GV_CommSlaveAskState.A_Addr,GV_HardwareState.hard_board_HightActiveBitNum);
//Delay(5);
//if((GV_CommSlaveAskState.A_Addr<=GV_HardwareState.hard_board_count)&&(GV_CommSlaveAskState.A_Addr<=GV_HardwareState.hard_board_HightActiveBitNum)){
//	
////	SYSTEM_DEBUG("\n co next %d ",GV_CommSlaveAskState.A_Addr );
//	com_uart485_write_cmd_print(&GV_CommSlaveAskState.A_Addr, sizeof(GV_CommSlaveAskState), CTRL_CODE_ASK,0,1);
////c485_write_cmd(&GV_CommSlaveAskState.A_Addr, sizeof(GV_CommSlaveAskState), CTRL_CODE_ASK,1);
//	ResumeTaskHandler(&AskUploadDataovertimefun);
//}else{
////	SYSTEM_DEBUG("\n co over \n");
//GV_HardwareState.hard_board_nowActive=0;
//GV_CommSlaveAskState.A_Addr=0xfd;
////c485_write_cmd(&GV_CommSlaveAskState.A_Addr, sizeof(GV_CommSlaveAskState), CTRL_CODE_ASK,1);
//	com_uart485_write_cmd_print(&GV_CommSlaveAskState.A_Addr, sizeof(GV_CommSlaveAskState), CTRL_CODE_ASK,0,1);
//	SuspendTaskHandler(&AskUploadDataovertimefun);
//	SuspendTaskHandler(&Handle_COMMON_DMA_USART_COM01_Send);
//	
//}



};









void s485_SendSlaveAskdataAfter50MS(void){
//GV_CommSlaveAskState.A_Addr=1;//
//	SYSTEM_DEBUG(" nnn   %d",GV_HardwareState.hard_board_count);
//	GV_HardwareState.hard_board_whichIsActiveBit |= (1 << i);
//	int i;
// for ( i = 0; i < GV_HardwareState.hard_board_count; i++) {
//        if (((GV_HardwareState.hard_board_whichIsActiveBit & (1 << i)) != 0)&&(i<GV_HardwareState.hard_board_HightActiveBitNum)) {//找到第一块被激活的板号
//	
//					GV_HardwareState.hard_board_nowActive=i+1;

//            break;//判断首次出现1的情况
//        }
//				 if(i==GV_HardwareState.hard_board_HightActiveBitNum){
//					 
////				SuspendTaskHandler(&Handle_SendSlaveAskdataAfter50MS);
////					 i=0;
//					 
////					 GV_HardwareState.hard_board_nowActive=i;
//					 
//// SYSTEM_DEBUG("      no board active--- error  =%d",GV_HardwareState.hard_board_HightActiveBitNum);
////					 SYSTEM_DEBUG_BINARY(GV_HardwareState.hard_board_whichIsActiveBit,"hard_board_whichIsActiveBit");
////					 SYSTEM_DEBUG_BINARY(GV_HardwareState.hard_board_HightActiveBitNum,"hard_board_HightActiveBitNum");
//					 return;
// }
//    }
 GV_CommSlaveAskState.A_Addr=0;
uint8_t nextBatt = FindNextBattAllGroup(GV_CommSlaveAskState.A_Addr);
if (nextBatt != 0U)
{
	GV_CommSlaveAskState.A_Addr=nextBatt;
    // nextBatt 就是结果
}
else
{
	SYSTEM_DEBUG("\n  +++++++++error    %d   %d \n",GV_CommSlaveAskState.A_Addr,GV_HardwareState.hard_board_nowActive);
    // 没有比它更大的选中电池
}					
//GV_CommSlaveAskState.A_Addr=GV_HardwareState.hard_board_nowActive;
//	SYSTEM_DEBUG(" nnn   3");
	
//GV_CommSlaveAskState.A_Addr=4;//*******123456789
GV_CommSlaveAskState.A_DataType=0x00;

//SYSTEM_DEBUG(" ==s485_SendSlaveAskdataAfter50MS   2");
//c485_write_cmd_print(&GV_CommSlaveAskState.A_Addr, sizeof(GV_CommSlaveAskState), CTRL_CODE_ASK,1,EM_NotPrint);
com_uart485_write_cmd_print(&GV_CommSlaveAskState.A_Addr, sizeof(GV_CommSlaveAskState), CTRL_CODE_ASK,0,6);
}















