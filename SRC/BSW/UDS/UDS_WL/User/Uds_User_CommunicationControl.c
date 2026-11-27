
#include "Uds_User_Include.h"



/*************************************************************************/
/*
Function:		void UdsFunc_SID_CC_Callback
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_CC服务回调

Parameters: 	ui8_pInd(不含SID)
				ui8_pRes(不含SID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_CC_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;

	if(ui8_pInd[1U] == 0x03U)
	{
		/*回应数据*/
		ui16_pResLen[0U] = 0U;
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
	}
	else	//数据越界错误
	{
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;	/*数据越界错误响应*/
	}
	b_Return = E_OK;

	return	b_Return;

}


