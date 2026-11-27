
/***************************************************************************************/
/*UDS Session定义*/
#define	UDS_DEFAULT_SESSION_ACTIVE		0x01U	/*Default Session激活*/
#define	UDS_PROGRAMMING_SESSION_ACTIVE	0x02U	/*Programming Session激活*/
#define	UDS_EXTENDED_SESSION_ACTIVE		0x04U	/*Extended Session激活*/

typedef	struct
{
	uint8	ui8_Active_Session;	/*工作Session*/
}Struct_Uds_SID_DSC_Info;		/*UDS SID_DSC信息*/
extern	Struct_Uds_SID_DSC_Info	st_Uds_SID_DSC_Info;	/*UDS SID_DSC信息*/

/*************************************************************************/
/*
Function:		void UdsFunc_ChangeSession_Init(void)

Description: 	此函数用于切换Session时初始化

Parameters: 	void

Return:       	void

Return Values:  无

Remarks:

Example:
*/
extern	void UdsFunc_ChangeSession_Init(void);

/*************************************************************************/
/*
Function:		void UdsFunc_SID_DSC_SUBID_DS_Callback
				(uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_DSC_SUBID_DS服务回调

Parameters: 	ui8_pRes
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
extern	boolean UdsFunc_SID_DSC_SUBID_DS_Callback
		(uint8 *ui8_pRes, uint16 *ui16_pResLen);

/*************************************************************************/
/*
Function:		void UdsFunc_SID_DSC_SUBID_PRGS_Callback
				(uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_DSC_SUBID_PRGS服务回调

Parameters: 	ui8_pRes
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
extern	boolean UdsFunc_SID_DSC_SUBID_PRGS_Callback
		(uint8 *ui8_pRes, uint16 *ui16_pResLen);

/*************************************************************************/
/*
Function:		void UdsFunc_SID_DSC_SUBID_EXTDS_Callback
				(uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_DSC_SUBID_EXTDS服务回调

Parameters: 	ui8_pRes
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
extern	boolean UdsFunc_SID_DSC_SUBID_EXTDS_Callback
		(uint8 *ui8_pRes, uint16 *ui16_pResLen);

