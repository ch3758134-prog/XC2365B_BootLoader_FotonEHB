
#include "Uds_User_Include.h"

uint8 *ui8_Uds_WDBI_DID_F184_PTR= ui8_Appl_Valid_Flag_Buff+0x10;
uint8 *ui8_Uds_WDBI_DID_F199_PTR= ui8_Appl_Valid_Flag_Buff+0x20;


/*************************************************************************/
/*
Function:		void UdsFunc_SID_WDBI_DID_F199_Callback
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_WDBI_DID_F199服务回调

Parameters: 	ui8_pInd(不含SID和DID)
				ui8_pRes(不含SID和DID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_WDBI_DID_F199_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	uint8 i;
	/*写编程日期*/
	for(i=0;i<WDID_F199_LEN;i++)
		ui8_Uds_WDBI_DID_F199_PTR[i] = ui8_pInd[i];

	/*回应数据*/
	ui16_pResLen[0U] = 0U;
	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/

	b_Return = E_OK;

	return	b_Return;
}

boolean UdsFunc_SID_WDBI_DID_F184_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	uint8 i;
	/*写finger print日期*/
	for(i=0;i<WDID_F184_LEN;i++)
		ui8_Uds_WDBI_DID_F184_PTR[i] = ui8_pInd[i];

	/*回应数据*/
	ui16_pResLen[0U] = 0U;
	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/

	b_Return = E_OK;

	return	b_Return;
}

