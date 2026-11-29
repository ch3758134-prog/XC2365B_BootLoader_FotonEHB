
#include "..\User\Uds_User_Include.h"


/*SID RDBI服务*/
const	Struct_Uds_SID_RDBI	st_Uds_SID_RDBI[UDS_SID_RDBI_DID_NUMBER] =
{
		{
			0xF160,									
			UdsFunc_SID_RDBI_DID_F160_Callback		/*回调函数*/
		},
		{
			0xF183,									
			UdsFunc_SID_RDBI_DID_F183_Callback		/*回调函数*/
		},
		{
			0xF184,									
			UdsFunc_SID_RDBI_DID_F184_Callback		/*回调函数*/
		},
		{
			0xF199,									
			UdsFunc_SID_RDBI_DID_F199_Callback		/*回调函数*/
		},
		{
			0xF191,
			UdsFunc_SID_RDBI_DID_F191_Callback		/*回调函数*/
		},
		{
			0xF189,
			UdsFunc_SID_RDBI_DID_F189_Callback		/*回调函数*/
		},
        {0xF18AU, UdsFunc_SID_RDBI_DID_F18A_Callback},
        {0xF187U, UdsFunc_SID_RDBI_DID_F187_Callback},
        {0xF197U, UdsFunc_SID_RDBI_DID_F197_Callback},
};

/*************************************************************************/
/*
Function:		void UdsFunc_SID_RDBI_Analysis(uint8 *ui8_pInd, uint16 ui16_IndLen)

Description: 	此函数用于解析SID_RDBI服务

Parameters: 	ui8_pInd(不含SID)
				ui16_IndLen(不含SID)

Return:       	void

Return Values:  无

Remarks:

Example:
*/
void UdsFunc_SID_RDBI_Analysis(uint8 *ui8_pInd, uint16 ui16_IndLen)
{
	uint8	ui8_Loop_1;	/*循环计数器*/
	uint16	ui16_DID;	/*DID*/
	
	ui16_DID = (uint16)ui8_pInd[0U] * 0x100U + ui8_pInd[1U];	/*从TP层取服务数据ID*/

	/*查询匹配DID号*/
	for(ui8_Loop_1 = 0U; ui8_Loop_1 < UDS_SID_RDBI_DID_NUMBER; ui8_Loop_1++)
	{
		if(ui16_DID == st_Uds_SID_RDBI[ui8_Loop_1].ui16_DID)
		{
			break;
		}
	}
	if(ui8_Loop_1 < UDS_SID_RDBI_DID_NUMBER)	/*查到符合的DID号*/
	{
		st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_SID_RDBI;	/*当前为WriteDataByIdentifier任务*/
	}
	else
	{
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;	/*数据越界错误响应*/
	}
}

/*************************************************************************/
/*
Function:		boolean UdsFunc_SID_RDBI_Appl_Deal
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于处理SID_RDBI应用层任务

Parameters: 	ui8_pInd(不含SID)
				ui8_pRes(不含SID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_RDBI_Appl_Deal(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	uint8	ui8_Loop_1;	/*循环计数器*/
	uint16	ui16_DID;	/*DID*/
	boolean	b_Return;

	ui16_DID = (uint16)ui8_pInd[0U] * 0x100U + ui8_pInd[1U];	/*从TP层取服务数据ID*/

	/*查询匹配子功能号*/
	for(ui8_Loop_1 = 0U; ui8_Loop_1 < UDS_SID_RDBI_DID_NUMBER; ui8_Loop_1++)
	{
		if(ui16_DID == st_Uds_SID_RDBI[ui8_Loop_1].ui16_DID)
		{
			break;
		}
	}
	
	if(ui8_Loop_1 < UDS_SID_RDBI_DID_NUMBER)	/*查到符合的DID号*/
	{
		b_Return = st_Uds_SID_RDBI[ui8_Loop_1].pFunc(&ui8_pRes[2U], &ui16_pResLen[0U]);	/*执行子功能任务*/

		if(st_Uds_Response.ui8_ResCode == UDS_RES_CODE_PR)	/*判断是否正响应*/
		{
			ui8_pRes[0U] = (uint8)(ui16_DID / 0x100U);	/*回应DID号*/
			ui8_pRes[1U] = (uint8)(ui16_DID);			/*回应DID号*/
			ui16_pResLen[0U] += 2U;						/*增加DID字节长度*/
		}
	}
	else
	{
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;	/*数据越界错误响应*/
		b_Return = E_OK;
	}

	return b_Return;
}

