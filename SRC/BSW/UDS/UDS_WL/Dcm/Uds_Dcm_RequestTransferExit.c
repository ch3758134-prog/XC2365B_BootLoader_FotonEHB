
#include "..\User\Uds_User_Include.h"

/*************************************************************************/
/*
Function:		void UdsFunc_SID_RTE_Analysis(uint8 *ui8_pInd, uint16 ui16_IndLen)

Description: 	此函数用于解析SID_RTE服务

Parameters: 	ui8_pInd(不含SID)
				ui16_IndLen(不含SID)

Return:       	void

Return Values:  无

Remarks:

Example:
*/
void UdsFunc_SID_RTE_Analysis(uint8 *ui8_pInd, uint16 ui16_IndLen)
{
	st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_SID_RTE;	/*当前为RequestTransferExit 任务*/
}

/*************************************************************************/
/*
Function:		boolean UdsFunc_SID_RTE_Appl_Deal
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于处理SID_RTE应用层任务

Parameters: 	ui8_pInd(不含SID)
				ui8_pRes(不含SID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_RTE_Appl_Deal(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;

	b_Return = UdsFunc_SID_RTE_Callback(&ui8_pInd[0U], &ui8_pRes[0U], &ui16_pResLen[0U]);	/*执行子功能任务*/

	return b_Return;
}

