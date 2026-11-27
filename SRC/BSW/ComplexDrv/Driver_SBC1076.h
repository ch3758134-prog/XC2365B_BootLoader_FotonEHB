#ifndef _DRIVER_SBC1076_H_
#define _DRIVER_SBC1076_H_

#include "MAIN.h"

#if(Power_Type==Power_SBC1076  )
  #define CANON          0
  #define CANOFF         1


  #define READ_WRITE (0x0000 << 12)
  #define READ_ONLY  (0x0001 << 12)

  #define WD_Status_Addr  (0x0000 << 13)
  #define MODE_Ctrl_Addr  (0x0001 << 13)
  #define INT_Ctrl_Addr   (0x0002 << 13)
  #define INT_Status_Addr (0x0003 << 13)

  //sbc工作模式
  typedef enum {
    SBC_MODE_Standby = 0x00U,
    SBC_MODE_Sleep = 0x01U,
    SBC_MODE_NORMAL_V2OFF = 0x02U,
    SBC_MODE_NORMAL_V2ON = 0x03U
  } Sbc_CtrModeType;

  typedef enum {
    SBC_WD_MODE_WINDOW = 0x00U,
    SBC_WD_MODE_TIMEOUT = 0x01U
  } Sbc_WdCtrModeType;

  //正常工作情况下看门狗喂狗时间
  typedef enum {
    SBC_WD_8MS = 0x00U,
    SBC_WD_16MS = 0x01U,
    SBC_WD_32MS = 0x02U,
    SBC_WD_64MS = 0x03U,
    SBC_WD_128MS = 0x04U,
    SBC_WD_256MS = 0x05U,
    SBC_WD_1024MS = 0x06U,
    SBC_WD_4096MS = 0x07U
  } Sbc_WdPeriodType;

  typedef struct {
    unsigned                   :1;
    unsigned                   :1;
    unsigned                   :1;
    unsigned   WakeUp2_Status  :1;
    unsigned   WakeUp1_Status  :1;
    unsigned   V2_Status  :1;
    unsigned   V1_Status  :1;
    unsigned                   :1;
  }SBC_VStatus;


  typedef struct {
    Sbc_WdCtrModeType Sbc_WdCtrMode; 
    Sbc_WdPeriodType  Sbc_WdPeriod; 
  } Sbc_WatchdogConfigType;


  #define Normal_mode_v2_on    0x2ca0			//正常模式   v2有电压

  u8 Drv_Spi_Data_TxRxWord(u16 wdata,u16 *rdata) ;

  u8 Drv_RWSBC_REG(u16 reg,u16 *data);
  void SBC_CAN_ONOFF(u8 OnOff) ;
  Sbc_CtrModeType GetSBC_CtrMode(void);
  void SBC_EnterSpecMode(Sbc_CtrModeType Mode) ;
  u8 GetSBC_VStatus(void);
  u16 GetSBC_IntPendStatus(void);
  void SBC_WdgInit(  Sbc_WdCtrModeType Sbc_WdCtrMode,Sbc_WdPeriodType  Sbc_WdPeriod) ;
  void SBC_RefreshWdg(void) ;
  void SBC_RST(void);
  void SBC_Init(void) ;
  void SBC_Power_ctrl(void) ;
  void Power_SBC1076_Init(void);
#endif

#endif
