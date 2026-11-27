#ifndef _HD_CAN_BASE_H
#define _HD_CAN_BASE_H
#include "MAIN.h"



//****************************************************************************
// @Typedefs
//****************************************************************************
 ///  -------------------------------------------------------------------------
 ///  @Definition of a structure for the CAN data
 ///  -------------------------------------------------------------------------
 // The following data type serves as a software message object. Each access to
 // a hardware message object has to be made by forward a pointer to a software
 // message object (MCAN_SWObj). The data type has the following fields:
 //
 // ubMOCfg:
 // this byte contains the 'Data Lenght Code(DLC)', 
 // 'Identifier Extension bit(IDE) - if 0 standard frame, else 1 extended frame', 
 // 'Message Direction(DIR) - if 0 receive Object, else 1 transmit Object'
 // 'Acceptance Mask bit(MIDE) - if 0 receives both, else 1 receives matching IDE'
 //
 //
 //         7     6     5     4     3     2     1     0
 //      |-----------------------------------------------|
 //      |     | MIDE |IDE | DIR |          DLC          |
 //      |-----------------------------------------------|
 //
 // ulID:
 // this field is four bytes long and contains either the 11-bit identifier
 // or the 29-bit identifier
 //
 // ulMask:
 // this field is four bytes long and contains either the 11-bit mask
 // or the 29-bit mask
 //
 // ubData[8]:
 // 8 bytes containing the data of a frame
 //
 // uwCounter:
 // this field is two bytes long and contains the counter value



typedef struct {
	uint32 MessageID;
	uint8  Length;
	uint8  Data[8];
}CanMsgInf;


#define 	UDS_CAN_PHY_ADDR 		0			/*物理地址*/
#define 	UDS_CAN_FUNC_ADDR 	    1			/*功能地址*/

#define 	UDS_ADDR_TYPE_CORTEX 	0			/*物理地址*/
#define 	UDS_ADDR_TYPE_MANU 	    1			/*功能地址*/


void CAN_vTx78(void);
uint8 CAN_vTxObj(uint8 *ubData);
void CAN_vUdsTxSt_Reset(void);
uint8 CAN_vUdsTxDone(void);
void EAL_CAN_ReceiveMessage(uint32 canid ,uint8 Length,uint8 *Data);
uint8 CAN_u8NewObjRx(uint8 AddrType);
void CAN_vGetObjRx(uint8 AddrType, stCAN_SWObj *data);
void CAN_vReleaseObjRx(uint8 AddrType);

uint8 Get_BootProtocolType(void);
void Set_BootProtocolType(void);
#endif
