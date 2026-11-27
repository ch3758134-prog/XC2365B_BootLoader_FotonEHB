

/*************************************************************************/
/*
Function:		void UdsFunc_SID_TD_Analysis(uint8 *ui8_pInd, uint16 ui16_IndLen)

Description: 	此函数用于解析SID_TD服务

Parameters: 	ui8_pInd(不含SID)
				ui16_IndLen(不含SID)

Return:       	void

Return Values:  无

Remarks:

Example:
*/
extern	void UdsFunc_SID_TD_Analysis(uint8 *ui8_pInd, uint16 ui16_IndLen);

/*************************************************************************/
/*
Function:		boolean UdsFunc_SID_TD_Appl_Deal
				(uint8 *ui8_pInd, uint16 ui16_IndLen, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于处理SID_TD应用层任务

Parameters: 	ui8_pInd(不含SID)
				ui16_IndLen(不含SID)
				ui8_pRes(不含SID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
extern	boolean UdsFunc_SID_TD_Appl_Deal(uint8 *ui8_pInd, uint16 ui16_IndLen, uint8 *ui8_pRes, uint16 *ui16_pResLen);


