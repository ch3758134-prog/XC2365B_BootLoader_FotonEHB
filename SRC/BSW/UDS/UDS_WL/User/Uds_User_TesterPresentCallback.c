
#include "Uds_User_Include.h"

Struct_Uds_SID_TP_Info	st_Uds_SID_TP_Info;	/*UDS SID_TP信息*/

/*************************************************************************/
/*
Function:		void UdsFunc_SID_TP_SUBID_ZSUBF_Callback
				(uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_TP_SUBID_ZSUBF服务回调

Parameters: 	ui8_pRes(不含SID和SubID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_TP_SUBID_ZSUBF_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;

	/*回应数据*/
	ui16_pResLen[0U] = 0U;
	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/

	b_Return = E_OK;

	return	b_Return;
}

