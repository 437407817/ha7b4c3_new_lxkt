#include "./service/MiddleTransferFun.h"

#include "./sys/bsp_systime.h"   


 #include "./sys/sysio.h"
  
#include "./global/GV_enum.h" 
#include "./io/bsp_io_output.h" 

#include "./project_API/hardware_interface_api.h"   

#include "./io/bsp_io_output.h" 
#include <stdint.h>
#include "./pro_com/usart_485_232_send.h"


extern str_CommSendToSlaveBoardState GV_CommSendToSlaveBoardState;
extern str_SendSlaveDownloadState	GV_SendSlaveDownloadState;
extern str_ScreenSetRunState GV_ScreenSetRunBoardState;
/*
typedef struct 
{
uint8_t CommS_Addr;//0XFE=广播地址
uint8_t Effective;//保留//B0:1=第一单元报文有效，0=无效；B1：1=第二单元报文有效，0=无效；B2：1=第三单元报文有效，0=无效；B3：1=第四报文有效，0=无效  5
uint16_t SingleBattRun[8];
uint8_t Vol_difference[8];
uint8_t RunCount_polar[8];
uint8_t S_Run[8];//0=停止；1=并充；2=并放；3=均衡；
uint8_t BattNum[8];//共12组(每个板子电池个数)

uint16_t StopParalleltChargeVol[8];//共12组并充截止电压 mV
uint16_t AlarmParalleltChargeVol[8];//共12组并充报警上限电压 mV


uint16_t 	com_LowVoltageAlarm[8];

	
uint16_t ChargeCurrent[8];//并充电流 mA
//	


uint16_t StopCapacity[8];//	//容量截止 0.1Ah

uint16_t StopTime[8];//	//时间截止 0.1Ah

}str_CommSendToSlaveBoardState;
typedef struct 
{
uint8_t Addr;//0XFE=广播地址；0X01、0X02……0X0C 共4个单元  4 
uint8_t Effective;//B0:1=第一单元报文有效，0=无效；B1：1=第二单元报文有效，0=无效；B2：1=第三单元报文有效，0=无效；B3：1=第四报文有效，0=无效  5
uint8_t Reserve1;//保留 6
uint8_t Reserve2;//保留 7
uint32_t SingleBattRun[4];// B1B0：第1支电池，00=停止；1=充电；2=放电；3=均衡：B3B2：第2支电池，00=停止；1=充电；2=放电；3=均衡； B5B4：第3支电池，00=停止；1=充电；2=放电；3=均衡：B7B6：第4支电池，00=停止；1=充电；2=放电；3=均衡；……；B17B16：第9支电池，00=停止；1=充电；2=放电；3=均衡：B19B18：第10支电池，00=停止；1=充电；2=放电；3=均衡；B21B20：第11支电池，00=停止；1=充电；2=放电；3=均衡；B23B22：第12支电池，00=停止；1=充电；2=放电；3=均衡；8
uint8_t DifferentialVoltage[4]; //压差   24
uint8_t Polarization[4]; // B7：1=极化 28
uint8_t BattNum[4];//32   保留不用
uint16_t Run[4];//7=断电恢复运行（断电再上电后继续运行）；8=仅传参数，命令无效（上电开始发送，平时不发）  36
uint16_t StopParalleltChargeVol[4];//截止电压 mV  44
uint16_t Cur[4];//电流 mA  52
uint16_t TrickleCur[4];//涓电流 mA  60
uint16_t HighAlarmParalleltChargeVol[4];//高压报警上限电压 mV  68
uint16_t lowAlarmParalleltChargeVol[4];//低压报警上限电压 mV  76
uint16_t StopCapacity[4];//容量截止 0.1Ah  84
uint16_t StopTime[4];//时间截止 单位：分钟  92
}str_SendSlaveDownloadState;

*/


#if 0

/**
 * @brief 将板状态 S_Run + SingleBattRun(板号下标) 打包到下发结构体 SingleBattRun
 * 板号 0~3 依次填入 GV_SendSlaveDownloadState.SingleBattRun[0] ~ [3]
 * 每个 uint32_t：bit[2*k : 2*k+1] 为第 k 号电池（k=0~11，共12支）运行模式
 * 模式：0停止，1并充，2并放，3均衡
 */
void Pack_BoardRun_To_DownloadSingleBattRun(void)
{
    uint8_t board_no;
    uint8_t batt_bit;

    // 先清空目标
    for (board_no = 0; board_no < 4; board_no++)
    {
        GV_SendSlaveDownloadState.SingleBattRun[board_no] = 0U;
    }

    // 只处理前 4 块板，对应目标 4 个 uint32_t
    for (board_no = 0; board_no < 4; board_no++)
    {
        uint16_t batt_valid_bits = GV_CommSendToSlaveBoardState.SingleBattRun[board_no];
        uint8_t  run_mode        = GV_CommSendToSlaveBoardState.S_Run[board_no];
        uint32_t pack_val        = 0U;

        // 限制模式只取 0~3
        if (run_mode > 3U)
        {
            run_mode = 0U;
        }

        // 遍历 12 支电池：bit0 ~ bit11
        for (batt_bit = 0; batt_bit < 12; batt_bit++)
        {
            if ( (batt_valid_bits & (1U << batt_bit)) != 0 )
            {
                // 该电池有效，填入当前板的运行模式
                pack_val |= ( (uint32_t)run_mode ) << (batt_bit * 2U);
            }
            else
            {
                // 无效，保持 0（停止）
                // 不用操作，默认就是 0
            }
        }

        /* 如果需要 bit14【该组全部启动】强制全部打开，取消下面注释
        if (batt_valid_bits & (1U << 14))
        {
            for (batt_bit = 0; batt_bit < 12; batt_bit++)
            {
                pack_val |= ( (uint32_t)run_mode ) << (batt_bit * 2U);
            }
        }
        */

        GV_SendSlaveDownloadState.SingleBattRun[board_no] = pack_val;
    }
}
#endif

/**
 * @brief 拷贝参数 + 打包电池运行状态
 * 源：GV_CommSendToSlaveBoardState
 * 目标：GV_SendSlaveDownloadState
 * 映射表：
 *  CommS_Addr              → Addr
 *  Effective               → Effective
 *  Vol_difference[]        → DifferentialVoltage[]
 *  RunCount_polar[]        → Polarization[]
 *  BattNum[]               → BattNum[]
 *  StopParalleltChargeVol[]→ StopParalleltChargeVol[]
 *  AlarmParalleltChargeVol → HighAlarmParalleltChargeVol
 *  com_LowVoltageAlarm     → lowAlarmParalleltChargeVol
 *  StopCapacity[]          → StopCapacity[]
 *  StopTime[]              → StopTime[]
 *  S_Run + SingleBattRun   → SingleBattRun（按之前打包逻辑，板0~3）
 */
void CopyAndPack_SlaveStateTransfer(uint8_t now_mode)
{
    uint8_t board_no;
    uint8_t batt_bit;

    // 基础地址+有效标志
    GV_SendSlaveDownloadState.Addr = GV_CommSendToSlaveBoardState.CommS_Addr;
    GV_SendSlaveDownloadState.Effective = GV_CommSendToSlaveBoardState.Effective;

    // 数组拷贝：只拷贝目标长度 4（目标结构体数组都是 [4]）
    for (board_no = 0; board_no < 4; board_no++)
    {
        GV_SendSlaveDownloadState.DifferentialVoltage[board_no] = GV_CommSendToSlaveBoardState.Vol_difference[board_no];
        GV_SendSlaveDownloadState.Polarization[board_no]       = GV_CommSendToSlaveBoardState.RunCount_polar[board_no];
        GV_SendSlaveDownloadState.BattNum[board_no]             = GV_CommSendToSlaveBoardState.BattNum[board_no];

        GV_SendSlaveDownloadState.StopParalleltChargeVol[board_no]    = GV_CommSendToSlaveBoardState.StopParalleltChargeVol[board_no];
        GV_SendSlaveDownloadState.HighAlarmParalleltChargeVol[board_no] = GV_CommSendToSlaveBoardState.AlarmParalleltChargeVol[board_no];
        GV_SendSlaveDownloadState.lowAlarmParalleltChargeVol[board_no]  = GV_CommSendToSlaveBoardState.com_LowVoltageAlarm[board_no];

        GV_SendSlaveDownloadState.StopCapacity[board_no] = GV_CommSendToSlaveBoardState.StopCapacity[board_no];
        GV_SendSlaveDownloadState.StopTime[board_no]     = GV_CommSendToSlaveBoardState.StopTime[board_no];
    }

    // 清空打包目标
    for (board_no = 0; board_no < 4; board_no++)
    {
        GV_SendSlaveDownloadState.SingleBattRun[board_no] = 0U;
    }

    // 打包板 0~3：SingleBattRun + S_Run → SingleBattRun
    for (board_no = 0; board_no < 4; board_no++)
    {
        uint16_t batt_valid_bits = GV_CommSendToSlaveBoardState.SingleBattRun[board_no];
        uint8_t  run_mode        = GV_CommSendToSlaveBoardState.S_Run[board_no];
        uint32_t pack_val        = 0U;
				
        if (run_mode > 3U)
        {
            run_mode = 0U;
        }

        // bit0~bit11 对应 12 节电池
        for (batt_bit = 0; batt_bit < 12; batt_bit++)
        {
            if ((batt_valid_bits & (1U << batt_bit)) != 0)
            {
                pack_val |= ((uint32_t)run_mode) << (batt_bit * 2U);
            }
        }

        GV_SendSlaveDownloadState.SingleBattRun[board_no] = pack_val;
//				if(now_mode==EM_RunState_SendPar){
//				GV_SendSlaveDownloadState.Run[board_no]= EM_RunState_SendPar;
//				}else if(now_mode==EM_RunState_ShutOfResume){
//				GV_SendSlaveDownloadState.Run[board_no]= EM_RunState_ShutOfResume;
//				}
				
				if(now_mode==EM_RunState_Run){
				GV_SendSlaveDownloadState.Run[board_no]= GV_ScreenSetRunBoardState.Set_NowSingleRunState[board_no];
				}else{
				GV_SendSlaveDownloadState.Run[board_no]= now_mode;
				}
				
    }
}



void SendCommu485data(uint8_t now_mode){


CopyAndPack_SlaveStateTransfer(now_mode);
//	comu_Sendslave_Rundata();
com_uart485_write_cmd_print(&GV_SendSlaveDownloadState.Addr, sizeof(GV_SendSlaveDownloadState), CTRL_CODE_SET,0,2);
	
}




void comu_Sendslave_Rundata(void){


	//GV_CommSendToSlaveBoardState  StopParalleltChargeVol
	//	memcpy(&GV_ScreenSetRunBoardState.Set_AllUpperLimitParallelVol,&TMP_EEpromSettingState.EEP_AllUpperLimitParallelVol,EEPROM_SettingSaveDataCount);
	
//		    for (int i = 0; i < 8; i++)
//    {
//        GV_CommSendToSlaveBoardState.DischargeCurrent[i] = 0 - BigD_GV_CommSlaveBoardState.DischargeCurrent[i];
//    }
	//	SYSTEM_INFO("\n %d=0=%d  \n",GV_CommSendToSlaveBoardState.ChargeCurrent[0],GV_CommSendToSlaveBoardState.DischargeCurrent[0]);
	//SYSTEM_INFO("\n %d=1=%d  \n",GV_CommSendToSlaveBoardState.ChargeCurrent[1],GV_CommSendToSlaveBoardState.DischargeCurrent[1]);
	
	//SYSTEM_INFO("\n %d=2=%d  \n",sizeof(BigD_GV_CommSlaveBoardState),sizeof(GV_CommSendToSlaveBoardState));
	
	
	
	

//	
//	StructCopyAndVpReserve((uint8_t *)&BigD_GV_CommSlaveBoardState,(uint8_t *)&GV_CommSendToSlaveBoardState,sizeof(GV_CommSendToSlaveBoardState),BigD_GV_CommSlaveBoardState.StopParalleltChargeVol,12*10);//16*8
//	
//	StructOnlyVpReserve((uint8_t *)&BigD_GV_CommSlaveBoardState.SingleBattRun,16);

	

	
	
	
//	memmove(&BigD_GV_CommSlaveBoardState__packed,&BigD_GV_CommSlaveBoardState,19);
//	memmove(&BigD_GV_CommSlaveBoardState__packed.StopParalleltChargeVol,&BigD_GV_CommSlaveBoardState.StopParalleltChargeVol,128);
//	
	
//	_485_A_TX_EN();
//	delay_ms(100);
	//c485_write_cmd(&GV_CommSendToSlaveBoardState.Addr,sizeof(GV_CommSendToSlaveBoardState), CTRL_CODE_SET);
	
//	for(uint16_t i=0;i<4;i++){
//	c485_write_cmd_print(&BigD_GV_CommSlaveBoardState.CommS_Addr,sizeof(BigD_GV_CommSlaveBoardState), CTRL_CODE_SET,0,0);
//		if(i!=4){
//			delay_ms(100);
//		}
//	
//	}
//	_485_A_RX_EN();
//		
//	void* frame=&BigD_GV_CommSlaveBoardState.CommS_Addr;
//	SYSTEM_INFO("\n **********-----485-----**********\n");

	

//		SYSTEM_DEBUG_ARRAY_MESSAGE((uint8_t*)frame,sizeof(BigD_GV_CommSlaveBoardState)," 485 send=");
//		
//	frame=NULL;


}
























/*********************************************END OF FILE**********************/
