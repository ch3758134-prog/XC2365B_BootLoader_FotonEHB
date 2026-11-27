
/*************************************************************************/
/*
Function:		void UdsFunc_SID_RC_DID_Callback
				(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_RC_DID服务回调

Parameters: 	ui8_pInd(不含SID、ControlOption和DID)
				ui8_pRes(不含SID、ControlOption和和DID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
extern	boolean UdsFunc_SID_RC_DID_F001_Callback
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RC_DID_0203_Callback
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RC_DID_FF00_Callback
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RC_DID_FF01_Callback
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RC_DID_FF00_Callback_CX
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RC_DID_FF01_Callback_CX
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RC_DID_FF00_Callback_QC
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RC_DID_FF01_Callback_QC
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

/* Incremental SHA-256 state shared by 0x34, 0x36 and 0x31/F001.
   Only a complete fixed-address Manu signed download enables fast hashing. */
extern void Uds_AppSha256_Reset(void);
extern void Uds_AppSha256_Begin(uint32 address, uint32 length);
extern void Uds_AppSha256_PageWritten(uint32 address, const uint8 *data, uint16 length);
