
#include "Uds_User_Include.h"

Struct_Uds_SID_DSC_Info	st_Uds_SID_DSC_Info;	/*UDS SID_DSC信息*/

/*************************************************************************/
/*
Function:		void UdsFunc_ChangeSession_Init(void)

Description: 	此函数用于切换Session时初始化

Parameters: 	void

Return:       	void

Return Values:  无

Remarks:

Example:
*/
void UdsFunc_ChangeSession_Init(void)
{
	st_Uds_SID_SA_Info.b_Security_Locked = TRUE;		/*初始化密钥为锁定状态*/
	st_Uds_SID_SA_Info.b_RequestSeedFlag = FALSE;		/*初始化request seed标志FALSE*/
	st_Uds_SID_SA_Info.b_SecurityFailCnt = 0;
	st_Uds_SID_RD_Info.b_ReqDownloadFlag = FALSE;                           /*初始化RequestDownload标志无效*/

	st_Uds_SID_TD_Info.b_TransferDataFlag = FALSE;							/*初始化TransferData标志无效*/
	st_Uds_SID_TD_Info.b_ApplRefreashedFlag = FALSE;							/*初始化Appl更新标志*/

	st_Uds_SID_TD_Info.b_FlashDrvValidFlag = FALSE;
	st_Uds_SID_TD_Info.b_FlashDrvDnldingFlag = FALSE;
	st_Uds_SID_TD_Info.b_AppCodeDnldingFlag  = FALSE;
	st_Uds_SID_TD_Info.b_FlashEraseFinishFlag  = FALSE;
}

/*************************************************************************/
/*
Function:		void UdsFunc_SID_DSC_SUBID_DS_Callback
				(uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_DSC_SUBID_DS服务回调

Parameters: 	ui8_pRes(不含SID和SubID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_DSC_SUBID_DS_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;

	if(st_Uds_SID_DSC_Info.ui8_Active_Session == UDS_PROGRAMMING_SESSION_ACTIVE)
	{
		/*复位*/
		st_Uds_SID_ER_Info.b_HardResetFlag = TRUE;		/*硬件复位标志有效*/
		st_Uds_SID_ER_Info.u8_HardResetCnt = 50;
		CAN_vUdsTxSt_Reset();
	}
	UdsFunc_ChangeSession_Init();	/*切换session初始化*/
	st_Uds_SID_DSC_Info.ui8_Active_Session = UDS_DEFAULT_SESSION_ACTIVE;

	/*回应数据*/
	ui16_pResLen[0U] = 4U;
	ui8_pRes[0U] = (uint8)(UDS_P2_SERVER_MAX / 0x100U);
	ui8_pRes[1U] = (uint8)(UDS_P2_SERVER_MAX);
	ui8_pRes[2U] = (uint8)(UDS_P2EX_SERVER_MAX / 0x100U);
	ui8_pRes[3U] = (uint8)(UDS_P2EX_SERVER_MAX);
	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/

	b_Return = E_OK;

	return	b_Return;
}

/*************************************************************************/
/*
Function:		void UdsFunc_SID_DSC_SUBID_PRGS_Callback
				(uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_DSC_SUBID_PRGS服务回调

Parameters: 	ui8_pRes(不含SID和SubID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_DSC_SUBID_PRGS_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	if(AppProgCondtion == 1)
	{
		if((st_Uds_SID_DSC_Info.ui8_Active_Session == UDS_PROGRAMMING_SESSION_ACTIVE) || (st_Uds_SID_DSC_Info.ui8_Active_Session == UDS_EXTENDED_SESSION_ACTIVE) || (CourUdsAddrType == UDS_ADDR_TYPE_CORTEX))
		{
			UdsFunc_ChangeSession_Init();	/*切换session初始化*/
			st_Uds_SID_DSC_Info.ui8_Active_Session = UDS_PROGRAMMING_SESSION_ACTIVE;

			/*回应数据*/
			ui16_pResLen[0U] = 4U;
			ui8_pRes[0U] = (uint8)(UDS_P2_SERVER_MAX / 0x100U);
			ui8_pRes[1U] = (uint8)(UDS_P2_SERVER_MAX);
			ui8_pRes[2U] = (uint8)(UDS_P2EX_SERVER_MAX / 0x100U);
			ui8_pRes[3U] = (uint8)(UDS_P2EX_SERVER_MAX);
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
		}
		else
		{
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_SFNSIAS;
		}
	}
	else
	{
		if(CourUdsAddrType == UDS_ADDR_TYPE_MANU)
		{
		   st_Uds_Response.ui8_ResCode = UDS_RES_CODE_CNC;
		}
		else
		{
			UdsFunc_ChangeSession_Init();	/*切换session初始化*/
			st_Uds_SID_DSC_Info.ui8_Active_Session = UDS_PROGRAMMING_SESSION_ACTIVE;

			/*回应数据*/
			ui16_pResLen[0U] = 4U;
			ui8_pRes[0U] = (uint8)(UDS_P2_SERVER_MAX / 0x100U);
			ui8_pRes[1U] = (uint8)(UDS_P2_SERVER_MAX);
			ui8_pRes[2U] = (uint8)(UDS_P2EX_SERVER_MAX / 0x100U);
			ui8_pRes[3U] = (uint8)(UDS_P2EX_SERVER_MAX);
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
		}
	}
	b_Return = E_OK;

	return	b_Return;
}

/*************************************************************************/
/*
Function:		void UdsFunc_SID_DSC_SUBID_EXTDS_Callback
				(uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_DSC_SUBID_EXTDS服务回调

Parameters: 	ui8_pRes(不含SID和SubID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_DSC_SUBID_EXTDS_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;

	if(st_Uds_SID_DSC_Info.ui8_Active_Session == UDS_PROGRAMMING_SESSION_ACTIVE)
	{
	    st_Uds_Response.ui8_ResCode = UDS_RES_CODE_SFNSIAS;
	}
	else
	{
		UdsFunc_ChangeSession_Init();	/*切换session初始化*/
		st_Uds_SID_DSC_Info.ui8_Active_Session = UDS_EXTENDED_SESSION_ACTIVE;
		//ExtProgReq();
		/*回应数据*/
		ui16_pResLen[0U] = 4U;
		ui8_pRes[0U] = (uint8)(UDS_P2_SERVER_MAX / 0x100U);
		ui8_pRes[1U] = (uint8)(UDS_P2_SERVER_MAX);
		ui8_pRes[2U] = (uint8)(UDS_P2EX_SERVER_MAX / 0x100U);
		ui8_pRes[3U] = (uint8)(UDS_P2EX_SERVER_MAX);
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
	}

	b_Return = E_OK;

	return	b_Return;
}
