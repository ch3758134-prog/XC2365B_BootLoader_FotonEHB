



/*************************************************************************/
/*
Function:		void UdsFunc_SID_RDBI_DID_F160_Callback
				(uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_RDBI_DID_F160服务回调

Parameters: 	ui8_pRes(不含SID和SubID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
extern	boolean UdsFunc_SID_RDBI_DID_F160_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RDBI_DID_F183_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RDBI_DID_F184_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RDBI_DID_F199_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RDBI_DID_F191_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen);

extern	boolean UdsFunc_SID_RDBI_DID_F189_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen);


extern boolean UdsFunc_SID_RDBI_DID_F18A_Callback(uint8*, uint16*);
extern boolean UdsFunc_SID_RDBI_DID_F187_Callback(uint8*, uint16*);
extern boolean UdsFunc_SID_RDBI_DID_F197_Callback(uint8*, uint16*);
