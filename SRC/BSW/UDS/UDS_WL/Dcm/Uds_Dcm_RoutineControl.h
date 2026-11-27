

/***************************************************************************************/
/*DID个数定义*/
#define	UDS_SID_RC_DID_NUMBER		4U	/*DID数目*/

typedef	struct
{
	uint16	ui16_DID;						/*DID号*/
	uint16	ui16_DataLen;					/*数据长度*/
	boolean	(*pFunc)(uint8 , uint8*, uint8*, uint16*);		/*函数指针*/
}Struct_Uds_SID_RC;							/*SID WDBI服务*/

extern const Struct_Uds_SID_RC	st_Uds_SID_RC[UDS_SID_RC_DID_NUMBER];

#define RCID_F001_LEN 0U
#define RCID_0203_LEN 0U
#define RCID_FF00_LEN 9U
#define RCID_FF01_LEN 0U

/*************************************************************************/
/*
Function:		void UdsFunc_SID_RC_Analysis(uint8 *ui8_pInd, uint16 ui16_IndLen)

Description: 	此函数用于解析SID_RC服务

Parameters: 	ui8_pInd(不含SID)
				ui16_IndLen(不含SID)

Return:       	void

Return Values:  无

Remarks:

Example:
*/
extern	void UdsFunc_SID_RC_Analysis(uint8 *ui8_pInd, uint16 ui16_IndLen);

/*************************************************************************/
/*
Function:		boolean UdsFunc_SID_RC_Appl_Deal
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于处理SID_RC应用层任务

Parameters: 	ui8_pInd(不含SID)
				ui8_pRes(不含SID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
extern	boolean UdsFunc_SID_RC_Appl_Deal(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen);

