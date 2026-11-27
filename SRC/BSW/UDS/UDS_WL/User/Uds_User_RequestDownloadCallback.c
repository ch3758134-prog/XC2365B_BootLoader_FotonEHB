
#include "Uds_User_Include.h"

Struct_Uds_SID_RD_Info	st_Uds_SID_RD_Info;	/*UDS SID_RD信息*/

uint32 ui32_ReqDownloadMemAddr;		/*下载地址*/
uint32 ui32_ReqDownloadMemSize;		/*下载数据长度*/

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
boolean UdsFunc_SID_RD_Callback
	(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	//uint8 i;
	//uint8 flashAim=0;
	if((st_Uds_SID_TD_Info.b_FlashDrvValidFlag == FALSE) || (st_Uds_SID_TD_Info.b_FlashEraseFinishFlag == TRUE))
	{
		if(st_Uds_SID_RD_Info.b_ReqDownloadFlag == FALSE)	/*判断是否有download正在处理*/
		{
			//取download地址
			ui32_ReqDownloadMemAddr = (uint32)ui8_pInd[2U] * 0x100U * 0x100U * 0x100U;
			ui32_ReqDownloadMemAddr += (uint32)ui8_pInd[3U] * 0x100U * 0x100U;
			ui32_ReqDownloadMemAddr += (uint32)ui8_pInd[4U] * 0x100U;
			ui32_ReqDownloadMemAddr += (uint32)ui8_pInd[5U];

			//取download长度
			ui32_ReqDownloadMemSize = (uint32)ui8_pInd[6U] * 0x100U * 0x100U * 0x100U;;
			ui32_ReqDownloadMemSize += (uint32)ui8_pInd[7U] * 0x100U * 0x100U;
			ui32_ReqDownloadMemSize += (uint32)ui8_pInd[8U] * 0x100U;
			ui32_ReqDownloadMemSize += (uint32)ui8_pInd[9U];

			if (((Get_BootProtocolType() == BootProtocolCortex) ?
                 FLASH_APP_RANGE_VALID(ui32_ReqDownloadMemAddr, ui32_ReqDownloadMemSize) :
                 FLASH_MANU_DOWNLOAD_RANGE_VALID(ui32_ReqDownloadMemAddr, ui32_ReqDownloadMemSize))
				|| ((ui32_ReqDownloadMemAddr == BSL_FLS_DRV_START) && ((ui32_ReqDownloadMemAddr + ui32_ReqDownloadMemSize)  <= BSL_FLS_DRV_END)))
			{
				st_Uds_SID_RD_Info.ui16_PageSize  = PAGE_SIZE;

				if((ui8_pInd[0U] == 0x00U) && (ui8_pInd[1U] == 0x44U)
												&& (st_Uds_SID_RD_Info.ui16_PageSize != INVALID_PAGE_SIZE))
				{
					/* Manu: a new App download invalidates the previous verification result
					   (the download-in-progress state stays managed by 0x36/F001 as before) */
					if(Get_BootProtocolType() != BootProtocolCortex)
					{
						st_Uds_SID_TD_Info.b_AppCodeVerifyOkFlag = FALSE;
                        /* A complete signed image enables streaming SHA. For
                           other shapes, F001 retains its full-Flash check. */
                        Uds_AppSha256_Begin(ui32_ReqDownloadMemAddr, ui32_ReqDownloadMemSize);
					}
                    else
                    {
                        Uds_AppSha256_Reset();
                    }
					st_Uds_SID_RD_Info.b_ReqDownloadFlag = TRUE;		/*RequestDownload命令完成*/
					st_Uds_SID_TD_Info.b_TransferDataFlag = FALSE;		/*TransferData状态清零*/
					ui8_NewBlockSequenceCounter = 0x01U;				/*接收到requestdownload命令，初始化为0x01*/
					ui8_LastBlockSequenceCounter = 0x01U;				/*接收到requestdownload命令，初始化为0x01*/

					if(Get_BootProtocolType() == BootProtocolCortex) //COTEXR的诊断协议
					{
						/*回应数据*/
						ui16_pResLen[0U] = 5U;
						ui8_pRes[0U] = 0x20U;
						ui8_pRes[1U] = 0;
						ui8_pRes[2U] = 0;
						ui8_pRes[3U] = ((st_Uds_SID_RD_Info.ui16_PageSize + 2U) / 256U) & 0xFFU;
						ui8_pRes[4U] = (st_Uds_SID_RD_Info.ui16_PageSize + 2U) & 0xFFU;
					}
					else
					{
						ui16_pResLen[0U] = 3U;
						ui8_pRes[0U] = 0x20U;
						ui8_pRes[1U] = ((st_Uds_SID_RD_Info.ui16_PageSize + 2U) / 256U) & 0xFFU;
						ui8_pRes[2U] = (st_Uds_SID_RD_Info.ui16_PageSize + 2U) & 0xFFU;
					}

					st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
				}
				else	//数据越界错误
				{
					st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;	/*数据越界错误响应*/
				}
			}
			else
			{
				st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;	/*数据越界错误响应*/
			}
		}
		else	/*上一组download未完成，不接受新的download*/
		{
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_UDNA;	/*不接受upload或download响应*/
		}
	}
	else	/*上一组download未完成，不接受新的download*/
	{
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_UDNA;	/*不接受upload或download响应*/
	}
	b_Return = E_OK;

	return	b_Return;
}


