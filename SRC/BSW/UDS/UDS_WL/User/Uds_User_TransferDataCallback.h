
typedef	struct
{
	boolean b_FlashDrvDnldingFlag ;
	boolean b_FlashDrvValidFlag;
	boolean b_FlashEraseFinishFlag;
	boolean b_AppCodeDnldingFlag ;
	boolean b_AppCodeVerifyOkFlag ;
	boolean	b_TransferDataFlag;		/*传输数据标志*/
	boolean	b_ApplRefreashedFlag;	/*Appl更新标志*/
}Struct_Uds_SID_TD_Info;			/*UDS SID_TD信息*/
extern	Struct_Uds_SID_TD_Info	st_Uds_SID_TD_Info;	/*UDS SID_TD信息*/

extern	uint8 ui8_NewBlockSequenceCounter;		/*新的transfer data序号*/
extern	uint8 ui8_LastBlockSequenceCounter;		/*上一个处理的transfer data序号*/
extern  uint32 LastPageCrc32;

/*************************************************************************/
/*
Function:		void UdsFunc_SID_TD_Callback
				(uint8 *ui8_pInd, uint16 ui16_IndLen, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_TD服务回调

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
extern	boolean UdsFunc_SID_TD_Callback
	(uint8 *ui8_pInd, uint16 ui16_IndLen, uint8 *ui8_pRes, uint16 *ui16_pResLen);
