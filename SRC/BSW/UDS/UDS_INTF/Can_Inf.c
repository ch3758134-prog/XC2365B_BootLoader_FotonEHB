#include "Bootload_Inf.h"
#include "Uds_User_Include.h"
#define canRxBufMAX 16
uint8 canIsUdsTx=0;

CanMsgInf canPhyFIFO_Data[canRxBufMAX];
uint8 canPhyBuf_pt=0;
uint8 canPhyBuf_pt_curr=0;
CanMsgInf canFuncFIFO_Data[canRxBufMAX];
uint8 canFuncBuf_pt=0;
uint8 canFuncBuf_pt_curr=0;

uint8  CourUdsAddrType = 0;
uint8 CourBootProtocolType = 0;



uint8 Get_BootProtocolType(void)
{
	return CourBootProtocolType;
}


void Set_BootProtocolType(void)
{
	if(CourUdsAddrType == UDS_ADDR_TYPE_CORTEX)
	{
	   CourBootProtocolType = BootProtocolCortex;
	}
	else
	{
	   CourBootProtocolType = BootProtocolManu;
	}
}

//发送1条8字节长度CAN报文
void CAN_vTx78(void)
{
    uint8 ubData[8] = {0x03,0x7f,0x31,0x78,0x00,0x00,0x00,0x00};

    if(CourUdsAddrType == UDS_ADDR_TYPE_CORTEX)
    {
    	(void)Can_sendData(UDS_RspAddr_Cortex,1,8,ubData);
    }
    else
    {
    	if(UDS_RspAddr_Manu > 0x7FF)
    	{
    	  (void)Can_sendData(UDS_RspAddr_Manu,1,8,ubData);
    	}
    	else
    	{
    	  (void)Can_sendData(UDS_RspAddr_Manu,0,8,ubData);
    	}
    }
}

//发送1条8字节长度CAN报文
uint8 CAN_vTxObj(uint8 *ubData)
{
	uint8 rst = 1;
	if(CourUdsAddrType == UDS_ADDR_TYPE_CORTEX)
    {
    	rst = Can_sendData(UDS_RspAddr_Cortex,1,8,ubData);
    }
    else
    {
    	if(UDS_RspAddr_Manu > 0x7FF)
    	{
    		rst = Can_sendData(UDS_RspAddr_Manu,1,8,ubData);
    	}
    	else
    	{
    		rst = Can_sendData(UDS_RspAddr_Manu,0,8,ubData);
    	}
    }
	if(rst == 0)
	{
	  canIsUdsTx = 1;
	}
	else
	{
	  canIsUdsTx = 0;
	}
	return rst;
}
//清除UDS发送完成标志，用于判断下一条UDS是否发送完成的前设置。
void CAN_vUdsTxSt_Reset(void)
{
	canIsUdsTx=0;
}
//检查OBJ是否发送完成,0未完成，1完成
uint8 CAN_vUdsTxDone(void)
{
	if(canIsUdsTx)
	{
		return 1;
	}
	else
		return 0;
}



/*********************************************************************************************
*函数名    :
*功能      :接收到数据处理
*输入      :
*返回      :
*备注      :
*日期      :
**********************************************************************************************/
void EAL_CAN_SendConfirm(uint32 canid)
{

}

/*********************************************************************************************
*函数名    :
*功能      :接收到数据处理
*输入      :
*返回      :
*备注      :
*日期      :
**********************************************************************************************/
void EAL_CAN_ReceiveMessage(uint32 canid ,uint8 Length,uint8 *Data)
{
         int i;
		 switch(canid)
		 {
		   case UDS_PhyAddr_Cortex:
		   case UDS_PhyAddr_Manu:
		   {
			   for(i=0;i<Length;i++)
			   {
				   canPhyFIFO_Data[canPhyBuf_pt].Data[i] = Data[i];
			   }
			   canPhyFIFO_Data[canPhyBuf_pt].Length = Length;
			   canPhyFIFO_Data[canPhyBuf_pt].MessageID = canid;
			   canPhyBuf_pt++;
			   if(canPhyBuf_pt>=canRxBufMAX)
					canPhyBuf_pt=0;		 
			 break;
		   }
		   case UDS_FunAddr_Manu:
		   {
			  for(i=0;i<Length;i++)
		      {
				canFuncFIFO_Data[canFuncBuf_pt].Data[i] = Data[i];
		      }
			  canFuncFIFO_Data[canFuncBuf_pt].Length = 8;
			  canFuncFIFO_Data[canFuncBuf_pt].MessageID = UDS_FunAddr_Manu;
			  canFuncBuf_pt++;
			  if(canFuncBuf_pt>=canRxBufMAX)
				canFuncBuf_pt=0;
			 break;
		   }
	
		   default:
			  break;
		 }
}

//监测对应的OBJ是否有新的CAN报文
uint8 CAN_u8NewObjRx(uint8 AddrType)
{
	if(AddrType == UDS_CAN_PHY_ADDR)
	{
		if(canPhyBuf_pt!=canPhyBuf_pt_curr)
			return 1;
		else
			return 0;
	}
	else if(AddrType == UDS_CAN_FUNC_ADDR)
	{
		if(canFuncBuf_pt!=canFuncBuf_pt_curr)
			return 1;
		else
			return 0;
	}
	else
		return 0;
}
//获取对应OBJ的新CAN报文
void CAN_vGetObjRx(uint8 AddrType, stCAN_SWObj *data)
{
	uint8 i;
	if(AddrType == UDS_CAN_PHY_ADDR)
	{
		for(i=0;i<8;i++)
		{
			data->ubData[i]=canPhyFIFO_Data[canPhyBuf_pt_curr].Data[i];
		}
		data->ulID = canPhyFIFO_Data[canPhyBuf_pt_curr].MessageID;
		if(UDS_CAN_PHY_ADDR>0x7FF)
			data->ubMOCfg=0x60|(canPhyFIFO_Data[canPhyBuf_pt_curr].Length&0x0F);
		else
			data->ubMOCfg=0x40|(canPhyFIFO_Data[canPhyBuf_pt_curr].Length&0x0F);

        if(data->ulID == UDS_PhyAddr_Cortex)
        {
			CourUdsAddrType = UDS_ADDR_TYPE_CORTEX;
		}
		else
		{
			CourUdsAddrType = UDS_ADDR_TYPE_MANU;
		}

	}
	else if(AddrType == UDS_CAN_FUNC_ADDR)
	{
		for(i=0;i<8;i++)
		{
			data->ubData[i]=canFuncFIFO_Data[canFuncBuf_pt_curr].Data[i];
		}
		data->ulID=canFuncFIFO_Data[canFuncBuf_pt_curr].MessageID;
		if(UDS_CAN_FUNC_ADDR>0x7FF)
			data->ubMOCfg=0x68;
		else
			data->ubMOCfg=0x48;


        if(data->ulID == UDS_FunAddr_Cortex)
        {
        	CourUdsAddrType = UDS_ADDR_TYPE_CORTEX;
        }
        else
        {
        	CourUdsAddrType = UDS_ADDR_TYPE_MANU;
        }

	}
}
//放在GET函数后，用于释放掉已获取的OBJCAN报文
//若GET后未加此函数，则通过NEW函数还是查询的为原有报文。
void CAN_vReleaseObjRx(uint8 AddrType)
{
	if(AddrType == UDS_CAN_PHY_ADDR)
	{
		canPhyBuf_pt_curr++;
		if(canPhyBuf_pt_curr>=canRxBufMAX)
			canPhyBuf_pt_curr=0;
	}
	else if(AddrType == UDS_CAN_FUNC_ADDR)
	{
		canFuncBuf_pt_curr++;
		if(canFuncBuf_pt_curr>=canRxBufMAX)
			canFuncBuf_pt_curr=0;
	}
}



