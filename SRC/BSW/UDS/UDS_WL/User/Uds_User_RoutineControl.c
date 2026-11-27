
#include "Uds_User_Include.h"

extern boolean ProFinishFlag;
/*************************************************************************/
/*
Function:		void UdsFunc_SID_RC_DID_Callback
				(uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_RC_DID服务回调

Parameters: 	ui8_pInd(不含SID、ControlOption和和DID)
				ui8_pRes(不含SID、ControlOption和和DID)
				ui16_pResLen

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_RC_DID_F001_Callback
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	uint32  crc= 0;

//	uint32  crc= *(u32*)(ui32_ReqDownloadMemAddr - 8);
	crc = ((uint32)Fls_Read(ui32_ReqDownloadMemAddr - 8) << 24) |
		  ((uint32)Fls_Read(ui32_ReqDownloadMemAddr - 7) << 16) |
		  ((uint32)Fls_Read(ui32_ReqDownloadMemAddr - 6) << 8) |
		  (uint32)Fls_Read(ui32_ReqDownloadMemAddr - 5);
	//CAN_vTxTest();
	if((st_Uds_SID_TD_Info.b_FlashDrvDnldingFlag == TRUE) || (st_Uds_SID_TD_Info.b_AppCodeDnldingFlag == TRUE))
	{
		ui32_RoutineProgDataCrc = ui32_RoutineProgDataCrc ^ 0xFFFFFFFF;
		//CAN_vTxTest1();
		if((crc > 0) && (crc == ui32_RoutineProgDataCrc)) //CRC必须大于0
		{
			if(st_Uds_SID_TD_Info.b_FlashDrvDnldingFlag == TRUE)
			{
				st_Uds_SID_TD_Info.b_FlashDrvDnldingFlag = FALSE;
				st_Uds_SID_TD_Info.b_FlashDrvValidFlag = TRUE;
			}
			else if(st_Uds_SID_TD_Info.b_AppCodeDnldingFlag == TRUE)
			{
				st_Uds_SID_TD_Info.b_AppCodeDnldingFlag = FALSE;
				st_Uds_SID_TD_Info.b_AppCodeCrcOkFlag = TRUE;
			}
			/*回应数据*/
			ui16_pResLen[0U] = 1U;
			ui8_pRes[0U] = 0x00; //事务执行成功
		}
		else
		{
			ui16_pResLen[0U] = 1U;
			ui8_pRes[0U] = 0x01;
		}
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
	}
	else
	{
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_CNC;	/*条件不正确，未下载FLASH DRIVER*/
	}
	b_Return = E_OK;

	return	b_Return;
}

boolean UdsFunc_SID_RC_DID_0203_Callback
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
#if 1
	/*回应数据*/
	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_SNSIAS;//支持,bootload下不支持该命令
	//st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/

#else
	/*回应数据*/
	ui16_pResLen[0U] = 1U;
	ui8_pRes[0U] = 0x00;
	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
#endif
	b_Return = E_OK;

	return	b_Return;
}

boolean UdsFunc_SID_RC_DID_FF00_Callback_CX
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	boolean rst;

	if(st_Uds_SID_RD_Info.b_ReqDownloadFlag == FALSE)	/*判断是否有download正在处理*/
	{
		//取download地址
		ui32_ReqDownloadMemAddr = (uint32)ui8_pInd[0U] * 0x100U * 0x100U * 0x100U;
		ui32_ReqDownloadMemAddr += (uint32)ui8_pInd[1U] * 0x100U * 0x100U;
		ui32_ReqDownloadMemAddr += (uint32)ui8_pInd[2U] * 0x100U;
		ui32_ReqDownloadMemAddr += (uint32)ui8_pInd[3U];

		//取download长度
		ui32_ReqDownloadMemSize = (uint32)ui8_pInd[4U] * 0x100U * 0x100U * 0x100U;;
		ui32_ReqDownloadMemSize += (uint32)ui8_pInd[5U] * 0x100U * 0x100U;
		ui32_ReqDownloadMemSize += (uint32)ui8_pInd[6U] * 0x100U;
		ui32_ReqDownloadMemSize += (uint32)ui8_pInd[7U];

		st_Uds_SID_RD_Info.ui16_PageSize  = PAGE_SIZE;// INVALID_PAGE_SIZE;
//		if((st_Uds_SID_RD_Info.ui16_PageSize != INVALID_PAGE_SIZE))
//		{

		st_Uds_SID_RD_Info.b_ReqDownloadFlag = FALSE;		/*RequestDownload命令完成*/
		st_Uds_SID_TD_Info.b_TransferDataFlag = FALSE;		/*TransferData状态清零*/
		//Fls_Erase(ui32_ReqDownloadMemAddr, st_Uds_SID_RD_Info.ui16_PageSize);
		if ((ui32_ReqDownloadMemAddr >= FLASH_APPENTRY_ADDRESS) && ((ui32_ReqDownloadMemAddr + ui32_ReqDownloadMemSize)  <= FLASH_LIMIT_ADDRESS))
		{
			rst = Fls_Erase(ui32_ReqDownloadMemAddr, ui32_ReqDownloadMemSize);

			if(rst == 1)
			{
				st_Uds_Response.ui8_ResCode = UDS_RES_CODE_GPF;    /*数据越界错误响应*/
			}
			else
			{
				st_Uds_SID_TD_Info.b_FlashEraseFinishFlag  = TRUE;
//				ui32_RoutineProgDataCrc  = 0xFFFFFFFF;
				/*回应数据*/
				ui16_pResLen[0U] = 1U;
				ui8_pRes[0U] = 0; //例程启动OK
				st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
			}
		}
		else
		{
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;    /*数据越界错误响应*/
		}

	}

	else	/*上一组download未完成，不接受新的download*/
	{
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_UDNA;	/*不接受upload或download响应*/
	}

	b_Return = E_OK;

	return	b_Return;

}

boolean UdsFunc_SID_RC_DID_FF01_Callback_CX
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	 uint32 i;
	  boolean b_Return;
	  uint32 addr,size;
	  uint16 ecc = 0;
	  addr = (uint32)ui8_pInd[0U] * 0x100U * 0x100U * 0x100U;
	  addr += (uint32)ui8_pInd[1U] * 0x100U * 0x100U;
	  addr += (uint32)ui8_pInd[2U] * 0x100U;
	  addr += (uint32)ui8_pInd[3U];

	  //取download长度
	  size = (uint32)ui8_pInd[4U] * 0x100U * 0x100U * 0x100U;;
	  size += (uint32)ui8_pInd[5U] * 0x100U * 0x100U;
	  size += (uint32)ui8_pInd[6U] * 0x100U;
	  size += (uint32)ui8_pInd[7U];


	  for(i=0;i<size;i++)
	  {
		 ecc += Fls_Read(addr+i);
	  }
	  ecc = (uint16)(~ecc);
	  /*回应数据*/
	  ui16_pResLen[0U] = 2U;

	  ui8_pRes[0U] = (uint8)(ecc >> 8);
	  ui8_pRes[1U] = (uint8)(ecc);

	  st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;  /*正响应*/

	  b_Return = E_OK;
	  return  b_Return;
}
////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////
boolean UdsFunc_SID_RC_DID_FF00_Callback_QC
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	boolean rst;
	//if(st_Uds_SID_TD_Info.b_FlashDrvValidFlag == TRUE)//TG7_TC9_SC1
	//{
	if(st_Uds_SID_RD_Info.b_ReqDownloadFlag == FALSE)	/*判断是否有download正在处理*/
	{

		//取download地址
		ui32_ReqDownloadMemAddr = (uint32)ui8_pInd[1U] * 0x100U * 0x100U * 0x100U;
		ui32_ReqDownloadMemAddr += (uint32)ui8_pInd[2U] * 0x100U * 0x100U;
		ui32_ReqDownloadMemAddr += (uint32)ui8_pInd[3U] * 0x100U;
		ui32_ReqDownloadMemAddr += (uint32)ui8_pInd[4U];

		//取download长度
		ui32_ReqDownloadMemSize = (uint32)ui8_pInd[5U] * 0x100U * 0x100U * 0x100U;;
		ui32_ReqDownloadMemSize += (uint32)ui8_pInd[6U] * 0x100U * 0x100U;
		ui32_ReqDownloadMemSize += (uint32)ui8_pInd[7U] * 0x100U;
		ui32_ReqDownloadMemSize += (uint32)ui8_pInd[8U];

		st_Uds_SID_RD_Info.ui16_PageSize  = PAGE_SIZE;// INVALID_PAGE_SIZE;


		if(ui8_pInd[0U] == 0x44U)
		{
			st_Uds_SID_RD_Info.b_ReqDownloadFlag = FALSE;		/*RequestDownload命令完成*/
			st_Uds_SID_TD_Info.b_TransferDataFlag = FALSE;		/*TransferData状态清零*/
			//Fls_Erase(ui32_ReqDownloadMemAddr, st_Uds_SID_RD_Info.ui16_PageSize);
			if ((ui32_ReqDownloadMemAddr >= FLASH_APPENTRY_ADDRESS) && ((ui32_ReqDownloadMemAddr + ui32_ReqDownloadMemSize)  <= FLASH_LIMIT_ADDRESS))
			{
				rst = Fls_Erase(ui32_ReqDownloadMemAddr, ui32_ReqDownloadMemSize);
				if(rst == 1)
				{
					st_Uds_Response.ui8_ResCode = UDS_RES_CODE_GPF;    /*数据越界错误响应*/
				}
				else
				{
					st_Uds_SID_TD_Info.b_FlashEraseFinishFlag  = TRUE;
					ui32_RoutineProgDataCrc  = 0xFFFFFFFF;
					/*回应数据*/
					ui16_pResLen[0U] = 1U;
					ui8_pRes[0U] = 0; //例程启动OK
					st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/
				}
			}
			else
			{
				st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;    /*数据越界错误响应*/
			}
		}
		else	//数据越界错误
		{
			st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;	/*数据越界错误响应*/
		}
	}

	else	/*上一组download未完成，不接受新的download*/
	{
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_UDNA;	/*不接受upload或download响应*/
	}

	//else
	//{
	//	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_CNC;	/*条件不正确，未下载FLASH DRIVER*/
	//}
	b_Return = E_OK;

	return	b_Return;

}

boolean UdsFunc_SID_RC_DID_FF01_Callback_QC
	(uint8 CtrlOpt, uint8 *ui8_pInd, uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
    boolean b_Return;
    if(st_Uds_SID_TD_Info.b_AppCodeCrcOkFlag == TRUE)
	{
  	  ExtProgReq_FinishHandle();
	  ui8_pRes[0U] = 0x00;
	}
	else
	{
	  ui8_pRes[0U] = 0x01;
	}

    /*回应数据*/
	ui16_pResLen[0U] = 1U;

	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;  /*正响应*/
	b_Return = E_OK;
	return  b_Return;
}

