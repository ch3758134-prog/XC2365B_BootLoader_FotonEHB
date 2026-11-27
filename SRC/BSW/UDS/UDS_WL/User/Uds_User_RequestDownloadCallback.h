


typedef	struct
{
	boolean	b_ReqDownloadFlag;		/*请求下载标志*/
	uint16	ui16_PageSize;			/*下载页大小*/
}Struct_Uds_SID_RD_Info;			/*UDS SID_RD信息*/
extern	Struct_Uds_SID_RD_Info	st_Uds_SID_RD_Info;	/*UDS SID_RD信息*/

extern	uint32 ui32_ReqDownloadMemAddr;		/*下载地址*/
extern	uint32 ui32_ReqDownloadMemSize;		/*下载数据长度*/

/*************************************************************************/
/*
Function:		void UdsFunc_SID_RD_Callback
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_RD服务回调

Parameters: 	ui8_pInd(不含SID)
				ui8_pRes(不含SID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
extern	boolean UdsFunc_SID_RD_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);
