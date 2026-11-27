//****************************************************************************
// @Module        MultiCAN Module (CAN)
// @Filename      CAN.h
// @Project       HP_ABS90.dav
//----------------------------------------------------------------------------
// @Controller    Infineon XC2331D-20F66L
//
// @Compiler      Keil
//
// @Codegenerator 1.2
//
// @Description   This file contains all function prototypes and macros for 
//                the CAN module.
//
//----------------------------------------------------------------------------
// @Date          2017-11-14 11:50:08
//
//****************************************************************************

// USER CODE BEGIN (CAN_Header,1)

// USER CODE END



#ifndef _CAN_H_
#define _CAN_H_

//****************************************************************************
// @Project Includes
//****************************************************************************

// USER CODE BEGIN (CAN_Header,2)

// USER CODE END


//****************************************************************************
// @Macros
//****************************************************************************

#define SetListCommand(ValueH, ValueL) CAN_PANCTRH = ValueH; CAN_PANCTRL = ValueL; while(CAN_PANCTRL & CAN_PANCTR_BUSY);
#define NECNTL_BASE (0x200214)
#define NECNTH_BASE (0x200216)


// USER CODE BEGIN (CAN_Header,3)

// USER CODE END


//****************************************************************************
// @Defines
//****************************************************************************

 // Panel Busy Flag
 #define CAN_PANCTR_BUSY       0x0100

 // Message Object Status Register
 #define MOSTAT_RXPND          0x0001
 #define MOSTAT_TXPND          0x0002
 #define MOSTAT_NEWDAT         0x0008
 #define MOSTAT_MSGLST         0x0010
 #define MOSTAT_RST_MNR        0x0019
 #define MOSTAT_RST_NT         0x000A



 // Structure for a single MultiCAN object
 // A total of 32 such object structures exists

 struct stCanObj
 {
   uword  uwMOFCRL;    // Function Control Register Low
   uword  uwMOFCRH;    // Function Control Register High
   uword  uwMOFGPRL;   // FIFO/Gateway Pointer Register Low
   uword  uwMOFGPRH;   // FIFO/Gateway Pointer Register High
   uword  uwMOIPRL;    // Interrupt Pointer Register Low
   uword  uwMOIPRH;    // Interrupt Pointer Register High
   uword  uwMOAMRL;    // Acceptance Mask Register Low
   uword  uwMOAMRH;    // Acceptance Mask Register High
   ubyte  ubData[8];   // Message Data 0..7
   uword  uwMOARL;     // Arbitration Register Low
   uword  uwMOARH;     // Arbitration Register High
   uword  uwMOCTRL;    // Control Register Low
   uword  uwMOCTRH;    // Control Register High
 };

 #define CAN_HWOBJ ((struct stCanObj volatile far*) 0x201000)

// USER CODE BEGIN (CAN_Header,4)

// USER CODE END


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
 //

 typedef struct
 {
     ubyte ubMOCfg;    // message object configuration
     ulong ulID;       // standard (11-bit)/extended (29-bit) identifier
     ulong ulMask;     // standard (11-bit)/extended (29-bit) mask
     ubyte ubData[8];  // 8-bit data bytes
     uword uwCounter;  // frame counter(MOIPRnH[15-0])
 }stCAN_SWObj;


// USER CODE BEGIN (CAN_Header,5)

// USER CODE END


//****************************************************************************
// @Imported Global Variables
//****************************************************************************

// USER CODE BEGIN (CAN_Header,6)

// USER CODE END


//****************************************************************************
// @Global Variables
//****************************************************************************

// USER CODE BEGIN (CAN_Header,7)

// USER CODE END


//****************************************************************************
// @Prototypes Of Global Functions
//****************************************************************************

//#define 	UDS_PhyAddr_Cortex 		0x18DA33F1//0x710;			/*物理地址*/
//#define 	UDS_FunAddr_Cortex 	    0x18DB33F1//0x7DF;			/*功能地址*/
//#define 	UDS_RspAddr_Cortex 		0x98DAF133//0x790;			/*发送地址*/
#define 	UDS_PhyAddr_Cortex 		0x18DA33F1//0x18DA33F1//0x8AA33F1;			/*物理地址*/
#define 	UDS_FunAddr_Cortex 	    0x18DB33F1//0x18DB33F1//0x8AB33F1;			/*功能地址*/
#define 	UDS_RspAddr_Cortex 		0x18DAF133//0x98DAF133//0x8AAF133;			/*发送地址*/

#define 	UDS_PhyAddr_Manu 		0x18DADEF9 //0x702			/*物理地址*/
#define 	UDS_FunAddr_Manu 	    0x18DBFFF9 //0x7DF			/*功能地址*/
#define 	UDS_RspAddr_Manu 		0x18DAF9DE //0x712			/*发送地址*/



#define CanID_Receive_Frame_1				UDS_PhyAddr_Cortex
#define CanID_Receive_Frame_2				UDS_FunAddr_Cortex
#define CanID_Receive_Frame_3				UDS_PhyAddr_Manu
#define CanID_Receive_Frame_4				UDS_FunAddr_Manu
#define CanID_Receive_Frame_5				0		
#define CanID_Receive_Frame_6				0		
#define CanID_Receive_Frame_7				0		
#define CanID_Receive_Frame_8				0
#define CanID_Receive_Frame_9				0
#define CanID_Receive_Frame_10				0
#define CanID_Receive_Frame_11				0
#define CanID_Receive_Frame_12				0
#define CanID_Receive_Frame_13				0
#define CanID_Receive_Frame_14				0
#define CanID_Receive_Frame_15				0
#define CanID_Receive_Frame_16				0

void CanBaud_Change(void);

void CAN_vInit(void);
void CAN_vInit(void);
void CAN_vGetMsgObj(ubyte ubObjNr, stCAN_SWObj *pstObj);
void CAN_vTransmit(ubyte ubObjNr);
void CAN_vConfigMsgObj(ubyte ubObjNr, stCAN_SWObj *pstObj);
void CAN_vLoadData(ubyte ubObjNr, ubyte *ubpubData);

u8  Can_sendData(u32 CanId,u8 Fmode,u8 len,u8 *buf);

ubyte CAN_ubWriteFIFO(ubyte ubObjNr, stCAN_SWObj *pstObj);
ubyte CAN_ubReadFIFO(ubyte ubObjNr, stCAN_SWObj *pstObj);



// USER CODE BEGIN (CAN_Header,8)

// USER CODE END

//****************************************************************************
// @Macro         CAN_ubRequestMsgObj(ObjNr) 
//
//----------------------------------------------------------------------------
// @Description   If a TRANSMIT OBJECT is to be reconfigured it must first be 
//                accessed. The access to the transmit object is exclusive. 
//                This function checks whether the choosen message object is 
//                still executing a transmit request, or if the object can be 
//                accessed exclusively.
//                After the message object is reserved, it can be 
//                reconfigured by using the function CAN_vConfigMsgObj or 
//                CAN_vLoadData.
//                Both functions enable access to the object for the CAN 
//                controller. 
//                By calling the function CAN_vTransmit transfering of data 
//                is started.
//
//----------------------------------------------------------------------------
// @Returnvalue   0 message object is busy (a transfer is active), else 1
//
//----------------------------------------------------------------------------
// @Parameters    ObjNr: 
//                Number of the message object (0-63)
//
//----------------------------------------------------------------------------
// @Date          2012-1-18
//
//****************************************************************************

#define CAN_ubRequestMsgObj(ObjNr) (((CAN_HWOBJ[ObjNr].uwMOCTRL & 0x0100) == 0x0000) \
   ? CAN_HWOBJ[ObjNr].uwMOCTRL = 0x0020, 1 : 0)



//****************************************************************************
// @Macro         CAN_ubNewData(ObjNr) 
//
//----------------------------------------------------------------------------
// @Description   This function checks whether the selected RECEIVE OBJECT 
//                has received a new message. If so the function returns the 
//                value '1'.
//
//----------------------------------------------------------------------------
// @Returnvalue   1 the message object has received a new message, else 0
//
//----------------------------------------------------------------------------
// @Parameters    ObjNr: 
//                Number of the message object (0-63)
//
//----------------------------------------------------------------------------
// @Date          2012-1-18
//
//****************************************************************************

#define CAN_ubNewData(ObjNr) (((CAN_HWOBJ[ObjNr].uwMOCTRL & 0x0008) == 0x0008) \
   ? 1 : 0)


//****************************************************************************
// @Macro         CAN_ubDelMsgObj(ObjNr) 
//
//----------------------------------------------------------------------------
// @Description   This function marks the selected message object as not 
//                valid. This means that this object cannot be sent or 
//                receive data. If the selected object is busy (meaning the 
//                object is transmitting a message or has received a new 
//                message) this function returns the value "0" and the object 
//                is not deleted.
//
//----------------------------------------------------------------------------
// @Returnvalue   1 the message object was deleted, else 0
//
//----------------------------------------------------------------------------
// @Parameters    ObjNr: 
//                Number of the message object (0-63)
//
//----------------------------------------------------------------------------
// @Date          2012-1-18
//
//****************************************************************************

#define CAN_ubDelMsgObj(ObjNr) (((CAN_HWOBJ[ObjNr].uwMOCTRL & 0x0108) == 0) \
   ?  CAN_HWOBJ[ObjNr].uwMOCTRL = 0x0020,1 : 0)


//****************************************************************************
// @Macro         CAN_ubMsgLost(ObjNr) 
//
//----------------------------------------------------------------------------
// @Description   If a RECEIVE OBJECT receives new data before the old object 
//                has been read, the old object is lost. The CAN controller 
//                indicates this by setting the message lost bit (MSGLST). 
//                This function returns the status of this bit. 
//                
//                Note:
//                This function resets the message lost bit (MSGLST).
//
//----------------------------------------------------------------------------
// @Returnvalue   1 the message object has lost a message, else 0
//
//----------------------------------------------------------------------------
// @Parameters    ObjNr: 
//                Number of the message object (0-63)
//
//----------------------------------------------------------------------------
// @Date          2012-1-18
//
//****************************************************************************

#define CAN_ubMsgLost(ObjNr) (((CAN_HWOBJ[ObjNr].uwMOCTRL & 0x0010)==0x0010)\
   ? CAN_HWOBJ[ObjNr].uwMOCTRL = 0x0010,1:0)

//****************************************************************************
// @Macro         CAN_vReleaseObj(ObjNr) 
//
//----------------------------------------------------------------------------
// @Description   This function resets the NEWDAT flag of the selected 
//                RECEIVE OBJECT, so that the CAN controller have access to 
//                it. This function must be called if the function 
//                CAN_ubNewData detects, that new data are present in the 
//                message object and the actual data have been read by 
//                calling the function CAN_vGetMsgObj. 
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    ObjNr: 
//                Number of the message object (0-63)
//
//----------------------------------------------------------------------------
// @Date          2012-1-18
//
//****************************************************************************

#define CAN_vReleaseObj(ObjNr) CAN_HWOBJ[ObjNr].uwMOCTRL = 0x0008;


//****************************************************************************
// @Macro         CAN_vSetMSGVAL(ObjNr) 
//
//----------------------------------------------------------------------------
// @Description   This function sets the MSGVAL flag of the selected object. 
//                This is only necessary if the single data transfer mode 
//                (SDT) for the selected object is enabled. If SDT is set to 
//                '1', the CAN controller automatically resets bit MSGVAL 
//                after receiving or tranmission of a frame.
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    ObjNr: 
//                Number of the message object (0-63)
//
//----------------------------------------------------------------------------
// @Date          2012-1-18
//
//****************************************************************************

#define CAN_vSetMSGVAL(ObjNr) CAN_HWOBJ[ObjNr].uwMOCTRH |= 0x0020;


//****************************************************************************
// @Macro         CAN_ubGetRxErrorCounter(NodeNr) 
//
//----------------------------------------------------------------------------
// @Description   This macro returns the current value of the receive error 
//                counter of the selected node. 
//
//----------------------------------------------------------------------------
// @Returnvalue   Value of the receive error counter
//
//----------------------------------------------------------------------------
// @Parameters    NodeNr: 
//                Number of the node (0-2)
//
//----------------------------------------------------------------------------
// @Date          2012-1-18
//
//****************************************************************************

#define CAN_ubGetRxErrorCounter(NodeNr) (ubyte)(*(NECNTL_BASE + (NodeNr*0x100)) & 0x00FF)


//****************************************************************************
// @Macro         CAN_ubGetTxErrorCounter(NodeNr) 
//
//----------------------------------------------------------------------------
// @Description   This macro returns the current value of the transmit error 
//                counter of the selected node. 
//
//----------------------------------------------------------------------------
// @Returnvalue   Value of the transmit error counter
//
//----------------------------------------------------------------------------
// @Parameters    NodeNr: 
//                Number of the node (0-2)
//
//----------------------------------------------------------------------------
// @Date          2012-1-18
//
//****************************************************************************

#define CAN_ubGetTxErrorCounter(NodeNr)(ubyte)(*(NECNTL_BASE + (NodeNr*0x100)) >> 8)

#define CAN_ubGetTxError_LEC(NodeNr)(ubyte)(*(LEC_BASE + (NodeNr*0x100)) & 0x07)

//****************************************************************************
// @Macro         CAN_ubGetErrorTransferDirection(NodeNr) 
//
//----------------------------------------------------------------------------
// @Description   This macro returns the current value of the Last Error 
//                Transfer Direction flag. 0 indicates that the last error 
//                occurred while the selected CAN node was receiving a 
//                message. The receive error counter has been incremented. 1 
//                indicates that the last error occurred while the selected 
//                CAN node was transmitting a message. The transmit error 
//                counter has been incremented. 
//
//----------------------------------------------------------------------------
// @Returnvalue   0 receive error, else transmit error
//
//----------------------------------------------------------------------------
// @Parameters    NodeNr: 
//                Number of the node (0-2)
//
//----------------------------------------------------------------------------
// @Date          2012-1-18
//
//****************************************************************************

#define CAN_ubGetErrorTransferDirection(NodeNr)((*(NECNTH_BASE + NodeNr*0x100) & 0x100) ? 1:0)


//****************************************************************************
// @Macro         CAN_ubGetErrorIncrement(NodeNr) 
//
//----------------------------------------------------------------------------
// @Description   This macro returns the current value of the Last Error 
//                Increment flag. If the Bit Stream Processor itself detects 
//                an error while a transmit operation is running, the 
//                Transmit Error Counter is incremented by 8. An increment of 
//                1 is used, when the error condition was reported by an 
//                external CAN node via an error frame generation. 
//
//----------------------------------------------------------------------------
// @Returnvalue   0 counter is incrementd by 1, counter is incremented by 8
//
//----------------------------------------------------------------------------
// @Parameters    NodeNr: 
//                Number of the node (0-2)
//
//----------------------------------------------------------------------------
// @Date          2012-1-18
//
//****************************************************************************

#define CAN_ubGetErrorIncrement(NodeNr)((*(NECNTH_BASE + NodeNr*0x100) & 0x200) ? 1:0)


//****************************************************************************
// @Interrupt Vectors
//****************************************************************************

#define CAN_SRN0INT    0x40
#define CAN_SRN1INT    0x41
#define CAN_SRN2INT    0x42

// USER CODE BEGIN (CAN_Header,9)

// USER CODE END
void CAN_SENT_Diag(void);
void CAN_SENT_Power(ubyte chid);
void CAN_SENT_CJ(void);

void CAN_RE_Power(u8 msg_no);
void CAN_RE_CJ(u8 msg_no);


//****************************************************************************
// @Interrupt Vectors
//****************************************************************************


// USER CODE BEGIN (CAN_Header,9)

// USER CODE END


#endif  // ifndef _CAN_H_
