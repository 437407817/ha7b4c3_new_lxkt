#include "./service/Com485Dis.h"

#include "./sys/bsp_systime.h"   


 #include "./sys/sysio.h"
  

#include "./io/bsp_io_output.h" 

#include "./project_API/hardware_interface_api.h"   

#include "./io/bsp_io_output.h" 
#include <stdint.h>



// 5A A5 13 10 01 00 00 00 25 0B   00 00 00 00 00 00 00 00 18 00   1E B2

void COM01dataswitch(uint8_t num,uint8_t** p_data,uint8_t Concise_num,uint8_t** p_Concise_p_data){

		uint8_t	Commandcode=p_data[0][0];
//	uint16_t num_t=num-2;

	
	SYSTEM_DEBUG_ARRAY_MESSAGE(*p_data,num,"   485_get Commandcode =%x %d",Commandcode,num);
//	SYSTEM_DEBUG_ARRAY_MESSAGE(*p_Concise_p_data,Concise_num,"   screen_get Concise_ADDR =%x %d",addr,Concise_num);
//	num-=5;
switch(Commandcode){

//	case EM_Button_Mode_Select:   MaintainState_Select(Concise_num,*p_Concise_p_data); break;
	
	case 0x10: s485GetData_Dispose(p_Concise_p_data,Concise_num); break;
	
		default:  break;
	
	
}
	

}

































/*********************************************END OF FILE**********************/
