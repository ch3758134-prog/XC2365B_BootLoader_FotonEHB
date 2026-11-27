
#include "..\User\Uds_User_Include.h"

/*************************************************************************/
/*
Function:		void UdsFunc_SID_CDS_Analysis(uint8 *ui8_pInd, uint16 ui16_IndLen)

Description: 	此函数用于解析SID_CDS服务

Parameters: 	ui8_pInd(不含SID)
				ui16_IndLen(不含SID)

Return:       	void

Return Values:  无

Remarks:

Example:
*/
void UdsFunc_SID_CDS_Analysis(uint8 *ui8_pInd, uint16 ui16_IndLen)
{
	uint8	ui8_SubID;	/*子功能号*/

	ui8_SubID = ui8_pInd[0U] & 0x7FU;	/*取子功能号*/
	
	if(ui8_SubID==1 ||ui8_SubID==2)	
		st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_SID_CDS;	/*当前为RequestTransferExit 任务*/
	else
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_SFNS;	/*子功能不支持响应*/

}

/*************************************************************************/
/*
Function:		boolean UdsFunc_SID_CDS_Appl_Deal
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于处理SID_CDS应用层任务

Parameters: 	ui8_pInd(不含SID)
				ui8_pRes(不含SID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_CDS_Appl_Deal(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	uint8	ui8_SubID;	/*子功能号*/
	boolean	b_Return;
	
	if((ui8_pInd[0U] & 0x80U) != 0U)	/*抑制位为TRUE*/
	{
		st_Uds_Response.b_SuppressPosRspBit = TRUE;	/*抑制正回应位赋TRUE*/
	}
	
	ui8_SubID = ui8_pInd[0U] & 0x7FU;	/*取子功能号*/

	if(ui8_SubID==1 ||ui8_SubID==2)
		b_Return = UdsFunc_SID_CDS_Callback(&ui8_pInd[0U], &ui8_pRes[0U], &ui16_pResLen[0U]);	/*执行子功能任务*/
	else
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_SFNS;	/*子功能不支持响应*/

	if(st_Uds_Response.ui8_ResCode == UDS_RES_CODE_PR)	/*判断是否正响应*/
	{
		ui8_pRes[0U] = ui8_SubID;	/*回应子功能号*/
		ui16_pResLen[0U] += 1U; 	/*增加SubID字节长度*/
	}

	return b_Return;
}

