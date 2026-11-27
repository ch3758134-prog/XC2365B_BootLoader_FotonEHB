#include "MAIN.h"
#include "Bootload_Inf.h"
#include "WDT.h"

void main(void)
{
u8 buf[8] = {0};
	MAIN_vInit();
    //BOOT_vJumpApp();
#if(Power_Type==Power_SBC1076)
	Power_SBC1076_Init();
#endif
	//BOOT_vJumpApp();
	//Flash_Init(FLASH_USERSTART_ADDRESS);
	BOOT_vUdsInit();
	GPT1_vStartTmr(GPT1_TIMER_4);
	while(1)
	{
		if(timer_0d125ms_query() == 1)
		{
			BOOT_HOOK_0d125ms();
		}
		if(timer_10ms_query() == 1)
		{
#if _Can_Baud_Self
			CanBaud_Change();
#endif
#if(Power_Type==Power_SBC1076)
			SBC_Power_ctrl();
#else if(Power_Type == Power_LDO)
			//WDT_vServiceWDT();
#endif
		}
	}

} //  End of function main




