#ifndef _BOOT_INF_H
#define _BOOT_INF_H

#include "MAIN.h"
#include "Can_Inf.h"
#include "Flash_Inf.h"

typedef struct
{
	uint16 ProgOkCounter;
	uint16 ProgCounter;
	uint8  FingerPrintInf[14];
	uint8  ProgDate[4];
	uint8  BakBuf[102];
	uint8  AppValidFlag[4];
}Fls_WriteDIDPara;
extern uint8 WriteFlashFlag;
extern Fls_WriteDIDPara  BootDIDPara;
#define		APP_ExtProgFlag_ADDR       	0x00e02000U
#define     BootProtocolCortex      	1
#define     BootProtocolManu        	2

//跳转到Appl区域代码
void BOOT_vJumpApp(void);

//复位函数
void MCU_SoftReset(void);

void BOOT_vDoReset(void);

//判定并执行跳转APP，应放在MAIN函数最开始
void BOOT_vInit(void);

//准备进入UDS诊断，开始初始化。应放在硬件初始化后面
void BOOT_vUdsInit(void);

//BOOT主程序1ms循环函数
void BOOT_HOOK_0d125ms(void);

//CAN初始化
void CAN_vUdsInit(void);
void CheckUserProFlag(void);
void Get_ExtProgReq_AppValid_Flag(void);
void ExtProgReq(void);
boolean ExtProgReq_FinishHandle(void);
void ExtProgReq();

#endif
