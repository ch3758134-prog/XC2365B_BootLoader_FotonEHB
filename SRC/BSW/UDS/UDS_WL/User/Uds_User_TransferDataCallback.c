
#include "Uds_User_Include.h"

Struct_Uds_SID_TD_Info	st_Uds_SID_TD_Info;	/*UDS SID_TD信息*/

uint8 ui8_NewBlockSequenceCounter;		/*新的transfer data序号*/
uint8 ui8_LastBlockSequenceCounter;		/*上一个处理的transfer data序号*/

uint8 pubData11[8];
uint32 LastPageCrc32;                 /*CRC32结果*/

/*----------------------------------------------------------------------------------------------------*/
/*
Function:		boolean UdsDownloadFlsDrv(uint32 TargetAddress, const uint8 *SourceAddressPtr, uint32 Length)
Description:	下载Fls驱动函数
Input:			TargetAddress，*SourceAddressPtr，Length
Output:  		void
Return:			boolean
Time:
Others:
Physical Test：

*/
boolean UdsDownloadFlsDrv(uint32 TargetAddress, uint8 *SourceAddressPtr, uint32 Length)
{
	boolean b_Return;
	uint16	ui16_Loop_1;

	uint8* ui8_Memory_Point = (uint8*)(TargetAddress);	//指向写入的目标地址

	for(ui16_Loop_1 = 0U; ui16_Loop_1 < Length; ui16_Loop_1++)
	{
		*ui8_Memory_Point = *SourceAddressPtr;
		ui8_Memory_Point++;
		SourceAddressPtr++;
	}

	b_Return = E_OK;

	return b_Return;
}/* End of Function: */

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


boolean UdsFunc_SID_TD_Callback
	(uint8 *ui8_pInd, uint16 ui16_IndLen, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	boolean b_Download_Return;			/*download返回状态*/
	uint16	ui16_Loop_1;
	unsigned char far * ui8_Memory_Point;
	//st_Uds_SID_RD_Info.ui16_PageSize = ui16_IndLen - 1;
	if(ui16_IndLen == (st_Uds_SID_RD_Info.ui16_PageSize + 1U))
	{
		if(st_Uds_SID_RD_Info.b_ReqDownloadFlag == TRUE)	/*判断之前是否收到0x34服务*/
		{
			if((ui8_pInd[0U] == ui8_NewBlockSequenceCounter) || (ui8_pInd[0U] == ui8_LastBlockSequenceCounter))
			{
				b_Download_Return = E_OK;
				if(ui8_pInd[0U] == ui8_NewBlockSequenceCounter)	/*接受到新的Block才执行写，若还是上一次Block，只回应Positive不重复写*/
				{
					//if((ui32_ReqDownloadMemAddr >= BSL_FLS_DRV_START) && (ui32_ReqDownloadMemAddr <= BSL_FLS_DRV_END))
					//{
						/*下载Fls驱动*/
					//	st_Uds_SID_TD_Info.b_FlashDrvDnldingFlag = TRUE;
					//	b_Download_Return = UdsDownloadFlsDrv(ui32_ReqDownloadMemAddr,&ui8_pInd[1U],st_Uds_SID_RD_Info.ui16_PageSize);
					//}
					//else if ((ui32_ReqDownloadMemAddr >= FLASH_APPENTRY_ADDRESS) && (ui32_ReqDownloadMemAddr <= FLASH_LIMIT_ADDRESS))
					if ((Get_BootProtocolType() == BootProtocolCortex) ?
                    FLASH_APP_RANGE_VALID(ui32_ReqDownloadMemAddr, st_Uds_SID_RD_Info.ui16_PageSize) :
                    FLASH_MANU_DOWNLOAD_RANGE_VALID(ui32_ReqDownloadMemAddr, st_Uds_SID_RD_Info.ui16_PageSize))
				    {
				       /*下载APP1L*/
						st_Uds_SID_TD_Info.b_AppCodeDnldingFlag = TRUE;
						b_Download_Return = Fls_Write(ui32_ReqDownloadMemAddr,(uint8*)&ui8_pInd[1U],st_Uds_SID_RD_Info.ui16_PageSize);
					}
					else
					{
						b_Download_Return = E_NOT_OK;
						//CAN_vTxTest();
					}

					/*判断数据是否被正确写进FLASH*/
					ui8_Memory_Point = (unsigned char far *)(ui32_ReqDownloadMemAddr);
					for(ui16_Loop_1 = 0U; ui16_Loop_1 < st_Uds_SID_RD_Info.ui16_PageSize; ui16_Loop_1++)
					{
						if((*ui8_Memory_Point) != ui8_pInd[ui16_Loop_1 + 1U])// 写入数据校验
						{
							b_Download_Return = E_NOT_OK;
							break;
						}
						ui8_Memory_Point++;
					}

					if(b_Download_Return == E_OK)
					{
						if(Get_BootProtocolType() == BootProtocolCortex) //COTEXR的诊断协议
						{
							;
						}
						else
						{
							/* Legacy APP CRC accumulation (replaced by the SHA-256 + RSA-2048 check in
							   F001), kept at its former location (totalBytes was removed with it):
							totalBytes += st_Uds_SID_RD_Info.ui16_PageSize;
							if(ui32_ReqDownloadMemSize <= st_Uds_SID_RD_Info.ui16_PageSize)
							{
								totalBytes -= 8;
							}
							ui32_RoutineProgDataCrc = calculate_Crc32(ui32_RoutineProgDataCrc,&ui8_pInd[1U],totalBytes);
							*/
                            /* Only after a new page is written and verified. The
                               helper excludes the fixed 256-byte RSA signature. */
                            Uds_AppSha256_PageWritten(ui32_ReqDownloadMemAddr,
                                                       &ui8_pInd[1U],
                                                       st_Uds_SID_RD_Info.ui16_PageSize);
						}
						ui8_LastBlockSequenceCounter = ui8_NewBlockSequenceCounter;
						ui8_NewBlockSequenceCounter += 1U;
						ui8_NewBlockSequenceCounter = ui8_NewBlockSequenceCounter % 256;
						ui32_ReqDownloadMemAddr += st_Uds_SID_RD_Info.ui16_PageSize;
						if(ui32_ReqDownloadMemSize > st_Uds_SID_RD_Info.ui16_PageSize)
						{
							ui32_ReqDownloadMemSize -= st_Uds_SID_RD_Info.ui16_PageSize;
						}
						else
						{
							ui32_ReqDownloadMemSize = 0U;
							st_Uds_SID_RD_Info.b_ReqDownloadFlag = FALSE;	/*download全部完成后，清requestdownload标志*/
							st_Uds_SID_TD_Info.b_ApplRefreashedFlag = TRUE;	/*Appl更新了*/
							st_Uds_SID_TD_Info.b_TransferDataFlag = TRUE;	/*TransferData命令完成*/
						}
					}
				}

				if(b_Download_Return == E_OK)
				{
					/*回应数据*/
					ui16_pResLen[0U] = 1U;
					ui8_pRes[0U] = ui8_LastBlockSequenceCounter;
					st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
				}
				else
				{
                    /* A failed write/readback must not leave a reusable digest. */
                    Uds_AppSha256_Reset();
					st_Uds_Response.ui8_ResCode = UDS_RES_CODE_GPF;	/*编程错误响应*/
				}
			}
			else
			{
				st_Uds_Response.ui8_ResCode = UDS_RES_CODE_WBSC;	/*Block序号错误响应*/
			}
		}
		else
		{
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_RSE;	/*请求顺序错误响应*/
		}
	}
	else
	{
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_IMLOIF;	/*数据长度错误响应*/
	}

	b_Return = E_OK;

	return	b_Return;
}


