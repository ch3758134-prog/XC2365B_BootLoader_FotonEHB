
#include "Uds_User_Include.h"



/*************************************************************************/
/*
Function:		void UdsFunc_SID_RTE_Callback
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_RTE服务回调

Parameters: 	ui8_pInd(不含SID)
				ui8_pRes(不含SID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_RTE_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;

	if(st_Uds_SID_TD_Info.b_TransferDataFlag == TRUE)	/*判断之前是否收到0x36服务*/
	{
		if(st_Uds_SID_TD_Info.b_ApplRefreashedFlag == TRUE)
		{
			/*写APPL程序有效标志*/
			//ui8_Appl_Valid_Flag_Buff[0U] = APPL_VALID_FLAG;
			//Fls_Write(APPL_VALID_FLAG_ADDR,ui8_Appl_Valid_Flag_Buff,Appl_Valid_Buff_LEN);
		}
		/*回应数据*/
		if(Get_BootProtocolType() == BootProtocolCortex)
		{
		    ui16_pResLen[0U] = 0U;
		}
		else
		{
			ui16_pResLen[0U] = 0U;
		}
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
	}
	else
	{
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_RSE;	/*请求顺序错误响应*/
	}

	b_Return = E_OK;

	return	b_Return;
}


