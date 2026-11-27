#include<stdlib.h>
#include<string.h>
#include "Uds_User_Include.h"
#include "SA_Algorithm.h"



Struct_Uds_SID_SA_Info	st_Uds_SID_SA_Info;	/*UDS SID_SA信息*/
uint8	ui8_Uds_Seed[4U];	/*Seed Buf*/
uint8   ui8_Uds_Key[4U];   /*Seed Buf*/
/*************************************************************************/
/*
Function:		void UdsFunc_SID_SA_SUBID_RSD_Callback
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_SA_SUBID_RSD服务回调

Parameters: 	ui8_pInd(不含SID和SubID)
				ui8_pRes(不含SID和SubID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_SA_SUBID_RSD_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	uint32 	ui32_Cur_STM_TIM0;	/*当前STM_TIM0值*/

	//ULOCK或工厂模式状态下Seed返回0x00，否则返回STM_TIM0值
	if(st_Uds_SID_SA_Info.b_Security_Locked == FALSE)  //||ui8_Boot_Version[2U]==0)
	{
		ui8_Uds_Seed[0U] = 0x00U;
		ui8_Uds_Seed[1U] = 0x00U;
		ui8_Uds_Seed[2U] = 0x00U;
		ui8_Uds_Seed[3U] = 0x00U;
	}
	else
	{
	    srand(ui32_Seed_Value);
	    ui32_Cur_STM_TIM0 = rand(); /*取值*/
		ui8_Uds_Seed[0U] = (uint8)(ui32_Cur_STM_TIM0 / 0x100U / 0x100U / 0x100U);
		ui8_Uds_Seed[1U] = (uint8)(ui32_Cur_STM_TIM0 / 0x100U / 0x100U);
		ui8_Uds_Seed[2U] = (uint8)(ui32_Cur_STM_TIM0 / 0x100U);
		ui8_Uds_Seed[3U] = (uint8)(ui32_Cur_STM_TIM0);
	}

	st_Uds_SID_SA_Info.b_RequestSeedFlag = TRUE;	/*request seed标志完成*/

	/*回应数据*/
	ui16_pResLen[0U] = 4U;
	ui8_pRes[0U] = ui8_Uds_Seed[0U];
	ui8_pRes[1U] = ui8_Uds_Seed[1U];
	ui8_pRes[2U] = ui8_Uds_Seed[2U];
	ui8_pRes[3U] = ui8_Uds_Seed[3U];
	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/

	b_Return = E_OK;	/*回调函数执行完毕*/

	return	b_Return;
}

/*************************************************************************/
/*
Function:		void UdsFunc_SID_SA_SUBID_SK_Callback
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_SA_SUBID_SK服务回调

Parameters: 	ui8_pInd(不含SID和SubID)
				ui8_pRes(不含SID和SubID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_SA_SUBID_SK_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	uint8	ui8_Loop_1;	/*循环计数器*/

	if(st_Uds_SID_SA_Info.b_RequestSeedFlag == TRUE)
	{

		if(Get_BootProtocolType() == BootProtocolCortex) //COTEXR的诊断协议
		{
	        //不同安全算法，依据BT版本选择
			seedToKey_Cortex(ui8_Uds_Seed,4,ui8_Uds_Key);
	    }
		else
		{
			seedToKey_FotonEHB(ui8_Uds_Seed,4,ui8_Uds_Key);
		}

		for(ui8_Loop_1 = 0U; ui8_Loop_1 < 4U; ui8_Loop_1++)
		{
			if(ui8_pInd[ui8_Loop_1] != ui8_Uds_Key[ui8_Loop_1])
			{
				break;
			}
		}

		if(ui8_Loop_1 < 4U)
		{
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_IK;	/*密钥错误响应*/
		}
		else
		{
			st_Uds_SID_SA_Info.b_RequestSeedFlag = FALSE;	/*request seed标志清除*/
			st_Uds_SID_SA_Info.b_Security_Locked = FALSE;	/*密钥解除锁定*/

			/*回应数据*/
			ui16_pResLen[0U] = 0U;
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
		}
	}
	else
	{
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_RSE;	/*请求顺序错误响应*/
	}

	b_Return = E_OK;	/*回调函数执行完毕*/

	return	b_Return;
}
///////////////////////////////////////////////////////////////////////////////////////

