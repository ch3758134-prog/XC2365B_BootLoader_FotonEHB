#include "MAIN.h"


#if(Power_Type==Power_SBC1076  )
static u8  SBC_Status;
Sbc_CtrModeType CtrMode;

u8 Drv_Spi_Data_TxRxWord(u16 wdata,u16 *rdata) 
{

	u16 data_temp=0;

	U1C0_SSC_vSendData(wdata);
	*rdata = U1C0_SSC_uwGetData();
		
	return 1;
}



   /*********************************************************************************************
  *函数名    :
  *功能      : 读写SBC寄存器数据
  *输入      :
  *返回      :
  *备注      :
  *日期      :
  **********************************************************************************************/
u8 Drv_RWSBC_REG(u16 wrdata,u16 *rddata)
   {
		U1C0_SSC_vSendData(wrdata);
		if(rddata!=NULL) *rddata = U1C0_SSC_uwGetData();
		else (void)U1C0_SSC_uwGetData();
		return 0;
   }
  /*********************************************************************************************
  *函数名    :
  *功能      :SBC CAN开关控制
  *输入      : Active mode./  Lowpower mode
  *返回      :
  *备注      :
  *日期      :
  **********************************************************************************************/
  void SBC_CAN_ONOFF(u8 OnOff) 
  {
     u16 Redata;
     SBC_Status = Drv_RWSBC_REG(INT_Ctrl_Addr|READ_ONLY,&Redata);
     SBC_Status = Drv_RWSBC_REG(INT_Ctrl_Addr | READ_WRITE | (Redata & 0x0ff7) | (u16)(OnOff<<3),&Redata);
  }


  /*********************************************************************************************
  *函数名    :
  *功能      :获取当前SBC工作模式
  *输入      :
  *返回      :
  *备注      :
  *日期      :
  **********************************************************************************************/
  Sbc_CtrModeType GetSBC_CtrMode(void)
  {
     u16 Redata;
     SBC_Status = Drv_RWSBC_REG(MODE_Ctrl_Addr|READ_ONLY,&Redata);
     return  (Sbc_CtrModeType)((u8)(Redata>>10)&0x03);
  }

  /*********************************************************************************************
  *函数名    :
  *功能      :SBC进入指定工作 MODE 
  *输入      : 00: Standby mode 01: Sleep mode  10: Normal mode; V2 off 11: Normal mode; V2 on
  *返回      :
  *备注      :
  *日期      :
  **********************************************************************************************/
  void SBC_EnterSpecMode(Sbc_CtrModeType Mode) 
  {                                                      
     u16 Redata;
     /*
     if(Power_INTN_State() == 1)
     {
      
       SBC_Status = Drv_RWSBC_REG(INT_Status_Addr|READ_ONLY,&Redata);
     }
     */
     SBC_Status = Drv_RWSBC_REG(MODE_Ctrl_Addr|READ_ONLY,&Redata);
     SBC_Status = Drv_RWSBC_REG(MODE_Ctrl_Addr | READ_WRITE | (Redata & 0x03ff) | (u16)(Mode<<10),&Redata);
     /*
     if(Power_INTN_State() == 1)
     {
      
       SBC_Status = Drv_RWSBC_REG(INT_Status_Addr|READ_ONLY,&Redata);
     }
     CtrMode = GetSBC_CtrMode();
     */
  }
  /*********************************************************************************************
  *函数名    :
  *功能      :获取当前V1,V2,WAKEUP1,WAKEUP2端口电压状态
  *输入      :
  *返回      :
  *备注      :
  *日期      :
  **********************************************************************************************/
  u8 GetSBC_VStatus(void)
  {
     u16 Redata;
     SBC_Status = Drv_RWSBC_REG(WD_Status_Addr|READ_ONLY,&Redata);
     return  ((u8)Redata);
  }
   /*********************************************************************************************
  *函数名    :
  *功能      :获取当前中断挂起标志位并清除
  *输入      :
  *返回      :
  *备注      :
  *日期      :
  **********************************************************************************************/
  u16 GetSBC_IntPendStatus(void)
  {
     u16 Redata;
     SBC_Status = Drv_RWSBC_REG(INT_Status_Addr|READ_ONLY,&Redata);
     SBC_Status = Drv_RWSBC_REG(INT_Status_Addr |READ_WRITE | 0x0fff,NULL);//请中断标志 
     return  Redata;
  }

  /*********************************************************************************************
  *函数名    :
  *功能      :SBC看门狗喂狗时间配置
  *输入      :
  *返回      :
  *备注      :
  *日期      :
  **********************************************************************************************/

  void SBC_WdgInit(  Sbc_WdCtrModeType Sbc_WdCtrMode,Sbc_WdPeriodType  Sbc_WdPeriod) 
  {
     //u16 Redata;
     //SBC_Status = Drv_RWSBC_REG(WD_Status_Addr|READ_ONLY,&Redata);
     SBC_Status = Drv_RWSBC_REG(WD_Status_Addr | READ_WRITE |(u16)(Sbc_WdCtrMode<<11) |(u16)(Sbc_WdPeriod<<8),0);
  }

  /*********************************************************************************************
  *函数名    :
  *功能      :SBC（喂狗）
  *输入      :
  *返回      :
  *备注      :只有WDOF为低电平时才启动喂狗
  *日期      :
  **********************************************************************************************/

  void SBC_RefreshWdg(void) 
  {
     u16 Redata;
     SBC_Status = Drv_RWSBC_REG(WD_Status_Addr|READ_ONLY,&Redata);
     if((Redata & 0x0080) == 0) //WDOFF为低电平Watchdog开启时喂狗
     {
        SBC_Status = Drv_RWSBC_REG(WD_Status_Addr | READ_WRITE |(Redata & 0x0fff),0);
     }
  }                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    

  /*********************************************************************************************
  *函数名    :
  *功能      :SBC复位
  *输入      :
  *返回      :
  *备注      :
  *日期      :
  **********************************************************************************************/

  void SBC_RST(void)
  {
     u16 Redata;
     SBC_Status = Drv_RWSBC_REG(WD_Status_Addr|READ_ONLY,&Redata);
     if(Redata & 0x0080)  //Watchdog关闭模式
     {
        SBC_Status = Drv_RWSBC_REG(WD_Status_Addr | READ_WRITE |(Redata & 0x0fff),0); //BIT7 写1产生一个系统复位
     }
     else  // Watchdog运行 Nomor模式  改变WMC的值复位
     {
        if(Redata & 0x0800)
        {
           Redata = Redata &(~0x0800);
        }
        else
        {
          Redata = Redata | 0x0800;
        }
        SBC_Status = Drv_RWSBC_REG(WD_Status_Addr | READ_WRITE | (Redata & 0x0fff),NULL); 
     } 
  }
  /*********************************************************************************************
  *函数名    :
  *功能      :SBC初始化
  *输入      :
  *返回      :
  *备注      :
  *日期      :
  **********************************************************************************************/
  void SBC_Init(void) 
  {
      CtrMode = GetSBC_CtrMode();
	  
      SBC_Status = Drv_RWSBC_REG(WD_Status_Addr | READ_WRITE | 0x0c00,NULL);// Normal mode; V2 off
      SBC_Status = Drv_RWSBC_REG(MODE_Ctrl_Addr | READ_WRITE | 0x0800,NULL);
      CtrMode = GetSBC_CtrMode();
      SBC_Status = Drv_RWSBC_REG(INT_Ctrl_Addr  | READ_WRITE | 0x0058,NULL);//上升沿唤醒，CAN低功耗
      SBC_Status = Drv_RWSBC_REG(INT_Status_Addr |READ_WRITE | 0x0fff,NULL);//请中断标志 

  }
   void SBC_Power_ctrl(void) 
  {
  		   static u8 IgnLCnt = 0;
           u8 ignstate = 0;

           SBC_RefreshWdg();
           ignstate = GetSBC_VStatus() & 0x10;
           if(ignstate == 0) //
           {
               IgnLCnt++;
               if(IgnLCnt > 10)
               {
                 SBC_EnterSpecMode(SBC_MODE_Sleep );
               }
           }
           else
           {

               if(IgnLCnt > 0 && IgnLCnt < 10)
               {
                 IgnLCnt--;
               }
           }
  }



void Power_SBC1076_Init(void)
{
	SBC_Init();
	{
		SBC_EnterSpecMode(SBC_MODE_NORMAL_V2ON);
		CtrMode = GetSBC_CtrMode();
		SBC_CAN_ONOFF(CANON);
		SBC_WdgInit(SBC_WD_MODE_TIMEOUT,SBC_WD_4096MS );
	}
}
#endif