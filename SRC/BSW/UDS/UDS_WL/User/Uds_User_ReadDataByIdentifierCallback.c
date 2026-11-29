
#include "Uds_User_Include.h"
#include "PartInfo.h"

//
//const	uint8	ui8_Boot_Version[4U] = {'B','T','\xAA','\x55'};
//工厂模式，安全算法的种子及秘钥均为0
const uint8 ui8_Boot_Version[4U] = {'B','T','\x00','\x01'};

//BootLoader版本信息
#define RDID_F183_LEN 10U
const uint8 ui8_Uds_SID_RDBI_DID_F183[RDID_F183_LEN] __at(0xC03F30U)
	= {'B','t','A','b','s','V','5','.','1','0'};
const u8 hwVer[10] = "0.0.1     "; //F191
const u8 swVer[10] = "01.01.00  "; //F189
/*************************************************************************/
/*
Function:		void UdsFunc_SID_RDBI_DID_F160_Callback
				(uint8 *ui8_pRes, uint16 *ui16_pResLen)

Description: 	此函数用于SID_RDBI_DID_F160服务回调

Parameters: 	ui8_pRes(不含SID和DID)
				ui16_pResLen(不含SID和DID)

Return:       	boolean

Return Values:  E_OK		任务完成
				E_NOT_OK	任务未完成

Remarks:

Example:
*/
boolean UdsFunc_SID_RDBI_DID_F160_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;

	/*回应数据*/
	ui16_pResLen[0U] = 2U;
	ui8_pRes[0U] = ui8_Boot_Version[2U];
	ui8_pRes[1U] = ui8_Boot_Version[3U];
	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/

	b_Return = E_OK;

	return	b_Return;
}

boolean UdsFunc_SID_RDBI_DID_F183_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	uint8 i;
	/*回应数据*/
	ui16_pResLen[0U] = RDID_F183_LEN;
	for(i=0;i<RDID_F183_LEN;i++)
		ui8_pRes[i] = ui8_Uds_SID_RDBI_DID_F183[i];

	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/

	b_Return = E_OK;

	return	b_Return;
}

boolean UdsFunc_SID_RDBI_DID_F184_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	uint8 i;
	/*回应数据*/
	ui16_pResLen[0U] = WDID_F184_LEN;
	for(i=0;i<WDID_F184_LEN;i++)
		ui8_pRes[i] = ui8_Uds_WDBI_DID_F184_PTR[i];

	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/

	b_Return = E_OK;

	return	b_Return;
}

boolean UdsFunc_SID_RDBI_DID_F199_Callback
	(uint8 *ui8_pRes, uint16 *ui16_pResLen)
{
	boolean	b_Return;
	uint8 i;
	/*回应数据*/
	ui16_pResLen[0U] = WDID_F199_LEN;
	for(i=0;i<WDID_F199_LEN;i++)
		ui8_pRes[i] = ui8_Uds_WDBI_DID_F199_PTR[i];

	st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;	/*正响应*/

	b_Return = E_OK;

	return	b_Return;
}

/* New part-information DIDs belong to the Foton (non-Cortex) path. */
static boolean PartInfo_Reply(uint16 did, uint8 *data, uint16 *length)
{
    *length = 0U;
    if(Get_BootProtocolType() == BootProtocolCortex)
    {
        st_Uds_Response.ui8_ResCode = UDS_RES_CODE_ROOR;
    }
    else if(PartInfo_Read(did, data, length) == TRUE)
    {
        st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;
    }
    else
    {
        st_Uds_Response.ui8_ResCode = UDS_RES_CODE_CNC;
    }
    return E_OK;
}

boolean UdsFunc_SID_RDBI_DID_F191_Callback(uint8 *data, uint16 *length)
{
    uint16 i;
    if(Get_BootProtocolType() != BootProtocolCortex)
    {
        return PartInfo_Reply(0xF191U, data, length);
    }
    *length = 10U;
    for(i = 0U; i < 10U; i++)
    {
        data[i] = hwVer[i];
    }
    st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;
    return E_OK;
}

boolean UdsFunc_SID_RDBI_DID_F189_Callback(uint8 *data, uint16 *length)
{
    uint16 i;
    if(Get_BootProtocolType() != BootProtocolCortex)
    {
        return PartInfo_Reply(0xF189U, data, length);
    }
    *length = 10U;
    for(i = 0U; i < 10U; i++)
    {
        data[i] = swVer[i];
    }
    st_Uds_Response.ui8_ResCode = UDS_RES_CODE_PR;
    return E_OK;
}

boolean UdsFunc_SID_RDBI_DID_F18A_Callback(uint8 *data, uint16 *length)
{
    return PartInfo_Reply(0xF18AU, data, length);
}

boolean UdsFunc_SID_RDBI_DID_F187_Callback(uint8 *data, uint16 *length)
{
    return PartInfo_Reply(0xF187U, data, length);
}

boolean UdsFunc_SID_RDBI_DID_F197_Callback(uint8 *data, uint16 *length)
{
    return PartInfo_Reply(0xF197U, data, length);
}
