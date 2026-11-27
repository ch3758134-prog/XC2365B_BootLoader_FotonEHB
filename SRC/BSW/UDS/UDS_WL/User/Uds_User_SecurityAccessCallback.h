
/***************************************************************************************/
/*UDS 安全访问定义*/

typedef	struct
{
	uint16  b_SecurityLockTime;
	uint8   b_SecurityFailCnt;
	boolean	b_Security_Locked;		/*密钥状态, TRUE:锁定，FALSE：解锁*/
	boolean	b_RequestSeedFlag;		/*request seed标志*/
}Struct_Uds_SID_SA_Info;			/*UDS SID_SA信息*/
extern	Struct_Uds_SID_SA_Info	st_Uds_SID_SA_Info;	/*UDS SID_SA信息*/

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
extern	boolean UdsFunc_SID_SA_SUBID_RSD_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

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
extern	boolean UdsFunc_SID_SA_SUBID_SK_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);




