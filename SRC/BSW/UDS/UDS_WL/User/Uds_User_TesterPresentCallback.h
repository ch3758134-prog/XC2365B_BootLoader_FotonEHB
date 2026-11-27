
/***************************************************************************************/
/*UDS 诊断仪在线定义*/

typedef	struct
{
	boolean	b_TesterPresentFlag;	/*诊断仪在线标志*/
}Struct_Uds_SID_TP_Info;			/*UDS SID_TP信息*/
extern	Struct_Uds_SID_TP_Info	st_Uds_SID_TP_Info;	/*UDS SID_TP信息*/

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
extern	boolean UdsFunc_SID_TP_SUBID_ZSUBF_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen);

