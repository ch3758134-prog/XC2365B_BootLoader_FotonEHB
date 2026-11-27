
/***************************************************************************************/
/*UDS 写DID数据定义*/
#define	SID_WDBI_DID_F184_LEN	9U	/*finger print*/
extern uint8 *ui8_Uds_WDBI_DID_F184_PTR;

#define	SID_WDBI_DID_F199_LEN	6U	/*编程日期*/
extern uint8 *ui8_Uds_WDBI_DID_F199_PTR;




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
extern	boolean UdsFunc_SID_WDBI_DID_F199_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_WDBI_DID_F184_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

