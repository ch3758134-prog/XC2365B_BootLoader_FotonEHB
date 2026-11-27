
#include "..\User\Uds_User_Include.h"

uint16 ui16_SID_RC_DID_Buf[UDS_SID_RC_DID_NUMBER];	/*DID Buffer*/

/*SID RDBI服务*/

const	Struct_Uds_SID_RC	st_Uds_SID_RC_CX[2] =
{
		{
			0xFF00,
			(3U + 8),					/*数据长度(不含SID)*/
			UdsFunc_SID_RC_DID_FF00_Callback_CX		/*回调函数*/
		},
		{
			0xFF01,
			(3U + 8),					/*数据长度(不含SID)*/
			UdsFunc_SID_RC_DID_FF01_Callback_CX		/*回调函数*/
		},
};

const	Struct_Uds_SID_RC	st_Uds_SID_RC_QC[UDS_SID_RC_DID_NUMBER] =
{
		{
			0xF001,
			(3U + RCID_F001_LEN),					/*数据长度(不含SID)*/
			UdsFunc_SID_RC_DID_F001_Callback		/*回调函数*/
		},
		{
			0xF002,
			(2U + RCID_0203_LEN),					/*数据长度(不含SID)*/
			UdsFunc_SID_RC_DID_0203_Callback		/*回调函数*/
		},
		{
			0xFF00,	
			(3U + RCID_FF00_LEN),					/*数据长度(不含SID)*/
			UdsFunc_SID_RC_DID_FF00_Callback_QC		/*回调函数*/
		},
		{
			0xFF01,	
			(3U + RCID_FF01_LEN),					/*数据长度(不含SID)*/
			UdsFunc_SID_RC_DID_FF01_Callback_QC		/*回调函数*/
		},
};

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
void UdsFunc_SID_RC_Analysis(uint8 *ui8_pInd, uint16 ui16_IndLen)
{
	uint8	ui8_Loop_1;	/*循环计数器*/
	uint8	ui8_CtrlOption;	//动作要求
	uint16	ui16_DID;	/*DID*/

	ui8_CtrlOption = ui8_pInd[0U] & 0x7FU;
	ui16_DID = (uint16)ui8_pInd[1U] * 0x100U + ui8_pInd[2U];	/*从TP层取服务数据ID*/

	if(Get_BootProtocolType() == BootProtocolCortex) //COTEXR的诊断协议
	{
		/*查询匹配DID号*/
		for(ui8_Loop_1 = 0U; ui8_Loop_1 < 2; ui8_Loop_1++)
		{
			if(ui16_DID == st_Uds_SID_RC_CX[ui8_Loop_1].ui16_DID)
			{
				break;
			}
		}

		if((ui8_Loop_1 < 2) && (ui8_CtrlOption == 1))	/*查到符合的DID号*/
		{
			if(ui16_IndLen == st_Uds_SID_RC_CX[ui8_Loop_1].ui16_DataLen)	/*判断长度*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_SID_RC;	/*当前为WriteDataByIdentifier任务*/
			}
			else
			{
				st_Uds_Response.ui8_ResCode = UDS_RES_CODE_IMLOIF;	/*数据长度错误响应*/
			}
		}
		else
		{
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;	/*数据越界错误响应*/
		}
	}
	else
	{
		for(ui8_Loop_1 = 0U; ui8_Loop_1 < UDS_SID_RC_DID_NUMBER; ui8_Loop_1++)
		{
			if(ui16_DID == st_Uds_SID_RC_QC[ui8_Loop_1].ui16_DID)
			{
				break;
			}
		}

		if((ui8_Loop_1 < UDS_SID_RC_DID_NUMBER) && (ui8_CtrlOption == 1))	/*查到符合的DID号*/
		{
			if(ui16_IndLen == st_Uds_SID_RC_QC[ui8_Loop_1].ui16_DataLen)	/*判断长度*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_SID_RC;	/*当前为WriteDataByIdentifier任务*/
			}
			else
			{
				st_Uds_Response.ui8_ResCode = UDS_RES_CODE_IMLOIF;	/*数据长度错误响应*/
			}
		}
		else
		{
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;	/*数据越界错误响应*/
		}
	}

}

/*************************************************************************/
/*
Function:		boolean UdsFunc_SID_RC_Appl_Deal
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于处理SID_RC应用层任务

Parameters: 	ui8_pInd(不含SID)
				ui8_pRes(不含SI0D)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_RC_Appl_Deal(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	uint8	ui8_Loop_1;	/*循环计数器*/
	uint16	ui16_DID;	/*DID*/
	boolean	b_Return;
	uint8	ui8_CtrlOption;	//动作要求

	
	if((ui8_pInd[0U] & 0x80U) != 0U)	/*抑制位为TRUE*/
	{
		st_Uds_Response.b_SuppressPosRspBit = TRUE;	/*抑制正回应位赋TRUE*/
	}
	
	ui8_CtrlOption = ui8_pInd[0U] & 0x7FU;
	ui16_DID = (uint16)ui8_pInd[1U] * 0x100U + ui8_pInd[2U];	/*从TP层取服务数据ID*/

	if(Get_BootProtocolType() == BootProtocolCortex) //COTEXR的诊断协议
	{
		/*查询匹配子功能号*/
		for(ui8_Loop_1 = 0U; ui8_Loop_1 < 2; ui8_Loop_1++)
		{
			if(ui16_DID == st_Uds_SID_RC_CX[ui8_Loop_1].ui16_DID)
			{
				break;
			}
		}

		if(ui8_Loop_1 < 2)	/*查到符合的DID号*/
		{
			b_Return = st_Uds_SID_RC_CX[ui8_Loop_1].pFunc(ui8_CtrlOption, &ui8_pInd[3U], &ui8_pRes[3U], &ui16_pResLen[0U]);	/*执行子功能任务*/

			if(st_Uds_Response.ui8_ResCode == UDS_RES_CODE_PR)	/*判断是否正响应*/
			{
				ui8_pRes[0U] = ui8_CtrlOption;			/*回应动作*/
				ui8_pRes[1U] = (uint8)(ui16_DID / 0x100U);	/*回应DID号*/
				ui8_pRes[2U] = (uint8)(ui16_DID);			/*回应DID号*/
				ui16_pResLen[0U] += 3U;				/*增加DID字节长度*/
			}
		}
		else
		{
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;	/*数据越界错误响应*/
			b_Return = E_OK;
		}
	}
	else
	{
		/*查询匹配子功能号*/
		for(ui8_Loop_1 = 0U; ui8_Loop_1 < UDS_SID_RC_DID_NUMBER; ui8_Loop_1++)
		{
			if(ui16_DID == st_Uds_SID_RC_QC[ui8_Loop_1].ui16_DID)
			{
				break;
			}
		}

		if(ui8_Loop_1 < UDS_SID_RC_DID_NUMBER)	/*查到符合的DID号*/
		{
			b_Return = st_Uds_SID_RC_QC[ui8_Loop_1].pFunc(ui8_CtrlOption, &ui8_pInd[3U], &ui8_pRes[3U], &ui16_pResLen[0U]);	/*执行子功能任务*/

			if(st_Uds_Response.ui8_ResCode == UDS_RES_CODE_PR)	/*判断是否正响应*/
			{
				ui8_pRes[0U] = ui8_CtrlOption;			/*回应动作*/
				ui8_pRes[1U] = (uint8)(ui16_DID / 0x100U);	/*回应DID号*/
				ui8_pRes[2U] = (uint8)(ui16_DID);			/*回应DID号*/
				ui16_pResLen[0U] += 3U;				/*增加DID字节长度*/
			}
		}
		else
		{
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;	/*数据越界错误响应*/
			b_Return = E_OK;
		}
	}

	return b_Return;
}

