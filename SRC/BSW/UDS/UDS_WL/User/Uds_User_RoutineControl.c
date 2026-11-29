
#include "Uds_User_Include.h"
#include "PartInfo.h"
#include "WDT.h"

extern boolean ProFinishFlag;

static uint8 appSignature[RSA2048_SIGNATURE_SIZE];
static uint8 appSha256Digest[SHA256_DIGEST_SIZE];

/* Fast SHA is used only for one complete, sequential Manu signed image download.
   Other legacy download shapes retain the original F001 Flash re-read path. */
static boolean appSha256FastActive = FALSE;
static uint32 appSha256NextAddress = FLASH_SIGNEDAPP_START_ADDRESS;

void Uds_AppSha256_Reset(void)
{
    appSha256FastActive = FALSE;
    appSha256NextAddress = FLASH_SIGNEDAPP_START_ADDRESS;
}

void Uds_AppSha256_Begin(uint32 address, uint32 length)
{
    Uds_AppSha256_Reset();
    if((Get_BootProtocolType() != BootProtocolCortex) &&
       (address == FLASH_SIGNEDAPP_START_ADDRESS) &&
       (length == ((FLASH_SIGNATURE_ADDRESS + (uint32)RSA2048_SIGNATURE_SIZE) - FLASH_SIGNEDAPP_START_ADDRESS)))
    {
        Sha256_Init();
        appSha256FastActive = TRUE;
    }
}

/* Invoked exactly once for each new 0x36 block after Flash write/readback
   succeeds, before the legacy address and block sequence counters advance. */
void Uds_AppSha256_PageWritten(uint32 address, const uint8 *data, uint16 length)
{
    if(appSha256FastActive != TRUE)
    {
        return;
    }
    if((length != PAGE_SIZE) || (address != appSha256NextAddress) ||
       (address >= (FLASH_SIGNATURE_ADDRESS + (uint32)RSA2048_SIGNATURE_SIZE)))
    {
        Uds_AppSha256_Reset();
        return;
    }
    if(address < FLASH_SIGNATURE_ADDRESS)
    {
        Sha256_Update(data, length);
        WDT_vServiceWDT();
    }
    /* Two signature pages are written but not included in SHA. */
    appSha256NextAddress += (uint32)length;
}

static boolean AppSignature_CheckFromFlash(void)
{
    uint32 address;
    uint16 i;

    if((st_Uds_SID_TD_Info.b_TransferDataFlag != TRUE) ||
       (ui32_ReqDownloadMemSize != 0UL))
    {
        return FALSE;
    }

    if((appSha256FastActive == TRUE) &&
       (appSha256NextAddress == (FLASH_SIGNATURE_ADDRESS + (uint32)RSA2048_SIGNATURE_SIZE)))
    {
        /* All 1981 hash pages have been written/read back and hashed once.
           The final two pages contain the signature; they are not hashed. */
        Sha256_Final(appSha256Digest);
    }
    else
    {
        /* Original verification path for non-standard or interrupted streams. */
        Sha256_Init();
        for(address = FLASH_SIGNEDAPP_START_ADDRESS; address < FLASH_SIGNATURE_ADDRESS; address += (uint32)PAGE_SIZE)
        {
            for(i = 0U; i < PAGE_SIZE; i++)
            {
                appSignature[i] = Fls_Read(address + (uint32)i);
            }
            Sha256_Update(appSignature, PAGE_SIZE);
            WDT_vServiceWDT();
        }
        Sha256_Final(appSha256Digest);
    }
    Uds_AppSha256_Reset();

    /* RSA-2048 signature block at the fixed address */
    for(i = 0U; i < RSA2048_SIGNATURE_SIZE; i++)
    {
        appSignature[i] = Fls_Read(FLASH_SIGNATURE_ADDRESS + (uint32)i);
    }
    return AppSignature_Verify(appSignature, appSha256Digest);
}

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
	boolean b_Return;

	/* Legacy APP check kept for reference: the value accumulated during 0x36 was
	   inverted and compared with the CRC32 stored in the last 4 bytes of the image.
	   Replaced by the RSA-2048 signature verification below.

	uint32  crc= 0;
	crc = ((uint32)Fls_Read(ui32_ReqDownloadMemAddr - 8) << 24) |
		  ((uint32)Fls_Read(ui32_ReqDownloadMemAddr - 7) << 16) |
		  ((uint32)Fls_Read(ui32_ReqDownloadMemAddr - 6) << 8) |
		  (uint32)Fls_Read(ui32_ReqDownloadMemAddr - 5);
	ui32_RoutineProgDataCrc = ui32_RoutineProgDataCrc ^ 0xFFFFFFFF;
	if((crc > 0) && (crc == ui32_RoutineProgDataCrc)) // CRC must be greater than 0
	{
		if(st_Uds_SID_TD_Info.b_FlashDrvDnldingFlag == TRUE)
		{
			st_Uds_SID_TD_Info.b_FlashDrvDnldingFlag = FALSE;
			st_Uds_SID_TD_Info.b_FlashDrvValidFlag = TRUE;
		}
		else if(st_Uds_SID_TD_Info.b_AppCodeDnldingFlag == TRUE)
		{
			st_Uds_SID_TD_Info.b_AppCodeDnldingFlag = FALSE;
			st_Uds_SID_TD_Info.b_AppCodeVerifyOkFlag = TRUE;
		}
		ui16_pResLen[0U] = 1U;
		ui8_pRes[0U] = 0x00;
	}
	else
	{
		ui16_pResLen[0U] = 1U;
		ui8_pRes[0U] = 0x01;
	}
	*/
	if((st_Uds_SID_TD_Info.b_FlashDrvDnldingFlag == TRUE) || (st_Uds_SID_TD_Info.b_AppCodeDnldingFlag == TRUE))
	{
		if(st_Uds_SID_TD_Info.b_FlashDrvDnldingFlag == TRUE)
		{
			/* The Flash Driver download is disabled in 0x36, so its legacy CRC check
			   (kept in the reference block above) is not executed any more. */
			ui8_pRes[0U] = 0x01U;
		}
		else if(st_Uds_SID_TD_Info.b_AppCodeDnldingFlag == TRUE)
		{
			st_Uds_SID_TD_Info.b_AppCodeVerifyOkFlag = FALSE;
			CAN_vTx78();
			if(AppSignature_CheckFromFlash() == TRUE)
			{
				st_Uds_SID_TD_Info.b_AppCodeDnldingFlag = FALSE;
				st_Uds_SID_TD_Info.b_AppCodeVerifyOkFlag = TRUE;
				ui8_pRes[0U] = 0x00U;
			}
			else
			{
				ui8_pRes[0U] = 0x01U;
			}
		}
		ui16_pResLen[0U] = 1U;
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;
	}
	else
	{
		st_Uds_Response.ui8_ResCode = UDS_RES_CODE_CNC;
	}
	b_Return = E_OK;
	return b_Return;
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
		if (FLASH_APP_RANGE_VALID(ui32_ReqDownloadMemAddr, ui32_ReqDownloadMemSize))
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
			if (FLASH_APP_RANGE_VALID(ui32_ReqDownloadMemAddr, ui32_ReqDownloadMemSize) &&
                (ui32_ReqDownloadMemAddr >= FLASH_SIGNEDAPP_START_ADDRESS))
			{
				if((st_Uds_SID_TD_Info.b_FlashEraseFinishFlag == FALSE) &&
				   (ui32_ReqDownloadMemAddr >= FLASH_SIGNEDAPP_START_ADDRESS))
				{
					/* Manu: first successful erase of this programming session and the request is
					   inside the fixed SHA/signature range - erase that range once (covers the
					   request, no sector is erased twice) so no old data can remain in the 0xFF
					   padding area. Range 0xC10000..0xC4DFFF, one Fls_Erase() call, never 0xC4E000+. */
					rst = Fls_Erase(FLASH_SIGNEDAPP_START_ADDRESS, (FLASH_LIMIT_ADDRESS - FLASH_SIGNEDAPP_START_ADDRESS));
				}
				else
				{
					/* Original behaviour: erase exactly the requested address and length */
					rst = Fls_Erase(ui32_ReqDownloadMemAddr, ui32_ReqDownloadMemSize);
				}
                /* Any new erase invalidates an earlier streamed SHA digest. */
                Uds_AppSha256_Reset();
				if(rst == 1)
				{
					st_Uds_Response.ui8_ResCode = UDS_RES_CODE_GPF;    /*数据越界错误响应*/
				}
				else
				{
					st_Uds_SID_TD_Info.b_AppCodeVerifyOkFlag = FALSE;
					st_Uds_SID_TD_Info.b_FlashEraseFinishFlag  = TRUE;
					/* Legacy application CRC initialization retained for reference. */
					//ui32_RoutineProgDataCrc  = 0xFFFFFFFF;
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
    ui8_pRes[0U] = 0x01U;
    if(st_Uds_SID_TD_Info.b_AppCodeVerifyOkFlag == TRUE)
    {
        CAN_vTx78();
        if(PartInfo_Update() == TRUE)
        {
            if(ExtProgReq_FinishHandle() == TRUE)
            {
                ui8_pRes[0U] = 0x00U;
            }
        }
    }

    /*回应数据*/
	ui16_pResLen[0U] = 1U;

	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;  /*正响应*/
	b_Return = E_OK;
	return  b_Return;
}

