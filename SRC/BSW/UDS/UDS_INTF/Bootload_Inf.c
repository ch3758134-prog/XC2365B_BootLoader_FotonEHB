#include "Uds_User_Include.h"
//#define canSend_debug  0


extern void ClearAppValidFlag(void);
extern void BOOT_ApplIsValid_goApp(void);
extern void BOOT_HardReset_goApp(void);

//用于复位最初始时判定是否立即进入APP
boolean  ExtProgReqFlag = FALSE;
boolean  AppIsValidFlag = FALSE;

boolean ProFinishFlag = FALSE;
uint32  AppCodeCheckSum = 0;
uint16 AppExtProgReqFlag = 0;
Fls_WriteDIDPara  BootDIDPara;

////////////////////////////////////////////////////////////////////////////////////////////
u16 AdcReadRegValue = 0;
//跳转到应用程序
void BOOT_vJumpApp(void)
{
	 //DisableInterrupts;
	 PSW_IEN = 0;
	 CAN_NCR0 = CAN_NCR0 | 0x0010;
	 CAN_NCR0 |= 0x0041;
	 CAN_NCR0 = 0;

	 GPT12E_T2IC_IE = 0;
	 GPT12E_T3IC_IE = 0;
	 GPT12E_T4IC_IE = 0;

	 CAN_0IC_IE = 0;
/////////////////////////////////////////////////////////////////
	 CPUCON1 &= 0xFFF7;
	 VECSEG = 0xc1;
	 __asm("JMPS 0xc1,0x0000");
}

void MCU_SoftReset(void)
{
	MAIN_vUnlockProtecReg();
	SCU_RSTCON0 = 0x3000;
	SCU_SWRSTCON |= 0x0003;
	VECSEG = 0xC0;
	MAIN_vLockProtecReg();
	PSW_IEN = 0; //关闭总中断
	__asm( "SRST" );
}

//复位 看门狗复位
void BOOT_vDoReset(void)
{
#if(Power_Type==Power_SBC1076)
	SBC_RST();
#elif(Power_Type==Power_LDO)
	//SCU_WDTREL = 0xFFFC;
	MCU_SoftReset();
#endif
}
/*********************************************************************************************
*函数名    :
*功能      :检测用户程序区是否下载完成
*输入      :
*返回      :
*备注      :
*日期      :
**********************************************************************************************/
void CheckUserProFlag(void) //0xFFFE0F
{
   int i;
   uint8	UserProFlagCheck[4];

   for(i=0;i<9;i++)
   {
	   BootDIDPara.FingerPrintInf[i] = *(u8 far *)(FLASH_FingerPrintInf_ADDRESS + i);
   }
   BootDIDPara.ProgCounter= *(u8 far *)FLASH_ProgCounter_ADDRESS;
   AppExtProgReqFlag = *(u16*)(APP_ExtProgFlag_ADDR);
   if(AppExtProgReqFlag == 0x5a5a)
   {
       ExtProgReqFlag = TRUE;//有外部编程请求
       *(u16*)APP_ExtProgFlag_ADDR = 0;
       AppIsValidFlag = FALSE;
       st_Uds_SID_DSC_Info.ui8_Active_Session = UDS_PROGRAMMING_SESSION_ACTIVE;//有外部编程请求，将会话模式设置为编程模式
       st_Uds_Dcm_Info.ui16_S3_Timer = UDS_S3_SERVER_MAX;

   }
   else
   {
	   UserProFlagCheck[0] = Fls_Read(FLASH_LIMIT_ADDRESS - 1);
	   UserProFlagCheck[1] = Fls_Read(FLASH_LIMIT_ADDRESS - 2);
	   UserProFlagCheck[2] = Fls_Read(FLASH_LIMIT_ADDRESS - 3);
	   UserProFlagCheck[3] = Fls_Read(FLASH_LIMIT_ADDRESS - 4);
	//CalAppCodeSum();
	//AppCodeCheckSum = *(u32*)(FLASH_LIMIT_ADDRESS - 4);
	//if((UserProFlagCheck[0] == sumByte[0])&&(UserProFlagCheck[1] == sumByte[1])&&(UserProFlagCheck[2] == sumByte[2])&&(UserProFlagCheck[3] == sumByte[3]))
    //if(AppCodeCheckSum != 0xffffffff)

	  if((UserProFlagCheck[0] == 0x78)&&(UserProFlagCheck[1] == 0x56)&&(UserProFlagCheck[2] == 0x34)&&(UserProFlagCheck[3] == 0x12))
	  {
		  AppIsValidFlag = TRUE;
	  }
	  else
	  {
		  AppIsValidFlag = FALSE;
	  }
   }
  // CAN_vTxTest();

}
///////////////////////////////////////////////////////////////////////////////////////////////////
boolean ExtProgReq_FinishHandle(void)
{
    uint16 oldCounter;
    uint16 i;
    uint8 *page;
    uint8 error;
    uint8 irq;

    /* A repeated successful FF01 must not program the status page again. */
    if((Fls_Read(FLASH_AppValidFlag_ADDRESS) == 0x12U) &&
       (Fls_Read(FLASH_AppValidFlag_ADDRESS + 1UL) == 0x34U) &&
       (Fls_Read(FLASH_AppValidFlag_ADDRESS + 2UL) == 0x56U) &&
       (Fls_Read(FLASH_AppValidFlag_ADDRESS + 3UL) == 0x78U))
    {
        return TRUE;
    }

    oldCounter = BootDIDPara.ProgCounter;
    BootDIDPara.AppValidFlag[0] = 0x12U;
    BootDIDPara.AppValidFlag[1] = 0x34U;
    BootDIDPara.AppValidFlag[2] = 0x56U;
    BootDIDPara.AppValidFlag[3] = 0x78U;
    if(BootDIDPara.ProgCounter < 255U)
    {
        BootDIDPara.ProgCounter++;
    }

    page = (uint8*)&BootDIDPara;
    irq = (uint8)PSW_IEN;
    DisableInterrupts;
    error = (uint8)Flash_ProgramPage(FLASH_APPVALIDFLAG_ADDRESS, page);
    PSW_IEN = irq;
    if(error == 0U)
    {
        for(i = 0U; i < PAGE_SIZE; i++)
        {
            if(Fls_Read(FLASH_APPVALIDFLAG_ADDRESS + (uint32)i) != page[i])
            {
                error = 1U;
                break;
            }
        }
    }

    if(error != 0U)
    {
        /* Do not leave a partly programmed status page as a valid APP.
           If this erase itself fails, flash integrity cannot be guaranteed. */
        irq = (uint8)PSW_IEN;
        DisableInterrupts;
        (void)Flash_erase_page(FLASH_APPVALIDFLAG_ADDRESS);
        PSW_IEN = irq;
        BootDIDPara.ProgCounter = oldCounter;
        for(i = 0U; i < 4U; i++)
        {
            BootDIDPara.AppValidFlag[i] = 0xFFU;
        }
        AppIsValidFlag = FALSE;
        return FALSE;
    }
    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
void ExtProgReq(void) //UdsFunc_SID_RC_DID_FF01_Callback中调用
{
    if(AppIsValidFlag == TRUE)
    {
        ExtProgReqFlag = TRUE;	//有外部编程请求
        AppIsValidFlag = FALSE;
    }
}


void ClearAppValidFlag(void)
{


}

//初始上电延迟bootStayTimeMs后，进入APP的判定
void BOOT_ApplIsValid_goApp(void)
{
	//要求诊断仪不在线，并且Appl未更新过
	//if((st_Uds_SID_TP_Info.b_TesterPresentFlag == FALSE) && (st_Uds_SID_TD_Info.b_ApplRefreashedFlag == FALSE))
	//if(st_Uds_SID_TD_Info.b_ApplRefreashedFlag == FALSE)
	if(st_Uds_SID_DSC_Info.ui8_Active_Session == UDS_DEFAULT_SESSION_ACTIVE)
	{
		if(AppIsValidFlag == TRUE)
		{		
		   BOOT_vJumpApp();
		}
	}	
}


//BOOT的UDS诊断在接收复位命令后进入APP，实时监测UDS复位flag
void BOOT_HardReset_goApp(void)
{
	if(st_Uds_SID_ER_Info.b_HardResetFlag == TRUE)
	{
		if(st_Uds_SID_ER_Info.u8_HardResetCnt > 0)
		{
			st_Uds_SID_ER_Info.u8_HardResetCnt--;
			if(st_Uds_SID_ER_Info.u8_HardResetCnt == 0)
			{
				if(CAN_vUdsTxDone()) //回复的MO已发送完成？
				{
					BOOT_vDoReset();
				}
			}
		}
	}
}

//extern unsigned char cal_crc_table(unsigned char *ptr, unsigned char len) ;

//准备进入UDS诊断，开始初始化。应放在硬件初始化后面
void BOOT_vUdsInit(void)
{
	ProFinishFlag = FALSE;
	UdsFunc_Init();				/*Uds初始化*/
	CheckUserProFlag();
	//ecc = cal_crc_table((u8*)FLASH_APPENTRY_ADDRESS,0x2d000);
}
uint8 ubData[8]={0,1,2,3,4,5,6,7};
//BOOT主程序1ms循环函数
void BOOT_HOOK_0d125ms(void)
{
	static uint8 hasEntryEol=0;
	static uint16 t_cyclecnt = 0;

#ifdef canSend_debug	
	static uint8 cnt10ms=0;

#endif	
	if(ExtProgReqFlag ==  FALSE)//外部没有编程请求
	{
        t_cyclecnt++;
        if(t_cyclecnt >= BootStayTimeMs)
        {
            t_cyclecnt= 0;
            BOOT_ApplIsValid_goApp();		/*判断Appl是否有效，有效就复位跳转到Appl执行*/
        }
	}
	ui32_Seed_Value++;
	UdsFunc_Receiver_Task();			/*Uds任务处理*/
	BOOT_HardReset_goApp();

	//判定是否有进入过诊断模式
//	if(st_Uds_SID_TP_Info.b_TesterPresentFlag == TRUE)
//		hasEntryEol=1;
//
//	if(hasEntryEol)
//	{
//		if(st_Uds_SID_TP_Info.b_TesterPresentFlag == FALSE)
//		{
//
//			hasEntryEol=0;
//		}
//	}
#ifdef canSend_debug	
	cnt10ms++;
	if(cnt10ms>=100)
	{
		cnt10ms=0;
		ubData[0] = st_Uds_SID_DSC_Info.ui8_Active_Session;
		ubData[1] = (uint8)st_Uds_Dcm_Info.ui16_S3_Timer;
		ubData[2] = (uint8)(st_Uds_Dcm_Info.ui16_S3_Timer>>8);
		ubData[3] = (uint8)AppExtProgReqFlag;
		ubData[4] = (uint8)(AppExtProgReqFlag>>8);
		//CAN_vTx78();
		Can_sendData(0x766,0,17,8,ubData);
	}
#endif	
}



