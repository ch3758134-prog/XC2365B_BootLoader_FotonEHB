
#include "..\User\Uds_User_Include.h"

Struct_Uds_Dcm_Info		st_Uds_Dcm_Info;	/*UDS Dcm信息*/
Struct_Uds_Indication	st_Uds_Indication;	/*UDS Indication信息*/
Struct_Uds_Response		st_Uds_Response;	/*UDS Response信息*/
uint8  AppProgCondtion  = 0;
/*诊断服务配置信息*/
const	Struct_Uds_Cfg_Info	st_Uds_Cfg_Info[UDS_SID_NUMBER] =
{
		{
			0x10U,		/*服务ID*/
			0x03U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持  0:不支持*/
						/*功能地址 Bit1—— 1:支持  0:不支持*/
			0x07U,		/*支持的session*/
						/*Default 		Bit0—— 1:支持  0:不支持*/
						/*Programming 	Bit1—— 1:支持  0:不支持*/
						/*Extended 		Bit2—— 1:支持  0:不支持*/
			FALSE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			2U,			/*消息最小长度*/
			2U,			/*消息最大长度*/
			UdsFunc_SID_DSC_Analysis	/*服务函数*/
		},

		{
			0x11U,		/*服务ID*/
			0x03U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持  0:不支持*/
						/*功能地址 Bit1—— 1:支持  0:不支持*/
			0x07U,		/*支持的session*/
						/*Default 		Bit0—— 1:支持  0:不支持*/
						/*Programming 	Bit1—— 1:支持  0:不支持*/
						/*Extended 		Bit2—— 1:支持  0:不支持*/
			FALSE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			2U,			/*消息最小长度*/
			2U,			/*消息最大长度*/
			UdsFunc_SID_ER_Analysis	/*服务函数*/
		},

		{
			0x27U,		/*服务ID*/
			0x01U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持  0:不支持*/
						/*功能地址 Bit1—— 1:支持  0:不支持*/
			0x06U,		/*支持的session*/
						/*Default 		Bit0—— 1:支持  0:不支持*/
						/*Programming 	Bit1—— 1:支持  0:不支持*/
						/*Extended 		Bit2—— 1:支持  0:不支持*/
			FALSE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			2U,			/*消息最小长度*/
			6U,			/*消息最大长度*/
			UdsFunc_SID_SA_Analysis	/*服务函数*/
		},

		{
			0x3EU,		/*服务ID*/
			0x03U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持  0:不支持*/
						/*功能地址 Bit1—— 1:支持  0:不支持*/
			0x07U,		/*支持的session*/
						/*Default 		Bit0—— 1:支持  0:不支持*/
						/*Programming 	Bit1—— 1:支持  0:不支持*/
						/*Extended 		Bit2—— 1:支持  0:不支持*/
			FALSE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			2U,			/*消息最小长度*/
			2U,			/*消息最大长度*/
			UdsFunc_SID_TP_Analysis	/*服务函数*/
		},

		{
			0x22U,		/*服务ID*/
			0x03U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持  0:不支持*/
						/*功能地址 Bit1—— 1:支持  0:不支持*/
			0x07U,		/*支持的session*/
						/*Default 		Bit0—— 1:支持  0:不支持*/
						/*Programming 	Bit1—— 1:支持  0:不支持*/
						/*Extended 		Bit2—— 1:支持  0:不支持*/
			FALSE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			3U,			/*消息最小长度*/
			3U,			/*消息最大长度*/
			UdsFunc_SID_RDBI_Analysis	/*服务函数*/
		},

		{
			0x2EU,		/*服务ID*/
			0x01U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持  0:不支持*/
						/*功能地址 Bit1—— 1:支持  0:不支持*/
			0x06U,		/*支持的session*/
						/*Default 		Bit0—— 1:支持  0:不支持*/
						/*Programming 	Bit1—— 1:支持  0:不支持*/
						/*Extended 		Bit2—— 1:支持  0:不支持*/
			TRUE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			4U,			/*消息最小长度*/
			255U,		/*消息最大长度*/
			UdsFunc_SID_WDBI_Analysis	/*服务函数*/
		},

		{
			0x31U,		/*服务ID*/
			0x01U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持	0:不支持*/
						/*功能地址 Bit1—— 1:支持	0:不支持*/
			0x02U,		/*支持的session*/
						/*Default		Bit0—— 1:支持  0:不支持*/
						/*Programming	Bit1—— 1:支持  0:不支持*/
						/*Extended		Bit2—— 1:支持  0:不支持*/
			TRUE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			2U, 			/*消息最小长度*/
			16U,			/*消息最大长度*/
			UdsFunc_SID_RC_Analysis	/*服务函数*/
		},

		{
			0x34U,		/*服务ID*/
			0x01U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持  0:不支持*/
						/*功能地址 Bit1—— 1:支持  0:不支持*/
			0x02U,		/*支持的session*/
						/*Default 		Bit0—— 1:支持  0:不支持*/
						/*Programming 	Bit1—— 1:支持  0:不支持*/
						/*Extended 		Bit2—— 1:支持  0:不支持*/
			TRUE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			11U,		/*消息最小长度*/
			11U,		/*消息最大长度*/
			UdsFunc_SID_RD_Analysis	/*服务函数*/
		},

		{
			0x36U,		/*服务ID*/
			0x01U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持  0:不支持*/
						/*功能地址 Bit1—— 1:支持  0:不支持*/
			0x02U,		/*支持的session*/
						/*Default 		Bit0—— 1:支持  0:不支持*/
						/*Programming 	Bit1—— 1:支持  0:不支持*/
						/*Extended 		Bit2—— 1:支持  0:不支持*/
			TRUE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			(0U + 2U),/*消息最小长度*/
			(512U + 2U),/*消息最大长度*/
			UdsFunc_SID_TD_Analysis	/*服务函数*/
		},

		{
			0x37U,		/*服务ID*/
			0x01U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持  0:不支持*/
						/*功能地址 Bit1—— 1:支持  0:不支持*/
			0x02U,		/*支持的session*/
						/*Default 		Bit0—— 1:支持  0:不支持*/
						/*Programming 	Bit1—— 1:支持  0:不支持*/
						/*Extended 		Bit2—— 1:支持  0:不支持*/
			TRUE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			1U,			/*消息最小长度*/
			1U,			/*消息最大长度*/
			UdsFunc_SID_RTE_Analysis	/*服务函数*/
		},
#if 1  //Bootload不支持
		{
			0x28U,		/*服务ID*/
			0x03U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持  0:不支持*/
						/*功能地址 Bit1—— 1:支持  0:不支持*/
			0x04U,		/*支持的session*/
						/*Default 		Bit0—— 1:支持  0:不支持*/
						/*Programming 	Bit1—— 1:支持  0:不支持*/
						/*Extended 		Bit2—— 1:支持  0:不支持*/
			FALSE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			3U,		/*消息最小长度*/
			3U,		/*消息最大长度*/
			UdsFunc_SID_CC_Analysis	/*服务函数*/
		},

		{
			0x85U,		/*服务ID*/
			0x03U,		/*支持的地址类型*/
						/*物理地址 Bit0—— 1:支持  0:不支持*/
						/*功能地址 Bit1—— 1:支持  0:不支持*/
			0x04U,		/*支持的session*/
						/*Default 		Bit0—— 1:支持  0:不支持*/
						/*Programming 	Bit1—— 1:支持  0:不支持*/
						/*Extended 		Bit2—— 1:支持  0:不支持*/
			FALSE,		/*是否需要解密钥	TRUE:需要,	FALSE:不需要*/
			2U,		/*消息最小长度*/
			2U,		/*消息最大长度*/
			UdsFunc_SID_CDS_Analysis	/*服务函数*/
		},
#endif
};


/*************************************************************************/
/*
Function:		void UdsFunc_Init(void)

Description: 	此函数用于初始化UDS服务

Parameters: 	void

Return:       	void

Return Values:  无

Remarks:

Example:
*/
void UdsFunc_Init(void)
{
	TpFunc_Init();				/*TP初始化*/

	/*初始化UDS Indication信息*/
	st_Uds_Indication.ui8_pTA_Type = &st_N_USData_Indication.ui8_N_TAtype;
	st_Uds_Indication.ui8_pMsgData = st_N_USData_Indication.ui8_pMsgData;
	st_Uds_Indication.ui16_pLength = &st_N_USData_Indication.ui16_Length;
	st_Uds_Indication.ui8_pResult = &st_N_USData_Indication.ui8_N_Result;

	/*初始化UDS Response信息*/
	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_INVALID;
	st_Uds_Response.ui8_pMsgData = st_N_USData_Request.ui8_pMsgData;
	st_Uds_Response.ui16_pLength = &st_N_USData_Request.ui16_Length;

	/*初始化Dcm信息*/
	st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;							/*初始化当前UDS任务为空闲*/

	/*初始化SID DSC信息*/
	st_Uds_SID_DSC_Info.ui8_Active_Session = UDS_DEFAULT_SESSION_ACTIVE;	/*初始化工作Session为Default*/

	/*初始化SID ER信息*/
	st_Uds_SID_ER_Info.b_HardResetFlag = FALSE;								/*初始化硬件复位标志无效*/

	/*初始化SID SA信息*/
	st_Uds_SID_SA_Info.b_Security_Locked = TRUE;							/*初始化密钥为锁定状态*/
	st_Uds_SID_SA_Info.b_RequestSeedFlag = FALSE;							/*初始化request seed标志清除*/

	/*初始化SID TP信息*/
	st_Uds_SID_TP_Info.b_TesterPresentFlag = FALSE;							/*初始化诊断仪在线标志无效*/

	/*初始化SID RD信息*/
	st_Uds_SID_RD_Info.b_ReqDownloadFlag = FALSE;							/*初始化RequestDownload标志无效*/

	/*初始化SID TD信息*/
	st_Uds_SID_TD_Info.b_TransferDataFlag = FALSE;							/*初始化TransferData标志无效*/
	st_Uds_SID_TD_Info.b_ApplRefreashedFlag = FALSE;							/*初始化Appl更新标志*/


	st_Uds_SID_TD_Info.b_FlashDrvValidFlag = FALSE;
	st_Uds_SID_TD_Info.b_FlashDrvDnldingFlag = FALSE;
	st_Uds_SID_TD_Info.b_AppCodeDnldingFlag  = FALSE;
	st_Uds_SID_TD_Info.b_AppCodeVerifyOkFlag = FALSE;
	st_Uds_SID_TD_Info.b_FlashEraseFinishFlag  = FALSE;

	//为DID缓存赋值
//	uint8 *ui8_Memory_Point= (uint8 *)APPL_VALID_FLAG_ADDR;
//	for(i=0;i<Appl_Valid_Buff_LEN;i++)
//		ui8_Appl_Valid_Flag_Buff[i]=ui8_Memory_Point[i];
	AppProgCondtion = 0;
	UdsFunc_Service_Enable();	/*使能UDS服务*/
}

/*************************************************************************/
/*
Function:		void UdsFunc_A_PDU_Analysis(void)

Description: 	此函数用于A_PDU解析

Parameters: 	void

Return:       	void

Return Values:  无

Remarks:

Example:
*/
void UdsFunc_A_PDU_Analysis(void)
{
	uint8	ui8_Loop_1;	/*循环计数器*/

	if(st_Uds_Indication.ui8_pResult[0U] == TP_N_OK)	/*收到UDS数据包*/
	{
		st_Uds_Indication.ui8_pResult[0U] = TP_N_PENDING;	/*清除结果标志*/

		st_Uds_SID_TP_Info.b_TesterPresentFlag = TRUE;		/*诊断仪在线标志有效*/
		st_Uds_Dcm_Info.ui16_S3_Timer = UDS_S3_SERVER_MAX;	/*重置S3Server计数器值*/

		st_Uds_Indication.ui8_SID = st_Uds_Indication.ui8_pMsgData[0U];		/*取SID*/


		/*查询是否支持该SID*/
		for(ui8_Loop_1 = 0U; ui8_Loop_1 < UDS_SID_NUMBER; ui8_Loop_1++)
		{
			if(st_Uds_Indication.ui8_SID == st_Uds_Cfg_Info[ui8_Loop_1].ui8_SID)
			{
				break;
			}
		}

		if(ui8_Loop_1 < UDS_SID_NUMBER)	/*查询到符合支持的SID*/
		{
			if(st_Uds_Indication.ui8_SID == 0x27)
			{
				Set_BootProtocolType();
			}

			/*判断地址类型是否支持*/
			if((st_Uds_Indication.ui8_pTA_Type[0U] & st_Uds_Cfg_Info[ui8_Loop_1].ui8_Addr_Support) != 0U)
			{
				/*判断Session是否支持*/
				if((st_Uds_SID_DSC_Info.ui8_Active_Session & st_Uds_Cfg_Info[ui8_Loop_1].ui8_Session_Support) != 0U)
				{
					/*判断服务无需密钥，或密钥已解锁*/
					if((st_Uds_Cfg_Info[ui8_Loop_1].b_Security_En == FALSE) || (st_Uds_SID_SA_Info.b_Security_Locked == FALSE))
					{
						if((st_Uds_Indication.ui16_pLength[0U] >= st_Uds_Cfg_Info[ui8_Loop_1].ui16_DL_Min)
								&& (st_Uds_Indication.ui16_pLength[0U] <= st_Uds_Cfg_Info[ui8_Loop_1].ui16_DL_Max))	/*判断长度是否正确*/
						{
							st_Uds_Response.b_SuppressPosRspBit = FALSE;	/*初始抑制肯定回应标志位为FALSE*/
							st_Uds_Cfg_Info[ui8_Loop_1].pFunc(&st_Uds_Indication.ui8_pMsgData[1U]
							                                    , (st_Uds_Indication.ui16_pLength[0U] - 1U));	/*执行相应SID的服务函数*/
						}
						else
						{
							st_Uds_Response.ui8_ResCode = UDS_RES_CODE_IMLOIF;	/*数据长度错误响应*/
						}
					}
					else
					{
						st_Uds_Response.ui8_ResCode = UDS_RES_CODE_SAD;	/*服务密钥未解锁响应*/
						//对于31 01 02 03 服务直接回复0x7f否定响应
						if(st_Uds_Indication.ui8_pMsgData[0U] == 0x31 && st_Uds_Indication.ui8_pMsgData[1U] == 0x01
							&& st_Uds_Indication.ui8_pMsgData[2U] == 0x02 && st_Uds_Indication.ui8_pMsgData[3U] == 0x03)
						{
							st_Uds_Response.ui8_ResCode = UDS_RES_CODE_SNSIAS;
						}
					}
				}
				else
				{
					if(st_Uds_SID_DSC_Info.ui8_Active_Session  == UDS_EXTENDED_SESSION_ACTIVE &&
							st_Uds_Indication.ui16_pLength[0U] == 4
							&& st_Uds_Indication.ui8_pMsgData[0U] == 0x31
							&& st_Uds_Indication.ui8_pMsgData[1U] == 0x01
							&& st_Uds_Indication.ui8_pMsgData[2U] == 0xF0
							&& st_Uds_Indication.ui8_pMsgData[3U] == 0x02 )
					{
						AppProgCondtion = 1;
						st_Uds_Response.ui16_pLength[0U] = 5U;
						st_Uds_Response.ui8_pMsgData[0U] = 0x71;
						st_Uds_Response.ui8_pMsgData[1U] = 0x01;
						st_Uds_Response.ui8_pMsgData[2U] = 0xF0;
						st_Uds_Response.ui8_pMsgData[3U] = 0x02;
						st_Uds_Response.ui8_pMsgData[4U] = 0x00;
					}
					else
					{
					    st_Uds_Response.ui8_ResCode = UDS_RES_CODE_SNSIAS;	/*服务在工作Session下不支持响应*/
					}
				}
			}
			else	/*不支持该地址类型*/
			{
				//nop();	/*无否定回应*/
			}
		}
		else	/*不支持该SID*/
		{
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_SNS;	/*不支持该服务响应*/
		}
	}

	if((st_Uds_SID_DSC_Info.ui8_Active_Session != UDS_DEFAULT_SESSION_ACTIVE)
			&& (st_Uds_Response.ui16_pLength[0U] == 0U))	/*如果工作Session不在default session，并且无等待发送的数据*/
	{
		if(st_Uds_Dcm_Info.ui16_S3_Timer > 0U)
		{
			st_Uds_Dcm_Info.ui16_S3_Timer--;
			if(st_Uds_Dcm_Info.ui16_S3_Timer == 0U)			/*S3Server计数器减到0，切换到default Session*/
			{
				st_Uds_SID_TP_Info.b_TesterPresentFlag = FALSE;		/*诊断仪在线标志无效*/
				UdsFunc_Init();             /*Uds初始化*/
				UdsFunc_ChangeSession_Init();				/*切换session初始化*/
				st_Uds_SID_DSC_Info.ui8_Active_Session = UDS_DEFAULT_SESSION_ACTIVE;

				/*复位*/
				BOOT_vDoReset();
			}
		}
	}
}

/*************************************************************************/
/*
Function:		void UdsFunc_Receiver_Response(void)

Description: 	此函数用于UDS接收端响应

Parameters: 	void

Return:       	void

Return Values:  无

Remarks:

Example:
*/
void UdsFunc_Receiver_Response(void)
{
	if(st_Uds_Response.ui8_ResCode != UDS_RES_CODE_INVALID)	/*判断响应码是否有效*/
	{
		/*判断目标地址为功能地址并且错误代码为SNS，SFNS，ROOR*/
		if((st_Uds_Indication.ui8_pTA_Type[0U] == UDS_ADDR_TYPE_FUNC)
					&& ((st_Uds_Response.ui8_ResCode == UDS_RES_CODE_SNS)
						|| (st_Uds_Response.ui8_ResCode == UDS_RES_CODE_SFNS)
						|| (st_Uds_Response.ui8_ResCode == UDS_RES_CODE_ROOR)
						|| (st_Uds_Response.ui8_ResCode == UDS_RES_CODE_SFNSIAS)))
		{
			st_Uds_Response.ui16_pLength[0U] = 0U;	/*抑制负响应*/
		}
		else
		{
			if(st_Uds_Response.ui8_ResCode == UDS_RES_CODE_PR)	/*判断正响应或负响应*/
			{
				if(st_Uds_Response.b_SuppressPosRspBit == TRUE)	/*判断抑制正响应位是否为TRUE*/
				{
					st_Uds_Response.b_SuppressPosRspBit = FALSE;
					st_Uds_Response.ui16_pLength[0U] = 0U;/*抑制正响应*/
				}
				else
				{
					/*最终回应正响应数据*/
					st_Uds_Response.ui8_pMsgData[0U] = st_Uds_Indication.ui8_SID + 0x40U;
					st_Uds_Response.ui16_pLength[0U] += 1U;	/*增加SID字节长度*/
				}
			}
			else
			{
				/*最终回应负响应数据*/
				st_Uds_Response.ui16_pLength[0U] = 3U;
				st_Uds_Response.ui8_pMsgData[0U] = 0x7FU;
				st_Uds_Response.ui8_pMsgData[1U] = st_Uds_Indication.ui8_SID;
				st_Uds_Response.ui8_pMsgData[2U] = st_Uds_Response.ui8_ResCode;
			}
		}

		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_INVALID;	/*响应码无效*/
	}
}

/*************************************************************************/
/*
Function:		void UdsFunc_Receiver_Appl_Deal(void)

Description: 	此函数用于UDS接收端Appl任务处理

Parameters: 	void

Return:       	void

Return Values:  无

Remarks:

Example:
*/
void UdsFunc_Receiver_Appl_Deal(void)
{
	uint8 ui8_Return;

	switch(st_Uds_Dcm_Info.ui8_Cur_Task)	/*UDS Dcm任务状态机*/
	{
		case UDS_TASK_IDLE:		/*空闲状态*/
		{
			break;
		}

		case UDS_TASK_SID_DSC:	/*DiagnosticSessionControl任务*/
		{
			ui8_Return = UdsFunc_SID_DSC_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					&st_Uds_Response.ui8_pMsgData[1U], &st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}

		case UDS_TASK_SID_ER:	/*ECUReset任务*/
		{
			ui8_Return = UdsFunc_SID_ER_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					&st_Uds_Response.ui8_pMsgData[1U], &st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}

		case UDS_TASK_SID_SA:	/*SecurityAccess任务*/
		{
			ui8_Return = UdsFunc_SID_SA_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					&st_Uds_Response.ui8_pMsgData[1U], &st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}

		case UDS_TASK_SID_TP:	/*TesterPresent任务*/
		{
			ui8_Return = UdsFunc_SID_TP_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					&st_Uds_Response.ui8_pMsgData[1U], &st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}

		case UDS_TASK_SID_RDBI:	/*ReadDataByIdentifier任务*/
		{
			ui8_Return = UdsFunc_SID_RDBI_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					&st_Uds_Response.ui8_pMsgData[1U], &st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}

		case UDS_TASK_SID_WDBI:	/*WriteDataByIdentifier任务*/
		{
			ui8_Return = UdsFunc_SID_WDBI_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					&st_Uds_Response.ui8_pMsgData[1U], &st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}

		case UDS_TASK_SID_RD:	/*RequestDownload任务*/
		{
			ui8_Return = UdsFunc_SID_RD_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					&st_Uds_Response.ui8_pMsgData[1U], &st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}

		case UDS_TASK_SID_TD:	/*TransferData任务*/
		{

			ui8_Return = UdsFunc_SID_TD_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					(st_Uds_Indication.ui16_pLength[0U] - 1U), &st_Uds_Response.ui8_pMsgData[1U],
					&st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}

		case UDS_TASK_SID_RTE:	/*RequestTransferExit任务*/
		{
			ui8_Return = UdsFunc_SID_RTE_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					&st_Uds_Response.ui8_pMsgData[1U], &st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}

		case UDS_TASK_SID_RC:	/*RoutineControl任务*/
		{
			ui8_Return = UdsFunc_SID_RC_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					&st_Uds_Response.ui8_pMsgData[1U], &st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}

		case UDS_TASK_SID_CC:	/*RequestTransferExit任务*/
		{
			ui8_Return = UdsFunc_SID_CC_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					&st_Uds_Response.ui8_pMsgData[1U], &st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}
		
		case UDS_TASK_SID_CDS:	/*RequestTransferExit任务*/
		{
			ui8_Return = UdsFunc_SID_CDS_Appl_Deal(&st_Uds_Indication.ui8_pMsgData[1U],
					&st_Uds_Response.ui8_pMsgData[1U], &st_Uds_Response.ui16_pLength[0U]);

			if(ui8_Return == E_OK)	/*函数执行完毕*/
			{
				st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;	/*跳转空闲状态*/
			}
			break;
		}

		default:
		{
			st_Uds_Dcm_Info.ui8_Cur_Task = UDS_TASK_IDLE;
			break;
		}
	}
}

/*************************************************************************/
/*
Function:		void UdsFunc_Receiver_Task(void)

Description: 	此函数用于UDS接收端任务处理

Parameters: 	void

Return:       	void

Return Values:  无

Remarks:

Example:
*/
void UdsFunc_Receiver_Task(void)
{
	TpFunc_Task();				/*TP任务处理*/

	if(st_Uds_Dcm_Info.b_Service_Enable == TRUE)	/*UDS服务使能时才执行UDS任务*/
	{
		UdsFunc_A_PDU_Analysis();		/*A_PDU解析*/
		UdsFunc_Receiver_Appl_Deal();	/*Appl任务处理*/
		UdsFunc_Receiver_Response();	/*接收端响应*/
	}
}

/*************************************************************************/
/*
Function:		void UdsFunc_Service_Enable(void)

Description: 	此函数用于使能UDS服务

Parameters: 	void

Return:       	void

Return Values:  无

Remarks:

Example:
*/
void UdsFunc_Service_Enable(void)
{
	st_Uds_Dcm_Info.b_Service_Enable = TRUE;
}

/*************************************************************************/
/*
Function:		void UdsFunc_Service_Disnable(void)

Description: 	此函数用于禁止UDS服务

Parameters: 	void

Return:       	void

Return Values:  无

Remarks:

Example:
*/
void UdsFunc_Service_Disnable(void)
{
	st_Uds_Dcm_Info.b_Service_Enable = FALSE;
}
