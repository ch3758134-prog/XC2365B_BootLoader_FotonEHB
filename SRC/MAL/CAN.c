	//****************************************************************************
// @Module        MultiCAN Module (CAN)
// @Filename      CAN.c
// @Project       HP_ABS90.dav
//----------------------------------------------------------------------------
// @Controller    Infineon XC2331D-20F66L
//
// @Compiler      Keil
//
// @Codegenerator 1.2
//
// @Description   This file contains functions that use the CAN module.
//
//----------------------------------------------------------------------------
// @Date          2017-11-14 11:50:08
//
//****************************************************************************



// USER CODE BEGIN (CAN_General,1)

// USER CODE END



//****************************************************************************
// @Project Includes
//****************************************************************************

#include "MAIN.h"
#include "Can_Inf.h"


// USER CODE BEGIN (CAN_General,7)

// USER CODE END
static ubyte ubFIFOWritePtr[2];
static ubyte ubFIFOReadPtr[2];

u8 CansendSucFlag = 1;
#if _Can_Baud_Self
unsigned char Can0BaudMatchSuccFlag = 0;
unsigned char Can0BaudChangeIngFlag = 0;
#endif
//****************************************************************************
// @Function      void CAN_vInit(void) 
//
//----------------------------------------------------------------------------
// @Description   This is the initialization function of the CAN function 
//                library. It is assumed that the SFRs used by this library 
//                are in reset state. 
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2017-11-14
//
//****************************************************************************

// USER CODE BEGIN (Init,1)

// USER CODE END

void CAN_vInit(void)
{
	ushort i;
	u16 Mark_Id = 0;

  volatile unsigned int uwTemp;

  // USER CODE BEGIN (Init,2)
#if _Can_Baud_Self
	Can0BaudMatchSuccFlag = 0;
	Can0BaudChangeIngFlag = 0;
#endif
  // USER CODE END

  ///  -----------------------------------------------------------------------
  ///  Configuration of Kernel State Configuration Register:
  ///  -----------------------------------------------------------------------
  ///  - Enable the CAN module(MODEN)
  ///  - Enable Bit Protection for MODEN

    MCAN_KSCCFG  =  0x0003;      // load Kernel State Configuration Register

    uwTemp       =  MCAN_KSCCFG; // dummy read to avoid pipeline effects

    ///  -----------------------------------------------------------------------
    ///  Configuration of the Module Clock:
    ///  -----------------------------------------------------------------------
    ///  - the CAN module clock = 40.00 MHz
    ///  - Fractional divider mode selected

    CAN_FDRL     =  0x8200;      // load Fractional Divider Register

      uwTemp       =  CAN_FDRL;    // dummy read to avoid pipeline effects

  ///  -----------------------------------------------------------------------
  ///  Panel Control
  ///  -----------------------------------------------------------------------
  ///  - wait until Panel has finished the initialisation

    while(CAN_PANCTRL & CAN_PANCTR_BUSY){ // wait until Panel has finished 
                                          // the initialisation
      }                         

  ///  -----------------------------------------------------------------------
  ///  Configuration of CAN Node 0:
  ///  -----------------------------------------------------------------------

  ///  General Configuration of the Node 0:
  ///  - set INIT and CCE
#if _Can_Baud_Self
    CAN_NCR0     =  0x00C3;      // load NODE 0 control register[15-0]
    							//打开解析模式，监听数据但不发送错误
#else
    CAN_NCR0     =  0x0041;
#endif
    ///  -----------------------------------------------------------------------
     ///  Configuration of CAN Node 1:
     ///  -----------------------------------------------------------------------

     ///  General Configuration of the Node 1:
     ///  - set INIT and CCE

       //CAN_NCR1     =  0x0041;      // load NODE 1 control register[15-0]

     ///  - load NODE 1 interrupt pointer register

       CAN_NIPR0    =  0x0000;      // load NIPR1_LECINP, ALINP, CFCINP and TRINP

  ///  Configuration of the used CAN Port Pins:
  ///  - Loop-back mode is disabled
  ///  - P2.0 is used for CAN0 Receive input(RXDC0C)
  ///  - P2.1 is used for CAN0 Transmit output(TXDC0C)

  P2_IOCR01 = 0x0090;    //set direction register
    CAN_NPCR0    =  0x0002;      // load node0 port control register


  ///  Configuration of the Node 0 Baud Rate:
  ///  - required baud rate = 500.000 kbaud
  ///  - real baud rate     = 500.000 kbaud
  ///  - sample point       = 80.00 %
  ///  - there are 7 time quanta before sample point
  ///  - there are 2 time quanta after sample point
  ///  - the (re)synchronization jump width is 2 time quanta

#if(_CAN_Baud_Select == _CAN_250K_)
		CAN_NBTR0L	 =	0x164F; 	 // load NBTR0_DIV8, TSEG2, TSEG1, SJW and BRP
#elif(_CAN_Baud_Select == _CAN_500K_)		//500K 80%
		CAN_NBTR0L	 =	0x1647; 	 // load NBTR0_DIV8, TSEG2, TSEG1, SJW and BRP
#else
		CAN_NBTR0L	 =	0x1647; 	 // load NBTR0_DIV8, TSEG2, TSEG1, SJW and BRP
#endif


     ///  Configuration of the Node 1 Error Counter:
     ///  - the error warning threshold value (warning level) is 96

       CAN_NECNT0H = 0x0060;        // load NECNT1_EWRNLVL register
       CAN_NECNT0L = 0x0000;

     ///  Configuration of the Frame Counter:
     ///  - Frame Counter Mode: the counter is incremented upon the reception
     ///    and transmission of frames
     ///  - frame counter: 0x0000

       CAN_NFCR0H = 0x0000;         // load NFCR1_CFCOV, CFCIE, CFMOD, CFSEL
       CAN_NFCR0L = 0x0000;         // load NFCR1_CFC

  ///  -----------------------------------------------------------------------
  ///  Configuration of the CAN Message Object List Structure:
  ///  -----------------------------------------------------------------------

  ///  Allocate MOs for list 2:
		SetListCommand(0x0100,0x0002);	// MO0 for list 2 (Node 1)
	
		SetListCommand(0x0101,0x0002);	// MO1 for list 2 (Node 1)
	
		SetListCommand(0x0102,0x0002);	// MO2 for list 2 (Node 1)
	
		SetListCommand(0x0103,0x0002);	// MO3 for list 2 (Node 1)
	
		SetListCommand(0x0104,0x0002);	// MO4 for list 2 (Node 1)
	
		SetListCommand(0x0105,0x0002);	// MO5 for list 2 (Node 1)
	
		SetListCommand(0x0106,0x0002);	// MO6 for list 2 (Node 1)
	
		SetListCommand(0x0107,0x0002);	// MO7 for list 2 (Node 1)
	
		SetListCommand(0x0108,0x0002);	// MO8 for list 2 (Node 1)
	
		SetListCommand(0x0109,0x0002);	// MO9 for list 2 (Node 1)
	
		SetListCommand(0x010A,0x0002);	// MO10 for list 2 (Node 1)
	
		SetListCommand(0x010B,0x0002);	// MO11 for list 2 (Node 1)
	
		SetListCommand(0x010C,0x0002);	// MO12 for list 2 (Node 1)
	
		SetListCommand(0x010D,0x0002);	// MO13 for list 2 (Node 1)
	
		SetListCommand(0x010E,0x0002);	// MO14 for list 2 (Node 1)
	
		SetListCommand(0x010F,0x0002);	// MO15 for list 2 (Node 1)
	
		SetListCommand(0x0110,0x0002);	// MO16 for list 2 (Node 1)
	
		SetListCommand(0x0111,0x0002);	// MO17 for list 2 (Node 1)
	
		SetListCommand(0x0112,0x0002);	// MO18 for list 2 (Node 1)
	
		SetListCommand(0x0113,0x0002);	// MO19 for list 2 (Node 1)
	
		SetListCommand(0x0114,0x0002);	// MO20 for list 2 (Node 1)
	
		SetListCommand(0x0115,0x0002);	// MO21 for list 2 (Node 1)
	
		SetListCommand(0x0116,0x0002);	// MO22 for list 2 (Node 1)
	
		SetListCommand(0x0117,0x0002);	// MO23 for list 2 (Node 1)
	
		SetListCommand(0x0118,0x0002);	// MO24 for list 2 (Node 1)
	
		SetListCommand(0x0119,0x0002);	// MO25 for list 2 (Node 1)
	
		SetListCommand(0x011A,0x0002);	// MO26 for list 2 (Node 1)
	
		SetListCommand(0x011B,0x0002);	// MO27 for list 2 (Node 1)
	
		SetListCommand(0x011C,0x0002);	// MO28 for list 2 (Node 1)
	
		SetListCommand(0x011D,0x0002);	// MO29 for list 2 (Node 1)
	
		SetListCommand(0x011E,0x0002);	// MO30 for list 2 (Node 1)
	
		SetListCommand(0x011F,0x0002);	// MO31 for list 2 (Node 1)
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of the CAN Message Objects 0 - 31:
	  ///  -----------------------------------------------------------------------
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 0:
	  ///  MO 0 is named as : Message Object 0
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 0 :
	  ///  - message object 0 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR0H = 0x00A0;		 // load MO0 control register high
		CAN_MOCTR0L = 0x0000;		 // load MO0 control register low
	
	  ///  Configuration of Message Object 0 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_1<=0x7FF)
		CAN_MOAR0H = (0x4000 | (CanID_Receive_Frame_1<<2)); 	  // load MO0 arbitration register high
		CAN_MOAR0L = 0x0000;		  // load MO0 arbitration register low
#else
		CAN_MOAR0H = (0x6000 | (CanID_Receive_Frame_1>>16));
		CAN_MOAR0L = (uword)CanID_Receive_Frame_1;
#endif
	
	  ///  Configuration of Message Object 0 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR0H = 0x3FFF;		 // load MO0 acceptance mask register high
		CAN_MOAMR0L = 0xFFFF;		 // load MO0 acceptance mask register low
	
	  ///  Configuration of Message Object 0 interrupt pointer:
	  ///  - use message pending register 0 bit position 0
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR0H = 0x0000;		 // load MO0 interrupt pointer register high
		CAN_MOIPR0L = 0x0000;		 // load MO0 interrupt pointer register low
	
	  ///  Configuration of Message Object 0 FIFO/Gateway pointer:
	
		CAN_MOFGPR0H = 0x0000;		 // load MO0 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR0L = 0x0000;		 // load MO0 FIFO/gateway pointer register low
	
	
	  ///  Configuration of Message Object 0 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR0H = 0x0801;		 // load MO0 function control register high
		CAN_MOFCR0L = 0x0000;		 // load MO0 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 1:
	  ///  MO 1 is named as : Message Object 1
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 1 :
	  ///  - message object 1 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR1H = 0x00A0;		 // load MO1 control register high
		CAN_MOCTR1L = 0x0000;		 // load MO1 control register low
	
	  ///  Configuration of Message Object 1 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_2<=0x7FF)
		CAN_MOAR1H = (0x4000 | (CanID_Receive_Frame_2<<2)); 		 // load MO1 arbitration register high
		CAN_MOAR1L = 0x0000;		 // load MO1 arbitration register low
#else
		CAN_MOAR1H = (0x6000 | (CanID_Receive_Frame_2>>16));
		CAN_MOAR1L = (uword)CanID_Receive_Frame_2;
#endif
	
	  ///  Configuration of Message Object 1 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR1H = 0x3FFF;		 // load MO1 acceptance mask register high
		CAN_MOAMR1L = 0xFFFF;		 // load MO1 acceptance mask register low
	
	  ///  Configuration of Message Object 1 interrupt pointer:
	  ///  - use message pending register 0 bit position 1
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR1H = 0x0000;		 // load MO1 interrupt pointer register high
		CAN_MOIPR1L = 0x0100;		 // load MO1 interrupt pointer register low
	
	  ///  Configuration of Message Object 1 FIFO/Gateway pointer:
	
		CAN_MOFGPR1H = 0x0000;		 // load MO1 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR1L = 0x0000;		 // load MO1 FIFO/gateway pointer register low
	
	
	  ///  Configuration of Message Object 1 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR1H = 0x0801;		 // load MO1 function control register high
		CAN_MOFCR1L = 0x0000;		 // load MO1 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 2:
	  ///  MO 2 is named as : Message Object 2
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 2 :
	  ///  - message object 2 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR2H = 0x00A0;		 // load MO2 control register high
		CAN_MOCTR2L = 0x0000;		 // load MO2 control register low
	
	  ///  Configuration of Message Object 2 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_3<=0x7FF)
		CAN_MOAR2H = (0x4000 | (CanID_Receive_Frame_3<<2)); 	  // load MO2 arbitration register high
		CAN_MOAR2L = 0x0000;		  // load MO2 arbitration register low
#else
		CAN_MOAR2H = (0x6000 | (CanID_Receive_Frame_3>>16));
		CAN_MOAR2L = (uword)CanID_Receive_Frame_3;
#endif
	
	  ///  Configuration of Message Object 2 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR2H = 0x3FFF;		 // load MO2 acceptance mask register high
		CAN_MOAMR2L = 0xFFFF;		 // load MO2 acceptance mask register low
	
	  ///  Configuration of Message Object 2 interrupt pointer:
	  ///  - use message pending register 0 bit position 2
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR2H = 0x0000;		 // load MO2 interrupt pointer register high
		CAN_MOIPR2L = 0x0200;		 // load MO2 interrupt pointer register low
	
	  ///  Configuration of Message Object 2 FIFO/Gateway pointer:
	
		CAN_MOFGPR2H = 0x0000;		 // load MO2 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR2L = 0x0000;		 // load MO2 FIFO/gateway pointer register low
	
	
	  ///  Configuration of Message Object 2 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR2H = 0x0801;		 // load MO2 function control register high
		CAN_MOFCR2L = 0x0000;		 // load MO2 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 3:
	  ///  MO 3 is named as : Message Object 3
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 3 :
	  ///  - message object 3 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR3H = 0x00A0;		 // load MO3 control register high
		CAN_MOCTR3L = 0x0000;		 // load MO3 control register low
	
	  ///  Configuration of Message Object 3 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_4<=0x7FF)
		CAN_MOAR3H = (0x4000 | (CanID_Receive_Frame_4<<2)); 	  // load MO3 arbitration register high
		CAN_MOAR3L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR3H = (0x6000 | (CanID_Receive_Frame_4>>16));
		CAN_MOAR3L = (uword)CanID_Receive_Frame_4;
#endif
	
	  ///  Configuration of Message Object 3 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR3H = 0x3FFF;		 // load MO3 acceptance mask register high
		CAN_MOAMR3L = 0xFFFF;		 // load MO3 acceptance mask register low
	
	  ///  Configuration of Message Object 3 interrupt pointer:
	  ///  - use message pending register 0 bit position 3
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR3H = 0x0000;		 // load MO3 interrupt pointer register high
		CAN_MOIPR3L = 0x0300;		 // load MO3 interrupt pointer register low
	
	  ///  Configuration of Message Object 3 FIFO/Gateway pointer:
	
		CAN_MOFGPR3H = 0x0000;		 // load MO3 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR3L = 0x0000;		 // load MO3 FIFO/gateway pointer register low
	
	
	  ///  Configuration of Message Object 3 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR3H = 0x0801;		 // load MO3 function control register high
		CAN_MOFCR3L = 0x0000;		 // load MO3 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 4:
	  ///  MO 4 is named as : Message Object 4
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 4 :
	  ///  - message object 4 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR4H = 0x00A0;		 // load MO4 control register high
		CAN_MOCTR4L = 0x0000;		 // load MO4 control register low
	
	  ///  Configuration of Message Object 4 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_5<=0x7FF)
		CAN_MOAR4H = (0x4000 | (CanID_Receive_Frame_5<<2)); 	  // load MO3 arbitration register high
		CAN_MOAR4L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR4H = (0x6000 | (CanID_Receive_Frame_5>>16));
		CAN_MOAR4L = (uword)CanID_Receive_Frame_5;
#endif
	
	  ///  Configuration of Message Object 4 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR4H = 0x3FFF;		 // load MO4 acceptance mask register high
		CAN_MOAMR4L = 0xFFFF;		 // load MO4 acceptance mask register low
	
	  ///  Configuration of Message Object 4 interrupt pointer:
	  ///  - use message pending register 0 bit position 4
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR4H = 0x0000;		 // load MO4 interrupt pointer register high
		CAN_MOIPR4L = 0x0400;		 // load MO4 interrupt pointer register low
	
	  ///  Configuration of Message Object 4 FIFO/Gateway pointer:
	
		CAN_MOFGPR4H = 0x0000;		 // load MO4 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR4L = 0x0000;		 // load MO4 FIFO/gateway pointer register low
	
	
	  ///  Configuration of Message Object 4 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR4H = 0x0801;		 // load MO4 function control register high
		CAN_MOFCR4L = 0x0000;		 // load MO4 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 5:
	  ///  MO 5 is named as : Message Object 5
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 5 :
	  ///  - message object 5 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR5H = 0x00A0;		 // load MO5 control register high
		CAN_MOCTR5L = 0x0000;		 // load MO5 control register low
	
	  ///  Configuration of Message Object 5 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_6<=0x7FF)
		CAN_MOAR5H = (0x4000 | (CanID_Receive_Frame_6<<2)); 	  // load MO3 arbitration register high
		CAN_MOAR5L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR5H = (0x6000 | (CanID_Receive_Frame_6>>16));
		CAN_MOAR5L = (uword)CanID_Receive_Frame_6;
#endif
	
	  ///  Configuration of Message Object 5 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR5H = 0x3FFF;		 // load MO5 acceptance mask register high
		CAN_MOAMR5L = 0xFFFF;		 // load MO5 acceptance mask register low
	
	  ///  Configuration of Message Object 5 interrupt pointer:
	  ///  - use message pending register 0 bit position 5
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR5H = 0x0000;		 // load MO5 interrupt pointer register high
		CAN_MOIPR5L = 0x0500;		 // load MO5 interrupt pointer register low
	
	  ///  Configuration of Message Object 5 FIFO/Gateway pointer:
	
		CAN_MOFGPR5H = 0x0000;		 // load MO5 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR5L = 0x0000;		 // load MO5 FIFO/gateway pointer register low
	
	
	  ///  Configuration of Message Object 5 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR5H = 0x0801;		 // load MO5 function control register high
		CAN_MOFCR5L = 0x0000;		 // load MO5 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 6:
	  ///  MO 6 is named as : Message Object 6
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 6 :
	  ///  - message object 6 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR6H = 0x00A0;		 // load MO6 control register high
		CAN_MOCTR6L = 0x0000;		 // load MO6 control register low
	
	  ///  Configuration of Message Object 6 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_7<=0x7FF)
		CAN_MOAR6H = (0x4000 | (CanID_Receive_Frame_7<<2)); 	  // load MO3 arbitration register high
		CAN_MOAR6L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR6H = (0x6000 | (CanID_Receive_Frame_7>>16));
		CAN_MOAR6L = (uword)CanID_Receive_Frame_7;
#endif
	
	  ///  Configuration of Message Object 6 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR6H = 0x3FFF;		 // load MO6 acceptance mask register high
		CAN_MOAMR6L = 0xFFFF;		 // load MO6 acceptance mask register low
	
	  ///  Configuration of Message Object 6 interrupt pointer:
	  ///  - use message pending register 0 bit position 6
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR6H = 0x0000;		 // load MO6 interrupt pointer register high
		CAN_MOIPR6L = 0x0600;		 // load MO6 interrupt pointer register low
	
	  ///  Configuration of Message Object 6 FIFO/Gateway pointer:
	
		CAN_MOFGPR6H = 0x0000;		 // load MO6 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR6L = 0x0000;		 // load MO6 FIFO/gateway pointer register low
	
	
	  ///  Configuration of Message Object 6 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR6H = 0x0801;		 // load MO6 function control register high
		CAN_MOFCR6L = 0x0000;		 // load MO6 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 7:
	  ///  MO 7 is named as : Message Object 7
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 7 :
	  ///  - message object 7 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR7H = 0x00A0;		 // load MO7 control register high
		CAN_MOCTR7L = 0x0000;		 // load MO7 control register low
	
	  ///  Configuration of Message Object 7 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_8<=0x7FF)
		CAN_MOAR7H = (0x4000 | (CanID_Receive_Frame_8<<2)); 	  // load MO3 arbitration register high
		CAN_MOAR7L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR7H = (0x6000 | (CanID_Receive_Frame_8>>16));
		CAN_MOAR7L = (uword)CanID_Receive_Frame_8;
#endif
	
	  ///  Configuration of Message Object 7 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR7H = 0x3FFF;		 // load MO7 acceptance mask register high
		CAN_MOAMR7L = 0xFFFF;		 // load MO7 acceptance mask register low
	
	  ///  Configuration of Message Object 7 interrupt pointer:
	  ///  - use message pending register 0 bit position 7
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR7H = 0x0000;		 // load MO7 interrupt pointer register high
		CAN_MOIPR7L = 0x0700;		 // load MO7 interrupt pointer register low
	
	  ///  Configuration of Message Object 7 FIFO/Gateway pointer:
	
		CAN_MOFGPR7H = 0x0000;		 // load MO7 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR7L = 0x0000;		 // load MO7 FIFO/gateway pointer register low
	
	
	  ///  Configuration of Message Object 7 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR7H = 0x0801;		 // load MO7 function control register high
		CAN_MOFCR7L = 0x0000;		 // load MO7 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 8:
	  ///  MO 8 is named as : Message Object 8
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 8 :
	  ///  - message object 8 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR8H = 0x00A0;		 // load MO8 control register high
		CAN_MOCTR8L = 0x0000;		 // load MO8 control register low
	
	  ///  Configuration of Message Object 8 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_9<=0x7FF)
		CAN_MOAR8H = (0x4000 | (CanID_Receive_Frame_9<<2)); 	  // load MO3 arbitration register high
		CAN_MOAR8L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR8H = (0x6000 | (CanID_Receive_Frame_9>>16));
		CAN_MOAR8L = (uword)CanID_Receive_Frame_9;
#endif
	
	  ///  Configuration of Message Object 8 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR8H = 0x3FFF;		 // load MO8 acceptance mask register high
		CAN_MOAMR8L = 0xFFFF;		 // load MO8 acceptance mask register low
	
	  ///  Configuration of Message Object 8 interrupt pointer:
	  ///  - use message pending register 0 bit position 8
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR8H = 0x0000;		 // load MO8 interrupt pointer register high
		CAN_MOIPR8L = 0x0800;		 // load MO8 interrupt pointer register low
	
	  ///  Configuration of Message Object 8 FIFO/Gateway pointer:
	
		CAN_MOFGPR8H = 0x0000;		 // load MO8 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR8L = 0x0000;		 // load MO8 FIFO/gateway pointer register low
	
	
	  ///  Configuration of Message Object 8 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR8H = 0x0801;		 // load MO8 function control register high
		CAN_MOFCR8L = 0x0000;		 // load MO8 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 9:
	  ///  MO 9 is named as : Message Object 9
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 9 :
	  ///  - message object 9 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR9H = 0x00A0;		 // load MO9 control register high
		CAN_MOCTR9L = 0x0000;		 // load MO9 control register low
	
	  ///  Configuration of Message Object 9 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_10<=0x7FF)
		CAN_MOAR9H = (0x4000 | (CanID_Receive_Frame_10<<2));	  // load MO3 arbitration register high
		CAN_MOAR9L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR9H = (0x6000 | (CanID_Receive_Frame_10>>16));
		CAN_MOAR9L = (uword)CanID_Receive_Frame_10;
#endif
	
	  ///  Configuration of Message Object 9 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR9H = 0x3FFF;		 // load MO9 acceptance mask register high
		CAN_MOAMR9L = 0xFFFF;		 // load MO9 acceptance mask register low
	
	  ///  Configuration of Message Object 9 interrupt pointer:
	  ///  - use message pending register 0 bit position 9
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR9H = 0x0000;		 // load MO9 interrupt pointer register high
		CAN_MOIPR9L = 0x0900;		 // load MO9 interrupt pointer register low
	
	  ///  Configuration of Message Object 9 FIFO/Gateway pointer:
	
		CAN_MOFGPR9H = 0x0000;		 // load MO9 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR9L = 0x0000;		 // load MO9 FIFO/gateway pointer register low
	
	
	  ///  Configuration of Message Object 9 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR9H = 0x0801;		 // load MO9 function control register high
		CAN_MOFCR9L = 0x0000;		 // load MO9 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 10:
	  ///  MO 10 is named as : Message Object 10
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 10 :
	  ///  - message object 10 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR10H = 0x00A0;		 // load MO10 control register high
		CAN_MOCTR10L = 0x0000;		 // load MO10 control register low
	
	  ///  Configuration of Message Object 10 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_11<=0x7FF)
		CAN_MOAR10H = (0x4000 | (CanID_Receive_Frame_11<<2));	  // load MO3 arbitration register high
		CAN_MOAR10L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR10H = (0x6000 | (CanID_Receive_Frame_11>>16));
		CAN_MOAR10L = (uword)CanID_Receive_Frame_11;
#endif
	
	  ///  Configuration of Message Object 10 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR10H = 0x3FFF;		 // load MO10 acceptance mask register high
		CAN_MOAMR10L = 0xFFFF;		 // load MO10 acceptance mask register low
	
	  ///  Configuration of Message Object 10 interrupt pointer:
	  ///  - use message pending register 0 bit position 10
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR10H = 0x0000;		 // load MO10 interrupt pointer register high
		CAN_MOIPR10L = 0x0A00;		 // load MO10 interrupt pointer register low
	
	  ///  Configuration of Message Object 10 FIFO/Gateway pointer:
	
		CAN_MOFGPR10H = 0x0000; 	 // load MO10 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR10L = 0x0000; 	 // load MO10 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 10 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR10H = 0x0801;		 // load MO10 function control register high
		CAN_MOFCR10L = 0x0000;		 // load MO10 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 11:
	  ///  MO 11 is named as : Message Object 11
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 11 :
	  ///  - message object 11 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR11H = 0x00A0;		 // load MO11 control register high
		CAN_MOCTR11L = 0x0000;		 // load MO11 control register low
	
	  ///  Configuration of Message Object 11 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_12<=0x7FF)
		CAN_MOAR11H = (0x4000 | (CanID_Receive_Frame_12<<2));	  // load MO3 arbitration register high
		CAN_MOAR11L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR11H = (0x6000 | (CanID_Receive_Frame_12>>16));
		CAN_MOAR11L = (uword)CanID_Receive_Frame_12;
#endif
	
	  ///  Configuration of Message Object 11 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR11H = 0x3FFF;		 // load MO11 acceptance mask register high
		CAN_MOAMR11L = 0xFFFF;		 // load MO11 acceptance mask register low
	
	  ///  Configuration of Message Object 11 interrupt pointer:
	  ///  - use message pending register 0 bit position 11
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR11H = 0x0000;		 // load MO11 interrupt pointer register high
		CAN_MOIPR11L = 0x0B00;		 // load MO11 interrupt pointer register low
	
	  ///  Configuration of Message Object 11 FIFO/Gateway pointer:
	
		CAN_MOFGPR11H = 0x0000; 	 // load MO11 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR11L = 0x0000; 	 // load MO11 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 11 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR11H = 0x0801;		 // load MO11 function control register high
		CAN_MOFCR11L = 0x0000;		 // load MO11 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 12:
	  ///  MO 12 is named as : Message Object 12
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 12 :
	  ///  - message object 12 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR12H = 0x00A0;		 // load MO12 control register high
		CAN_MOCTR12L = 0x0000;		 // load MO12 control register low
	
	  ///  Configuration of Message Object 12 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_13<=0x7FF)
		CAN_MOAR12H = (0x4000 | (CanID_Receive_Frame_13<<2));	  // load MO3 arbitration register high
		CAN_MOAR12L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR12H = (0x6000 | (CanID_Receive_Frame_13>>16));
		CAN_MOAR12L = (uword)CanID_Receive_Frame_13;
#endif
	
	  ///  Configuration of Message Object 12 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR12H = 0x3FFF;		 // load MO12 acceptance mask register high
		CAN_MOAMR12L = 0xFFFF;		 // load MO12 acceptance mask register low
	
	  ///  Configuration of Message Object 12 interrupt pointer:
	  ///  - use message pending register 0 bit position 12
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR12H = 0x0000;		 // load MO12 interrupt pointer register high
		CAN_MOIPR12L = 0x0C00;		 // load MO12 interrupt pointer register low
	
	  ///  Configuration of Message Object 12 FIFO/Gateway pointer:
	
		CAN_MOFGPR12H = 0x0000; 	 // load MO12 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR12L = 0x0000; 	 // load MO12 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 12 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR12H = 0x0801;		 // load MO12 function control register high
		CAN_MOFCR12L = 0x0000;		 // load MO12 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 13:
	  ///  MO 13 is named as : Message Object 13
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 13 :
	  ///  - message object 13 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR13H = 0x00A0;		 // load MO13 control register high
		CAN_MOCTR13L = 0x0000;		 // load MO13 control register low
	
	  ///  Configuration of Message Object 13 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_14<=0x7FF)
		CAN_MOAR13H = (0x4000 | (CanID_Receive_Frame_14<<2));	  // load MO3 arbitration register high
		CAN_MOAR13L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR13H = (0x6000 | (CanID_Receive_Frame_14>>16));
		CAN_MOAR13L = (uword)CanID_Receive_Frame_14;
#endif
	
	  ///  Configuration of Message Object 13 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR13H = 0x3FFF;		 // load MO13 acceptance mask register high
		CAN_MOAMR13L = 0xFFFF;		 // load MO13 acceptance mask register low
	
	  ///  Configuration of Message Object 13 interrupt pointer:
	  ///  - use message pending register 0 bit position 13
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR13H = 0x0000;		 // load MO13 interrupt pointer register high
		CAN_MOIPR13L = 0x0D00;		 // load MO13 interrupt pointer register low
	
	  ///  Configuration of Message Object 13 FIFO/Gateway pointer:
	
		CAN_MOFGPR13H = 0x0000; 	 // load MO13 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR13L = 0x0000; 	 // load MO13 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 13 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR13H = 0x0801;		 // load MO13 function control register high
		CAN_MOFCR13L = 0x0000;		 // load MO13 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 14:
	  ///  MO 14 is named as : Message Object 14
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 14 :
	  ///  - message object 14 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR14H = 0x00A0;		 // load MO14 control register high
		CAN_MOCTR14L = 0x0000;		 // load MO14 control register low
	
	  ///  Configuration of Message Object 14 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_15<=0x7FF)
		CAN_MOAR14H = (0x4000 | (CanID_Receive_Frame_15<<2));	  // load MO3 arbitration register high
		CAN_MOAR14L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR14H = (0x6000 | (CanID_Receive_Frame_15>>16));
		CAN_MOAR14L = (uword)CanID_Receive_Frame_15;
#endif
	
	  ///  Configuration of Message Object 14 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR14H = 0x3FFF;		 // load MO14 acceptance mask register high
		CAN_MOAMR14L = 0xFFFF;		 // load MO14 acceptance mask register low
	
	  ///  Configuration of Message Object 14 interrupt pointer:
	  ///  - use message pending register 0 bit position 14
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR14H = 0x0000;		 // load MO14 interrupt pointer register high
		CAN_MOIPR14L = 0x0E00;		 // load MO14 interrupt pointer register low
	
	  ///  Configuration of Message Object 14 FIFO/Gateway pointer:
	
		CAN_MOFGPR14H = 0x0000; 	 // load MO14 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR14L = 0x0000; 	 // load MO14 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 14 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR14H = 0x0801;		 // load MO14 function control register high
		CAN_MOFCR14L = 0x0000;		 // load MO14 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 15:
	  ///  MO 15 is named as : Message Object 15
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 15 :
	  ///  - message object 15 is valid
	  ///  - message object is used as receive object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR15H = 0x00A0;		 // load MO15 control register high
		CAN_MOCTR15L = 0x0000;		 // load MO15 control register low
	
	  ///  Configuration of Message Object 15 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
#if(CanID_Receive_Frame_16<=0x7FF)
		CAN_MOAR15H = (0x4000 | (CanID_Receive_Frame_16<<2));	  // load MO3 arbitration register high
		CAN_MOAR15L = 0x0000;		  // load MO3 arbitration register low
#else
		CAN_MOAR15H = (0x6000 | (CanID_Receive_Frame_16>>16));
		CAN_MOAR15L = (uword)CanID_Receive_Frame_16;
#endif
	
	  ///  Configuration of Message Object 15 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR15H = 0x3FFF;		 // load MO15 acceptance mask register high
		CAN_MOAMR15L = 0xFFFF;		 // load MO15 acceptance mask register low
	
	  ///  Configuration of Message Object 15 interrupt pointer:
	  ///  - use message pending register 0 bit position 15
	  ///  - receive interrupt node pointer: MultiCAN SRN 0
	
		CAN_MOIPR15H = 0x0000;		 // load MO15 interrupt pointer register high
		CAN_MOIPR15L = 0x0F00;		 // load MO15 interrupt pointer register low
	
	  ///  Configuration of Message Object 15 FIFO/Gateway pointer:
	
		CAN_MOFGPR15H = 0x0000; 	 // load MO15 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR15L = 0x0000; 	 // load MO15 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 15 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	  ///  - enable receive interrupt; bit RXPND is set after successful 
	  ///	 reception of a frame
	
		CAN_MOFCR15H = 0x0801;		 // load MO15 function control register high
		CAN_MOFCR15L = 0x0000;		 // load MO15 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 16:
	  ///  MO 16 is named as : Message Object 16
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 16 :
	  ///  - message object 16 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR16H = 0x0EA8;		 // load MO16 control register high
		CAN_MOCTR16L = 0x0000;		 // load MO16 control register low
	
	  ///  Configuration of Message Object 16 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR16H = 0x4000;		 // load MO16 arbitration register high
		CAN_MOAR16L = 0x0000;		 // load MO16 arbitration register low
	
	  ///  Configuration of Message Object 16 Data:
	
		CAN_MODATA16HH = 0x0000;	 // load MO16 Data Bytes(DB7 & DB6)
		CAN_MODATA16HL = 0x0000;	 // load MO16 Data Bytes(DB5 & DB4)
		CAN_MODATA16LH = 0x0000;	 // load MO16 Data Bytes(DB3 & DB2)
		CAN_MODATA16LL = 0x0000;	 // load MO16 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 16 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR16H = 0x3FFF;		 // load MO16 acceptance mask register high
		CAN_MOAMR16L = 0xFFFF;		 // load MO16 acceptance mask register low
	
	  ///  Configuration of Message Object 16 interrupt pointer:
	  ///  - use message pending register 0 bit position 16
	
		CAN_MOIPR16H = 0x0000;		 // load MO16 interrupt pointer register high
		CAN_MOIPR16L = 0x1000;		 // load MO16 interrupt pointer register low
	
	  ///  Configuration of Message Object 16 FIFO/Gateway pointer:
	
		CAN_MOFGPR16H = 0x0000; 	 // load MO16 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR16L = 0x0000; 	 // load MO16 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 16 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR16H = 0x0800;		 // load MO16 function control register high
		CAN_MOFCR16L = 0x0000;		 // load MO16 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 17:
	  ///  MO 17 is named as : Message Object 17
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 17 :
	  ///  - message object 17 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR17H = 0x0EA8;		 // load MO17 control register high
		CAN_MOCTR17L = 0x0000;		 // load MO17 control register low
	
	  ///  Configuration of Message Object 17 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR17H = 0x4000;		 // load MO17 arbitration register high
		CAN_MOAR17L = 0x0000;		 // load MO17 arbitration register low
	
	  ///  Configuration of Message Object 17 Data:
	
		CAN_MODATA17HH = 0x0000;	 // load MO17 Data Bytes(DB7 & DB6)
		CAN_MODATA17HL = 0x0000;	 // load MO17 Data Bytes(DB5 & DB4)
		CAN_MODATA17LH = 0x0000;	 // load MO17 Data Bytes(DB3 & DB2)
		CAN_MODATA17LL = 0x0000;	 // load MO17 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 17 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR17H = 0x3FFF;		 // load MO17 acceptance mask register high
		CAN_MOAMR17L = 0xFFFF;		 // load MO17 acceptance mask register low
	
	  ///  Configuration of Message Object 17 interrupt pointer:
	  ///  - use message pending register 0 bit position 17
	
		CAN_MOIPR17H = 0x0000;		 // load MO17 interrupt pointer register high
		CAN_MOIPR17L = 0x1100;		 // load MO17 interrupt pointer register low
	
	  ///  Configuration of Message Object 17 FIFO/Gateway pointer:
	
		CAN_MOFGPR17H = 0x0000; 	 // load MO17 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR17L = 0x0000; 	 // load MO17 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 17 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR17H = 0x0800;		 // load MO17 function control register high
		CAN_MOFCR17L = 0x0000;		 // load MO17 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 18:
	  ///  MO 18 is named as : Message Object 18
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 18 :
	  ///  - message object 18 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR18H = 0x0EA8;		 // load MO18 control register high
		CAN_MOCTR18L = 0x0000;		 // load MO18 control register low
	
	  ///  Configuration of Message Object 18 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR18H = 0x4000;		 // load MO18 arbitration register high
		CAN_MOAR18L = 0x0000;		 // load MO18 arbitration register low
	
	  ///  Configuration of Message Object 18 Data:
	
		CAN_MODATA18HH = 0x0000;	 // load MO18 Data Bytes(DB7 & DB6)
		CAN_MODATA18HL = 0x0000;	 // load MO18 Data Bytes(DB5 & DB4)
		CAN_MODATA18LH = 0x0000;	 // load MO18 Data Bytes(DB3 & DB2)
		CAN_MODATA18LL = 0x0000;	 // load MO18 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 18 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR18H = 0x3FFF;		 // load MO18 acceptance mask register high
		CAN_MOAMR18L = 0xFFFF;		 // load MO18 acceptance mask register low
	
	  ///  Configuration of Message Object 18 interrupt pointer:
	  ///  - use message pending register 0 bit position 18
	
		CAN_MOIPR18H = 0x0000;		 // load MO18 interrupt pointer register high
		CAN_MOIPR18L = 0x1200;		 // load MO18 interrupt pointer register low
	
	  ///  Configuration of Message Object 18 FIFO/Gateway pointer:
	
		CAN_MOFGPR18H = 0x0000; 	 // load MO18 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR18L = 0x0000; 	 // load MO18 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 18 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR18H = 0x0800;		 // load MO18 function control register high
		CAN_MOFCR18L = 0x0000;		 // load MO18 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 19:
	  ///  MO 19 is named as : Message Object 19
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 19 :
	  ///  - message object 19 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR19H = 0x0EA8;		 // load MO19 control register high
		CAN_MOCTR19L = 0x0000;		 // load MO19 control register low
	
	  ///  Configuration of Message Object 19 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR19H = 0x4000;		 // load MO19 arbitration register high
		CAN_MOAR19L = 0x0000;		 // load MO19 arbitration register low
	
	  ///  Configuration of Message Object 19 Data:
	
		CAN_MODATA19HH = 0x0000;	 // load MO19 Data Bytes(DB7 & DB6)
		CAN_MODATA19HL = 0x0000;	 // load MO19 Data Bytes(DB5 & DB4)
		CAN_MODATA19LH = 0x0000;	 // load MO19 Data Bytes(DB3 & DB2)
		CAN_MODATA19LL = 0x0000;	 // load MO19 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 19 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR19H = 0x3FFF;		 // load MO19 acceptance mask register high
		CAN_MOAMR19L = 0xFFFF;		 // load MO19 acceptance mask register low
	
	  ///  Configuration of Message Object 19 interrupt pointer:
	  ///  - use message pending register 0 bit position 19
	
		CAN_MOIPR19H = 0x0000;		 // load MO19 interrupt pointer register high
		CAN_MOIPR19L = 0x1300;		 // load MO19 interrupt pointer register low
	
	  ///  Configuration of Message Object 19 FIFO/Gateway pointer:
	
		CAN_MOFGPR19H = 0x0000; 	 // load MO19 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR19L = 0x0000; 	 // load MO19 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 19 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR19H = 0x0800;		 // load MO19 function control register high
		CAN_MOFCR19L = 0x0000;		 // load MO19 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 20:
	  ///  MO 20 is named as : Message Object 20
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 20 :
	  ///  - message object 20 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR20H = 0x0EA8;		 // load MO20 control register high
		CAN_MOCTR20L = 0x0000;		 // load MO20 control register low
	
	  ///  Configuration of Message Object 20 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR20H = 0x4000;		 // load MO20 arbitration register high
		CAN_MOAR20L = 0x0000;		 // load MO20 arbitration register low
	
	  ///  Configuration of Message Object 20 Data:
	
		CAN_MODATA20HH = 0x0000;	 // load MO20 Data Bytes(DB7 & DB6)
		CAN_MODATA20HL = 0x0000;	 // load MO20 Data Bytes(DB5 & DB4)
		CAN_MODATA20LH = 0x0000;	 // load MO20 Data Bytes(DB3 & DB2)
		CAN_MODATA20LL = 0x0000;	 // load MO20 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 20 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR20H = 0x3FFF;		 // load MO20 acceptance mask register high
		CAN_MOAMR20L = 0xFFFF;		 // load MO20 acceptance mask register low
	
	  ///  Configuration of Message Object 20 interrupt pointer:
	  ///  - use message pending register 0 bit position 20
	
		CAN_MOIPR20H = 0x0000;		 // load MO20 interrupt pointer register high
		CAN_MOIPR20L = 0x1400;		 // load MO20 interrupt pointer register low
	
	  ///  Configuration of Message Object 20 FIFO/Gateway pointer:
	
		CAN_MOFGPR20H = 0x0000; 	 // load MO20 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR20L = 0x0000; 	 // load MO20 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 20 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR20H = 0x0800;		 // load MO20 function control register high
		CAN_MOFCR20L = 0x0000;		 // load MO20 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 21:
	  ///  MO 21 is named as : Message Object 21
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 21 :
	  ///  - message object 21 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR21H = 0x0EA8;		 // load MO21 control register high
		CAN_MOCTR21L = 0x0000;		 // load MO21 control register low
	
	  ///  Configuration of Message Object 21 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR21H = 0x4000;		 // load MO21 arbitration register high
		CAN_MOAR21L = 0x0000;		 // load MO21 arbitration register low
	
	  ///  Configuration of Message Object 21 Data:
	
		CAN_MODATA21HH = 0x0000;	 // load MO21 Data Bytes(DB7 & DB6)
		CAN_MODATA21HL = 0x0000;	 // load MO21 Data Bytes(DB5 & DB4)
		CAN_MODATA21LH = 0x0000;	 // load MO21 Data Bytes(DB3 & DB2)
		CAN_MODATA21LL = 0x0000;	 // load MO21 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 21 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR21H = 0x3FFF;		 // load MO21 acceptance mask register high
		CAN_MOAMR21L = 0xFFFF;		 // load MO21 acceptance mask register low
	
	  ///  Configuration of Message Object 21 interrupt pointer:
	  ///  - use message pending register 0 bit position 21
	
		CAN_MOIPR21H = 0x0000;		 // load MO21 interrupt pointer register high
		CAN_MOIPR21L = 0x1500;		 // load MO21 interrupt pointer register low
	
	  ///  Configuration of Message Object 21 FIFO/Gateway pointer:
	
		CAN_MOFGPR21H = 0x0000; 	 // load MO21 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR21L = 0x0000; 	 // load MO21 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 21 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR21H = 0x0800;		 // load MO21 function control register high
		CAN_MOFCR21L = 0x0000;		 // load MO21 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 22:
	  ///  MO 22 is named as : Message Object 22
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 22 :
	  ///  - message object 22 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR22H = 0x0EA8;		 // load MO22 control register high
		CAN_MOCTR22L = 0x0000;		 // load MO22 control register low
	
	  ///  Configuration of Message Object 22 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR22H = 0x4000;		 // load MO22 arbitration register high
		CAN_MOAR22L = 0x0000;		 // load MO22 arbitration register low
	
	  ///  Configuration of Message Object 22 Data:
	
		CAN_MODATA22HH = 0x0000;	 // load MO22 Data Bytes(DB7 & DB6)
		CAN_MODATA22HL = 0x0000;	 // load MO22 Data Bytes(DB5 & DB4)
		CAN_MODATA22LH = 0x0000;	 // load MO22 Data Bytes(DB3 & DB2)
		CAN_MODATA22LL = 0x0000;	 // load MO22 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 22 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR22H = 0x3FFF;		 // load MO22 acceptance mask register high
		CAN_MOAMR22L = 0xFFFF;		 // load MO22 acceptance mask register low
	
	  ///  Configuration of Message Object 22 interrupt pointer:
	  ///  - use message pending register 0 bit position 22
	
		CAN_MOIPR22H = 0x0000;		 // load MO22 interrupt pointer register high
		CAN_MOIPR22L = 0x1600;		 // load MO22 interrupt pointer register low
	
	  ///  Configuration of Message Object 22 FIFO/Gateway pointer:
	
		CAN_MOFGPR22H = 0x0000; 	 // load MO22 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR22L = 0x0000; 	 // load MO22 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 22 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR22H = 0x0800;		 // load MO22 function control register high
		CAN_MOFCR22L = 0x0000;		 // load MO22 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 23:
	  ///  MO 23 is named as : Message Object 23
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 23 :
	  ///  - message object 23 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR23H = 0x0EA8;		 // load MO23 control register high
		CAN_MOCTR23L = 0x0000;		 // load MO23 control register low
	
	  ///  Configuration of Message Object 23 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR23H = 0x4000;		 // load MO23 arbitration register high
		CAN_MOAR23L = 0x0000;		 // load MO23 arbitration register low
	
	  ///  Configuration of Message Object 23 Data:
	
		CAN_MODATA23HH = 0x0000;	 // load MO23 Data Bytes(DB7 & DB6)
		CAN_MODATA23HL = 0x0000;	 // load MO23 Data Bytes(DB5 & DB4)
		CAN_MODATA23LH = 0x0000;	 // load MO23 Data Bytes(DB3 & DB2)
		CAN_MODATA23LL = 0x0000;	 // load MO23 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 23 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR23H = 0x3FFF;		 // load MO23 acceptance mask register high
		CAN_MOAMR23L = 0xFFFF;		 // load MO23 acceptance mask register low
	
	  ///  Configuration of Message Object 23 interrupt pointer:
	  ///  - use message pending register 0 bit position 23
	
		CAN_MOIPR23H = 0x0000;		 // load MO23 interrupt pointer register high
		CAN_MOIPR23L = 0x1700;		 // load MO23 interrupt pointer register low
	
	  ///  Configuration of Message Object 23 FIFO/Gateway pointer:
	
		CAN_MOFGPR23H = 0x0000; 	 // load MO23 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR23L = 0x0000; 	 // load MO23 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 23 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR23H = 0x0800;		 // load MO23 function control register high
		CAN_MOFCR23L = 0x0000;		 // load MO23 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 24:
	  ///  MO 24 is named as : Message Object 24
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 24 :
	  ///  - message object 24 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR24H = 0x0EA8;		 // load MO24 control register high
		CAN_MOCTR24L = 0x0000;		 // load MO24 control register low
	
	  ///  Configuration of Message Object 24 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR24H = 0x4000;		 // load MO24 arbitration register high
		CAN_MOAR24L = 0x0000;		 // load MO24 arbitration register low
	
	  ///  Configuration of Message Object 24 Data:
	
		CAN_MODATA24HH = 0x0000;	 // load MO24 Data Bytes(DB7 & DB6)
		CAN_MODATA24HL = 0x0000;	 // load MO24 Data Bytes(DB5 & DB4)
		CAN_MODATA24LH = 0x0000;	 // load MO24 Data Bytes(DB3 & DB2)
		CAN_MODATA24LL = 0x0000;	 // load MO24 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 24 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR24H = 0x3FFF;		 // load MO24 acceptance mask register high
		CAN_MOAMR24L = 0xFFFF;		 // load MO24 acceptance mask register low
	
	  ///  Configuration of Message Object 24 interrupt pointer:
	  ///  - use message pending register 0 bit position 24
	
		CAN_MOIPR24H = 0x0000;		 // load MO24 interrupt pointer register high
		CAN_MOIPR24L = 0x1800;		 // load MO24 interrupt pointer register low
	
	  ///  Configuration of Message Object 24 FIFO/Gateway pointer:
	
		CAN_MOFGPR24H = 0x0000; 	 // load MO24 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR24L = 0x0000; 	 // load MO24 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 24 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR24H = 0x0800;		 // load MO24 function control register high
		CAN_MOFCR24L = 0x0000;		 // load MO24 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 25:
	  ///  MO 25 is named as : Message Object 25
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 25 :
	  ///  - message object 25 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR25H = 0x0EA8;		 // load MO25 control register high
		CAN_MOCTR25L = 0x0000;		 // load MO25 control register low
	
	  ///  Configuration of Message Object 25 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR25H = 0x4000;		 // load MO25 arbitration register high
		CAN_MOAR25L = 0x0000;		 // load MO25 arbitration register low
	
	  ///  Configuration of Message Object 25 Data:
	
		CAN_MODATA25HH = 0x0000;	 // load MO25 Data Bytes(DB7 & DB6)
		CAN_MODATA25HL = 0x0000;	 // load MO25 Data Bytes(DB5 & DB4)
		CAN_MODATA25LH = 0x0000;	 // load MO25 Data Bytes(DB3 & DB2)
		CAN_MODATA25LL = 0x0000;	 // load MO25 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 25 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR25H = 0x3FFF;		 // load MO25 acceptance mask register high
		CAN_MOAMR25L = 0xFFFF;		 // load MO25 acceptance mask register low
	
	  ///  Configuration of Message Object 25 interrupt pointer:
	  ///  - use message pending register 0 bit position 25
	
		CAN_MOIPR25H = 0x0000;		 // load MO25 interrupt pointer register high
		CAN_MOIPR25L = 0x1900;		 // load MO25 interrupt pointer register low
	
	  ///  Configuration of Message Object 25 FIFO/Gateway pointer:
	
		CAN_MOFGPR25H = 0x0000; 	 // load MO25 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR25L = 0x0000; 	 // load MO25 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 25 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR25H = 0x0800;		 // load MO25 function control register high
		CAN_MOFCR25L = 0x0000;		 // load MO25 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 26:
	  ///  MO 26 is named as : Message Object 26
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 26 :
	  ///  - message object 26 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR26H = 0x0EA8;		 // load MO26 control register high
		CAN_MOCTR26L = 0x0000;		 // load MO26 control register low
	
	  ///  Configuration of Message Object 26 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR26H = 0x4000;		 // load MO26 arbitration register high
		CAN_MOAR26L = 0x0000;		 // load MO26 arbitration register low
	
	  ///  Configuration of Message Object 26 Data:
	
		CAN_MODATA26HH = 0x0000;	 // load MO26 Data Bytes(DB7 & DB6)
		CAN_MODATA26HL = 0x0000;	 // load MO26 Data Bytes(DB5 & DB4)
		CAN_MODATA26LH = 0x0000;	 // load MO26 Data Bytes(DB3 & DB2)
		CAN_MODATA26LL = 0x0000;	 // load MO26 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 26 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR26H = 0x3FFF;		 // load MO26 acceptance mask register high
		CAN_MOAMR26L = 0xFFFF;		 // load MO26 acceptance mask register low
	
	  ///  Configuration of Message Object 26 interrupt pointer:
	  ///  - use message pending register 0 bit position 26
	
		CAN_MOIPR26H = 0x0000;		 // load MO26 interrupt pointer register high
		CAN_MOIPR26L = 0x1A00;		 // load MO26 interrupt pointer register low
	
	  ///  Configuration of Message Object 26 FIFO/Gateway pointer:
	
		CAN_MOFGPR26H = 0x0000; 	 // load MO26 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR26L = 0x0000; 	 // load MO26 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 26 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR26H = 0x0800;		 // load MO26 function control register high
		CAN_MOFCR26L = 0x0000;		 // load MO26 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 27:
	  ///  MO 27 is named as : Message Object 27
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 27 :
	  ///  - message object 27 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR27H = 0x0EA8;		 // load MO27 control register high
		CAN_MOCTR27L = 0x0000;		 // load MO27 control register low
	
	  ///  Configuration of Message Object 27 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR27H = 0x4000;		 // load MO27 arbitration register high
		CAN_MOAR27L = 0x0000;		 // load MO27 arbitration register low
	
	  ///  Configuration of Message Object 27 Data:
	
		CAN_MODATA27HH = 0x0000;	 // load MO27 Data Bytes(DB7 & DB6)
		CAN_MODATA27HL = 0x0000;	 // load MO27 Data Bytes(DB5 & DB4)
		CAN_MODATA27LH = 0x0000;	 // load MO27 Data Bytes(DB3 & DB2)
		CAN_MODATA27LL = 0x0000;	 // load MO27 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 27 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR27H = 0x3FFF;		 // load MO27 acceptance mask register high
		CAN_MOAMR27L = 0xFFFF;		 // load MO27 acceptance mask register low
	
	  ///  Configuration of Message Object 27 interrupt pointer:
	  ///  - use message pending register 0 bit position 27
	
		CAN_MOIPR27H = 0x0000;		 // load MO27 interrupt pointer register high
		CAN_MOIPR27L = 0x1B00;		 // load MO27 interrupt pointer register low
	
	  ///  Configuration of Message Object 27 FIFO/Gateway pointer:
	
		CAN_MOFGPR27H = 0x0000; 	 // load MO27 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR27L = 0x0000; 	 // load MO27 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 27 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR27H = 0x0800;		 // load MO27 function control register high
		CAN_MOFCR27L = 0x0000;		 // load MO27 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 28:
	  ///  MO 28 is named as : Message Object 28
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 28 :
	  ///  - message object 28 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR28H = 0x0EA8;		 // load MO28 control register high
		CAN_MOCTR28L = 0x0000;		 // load MO28 control register low
	
	  ///  Configuration of Message Object 28 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR28H = 0x4000;		 // load MO28 arbitration register high
		CAN_MOAR28L = 0x0000;		 // load MO28 arbitration register low
	
	  ///  Configuration of Message Object 28 Data:
	
		CAN_MODATA28HH = 0x0000;	 // load MO28 Data Bytes(DB7 & DB6)
		CAN_MODATA28HL = 0x0000;	 // load MO28 Data Bytes(DB5 & DB4)
		CAN_MODATA28LH = 0x0000;	 // load MO28 Data Bytes(DB3 & DB2)
		CAN_MODATA28LL = 0x0000;	 // load MO28 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 28 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR28H = 0x3FFF;		 // load MO28 acceptance mask register high
		CAN_MOAMR28L = 0xFFFF;		 // load MO28 acceptance mask register low
	
	  ///  Configuration of Message Object 28 interrupt pointer:
	  ///  - use message pending register 0 bit position 28
	
		CAN_MOIPR28H = 0x0000;		 // load MO28 interrupt pointer register high
		CAN_MOIPR28L = 0x1C00;		 // load MO28 interrupt pointer register low
	
	  ///  Configuration of Message Object 28 FIFO/Gateway pointer:
	
		CAN_MOFGPR28H = 0x0000; 	 // load MO28 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR28L = 0x0000; 	 // load MO28 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 28 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR28H = 0x0800;		 // load MO28 function control register high
		CAN_MOFCR28L = 0x0000;		 // load MO28 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 29:
	  ///  MO 29 is named as : Message Object 29
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 29 :
	  ///  - message object 29 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR29H = 0x0EA8;		 // load MO29 control register high
		CAN_MOCTR29L = 0x0000;		 // load MO29 control register low
	
	  ///  Configuration of Message Object 29 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR29H = 0x4000;		 // load MO29 arbitration register high
		CAN_MOAR29L = 0x0000;		 // load MO29 arbitration register low
	
	  ///  Configuration of Message Object 29 Data:
	
		CAN_MODATA29HH = 0x0000;	 // load MO29 Data Bytes(DB7 & DB6)
		CAN_MODATA29HL = 0x0000;	 // load MO29 Data Bytes(DB5 & DB4)
		CAN_MODATA29LH = 0x0000;	 // load MO29 Data Bytes(DB3 & DB2)
		CAN_MODATA29LL = 0x0000;	 // load MO29 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 29 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR29H = 0x3FFF;		 // load MO29 acceptance mask register high
		CAN_MOAMR29L = 0xFFFF;		 // load MO29 acceptance mask register low
	
	  ///  Configuration of Message Object 29 interrupt pointer:
	  ///  - use message pending register 0 bit position 29
	
		CAN_MOIPR29H = 0x0000;		 // load MO29 interrupt pointer register high
		CAN_MOIPR29L = 0x1D00;		 // load MO29 interrupt pointer register low
	
	  ///  Configuration of Message Object 29 FIFO/Gateway pointer:
	
		CAN_MOFGPR29H = 0x0000; 	 // load MO29 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR29L = 0x0000; 	 // load MO29 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 29 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR29H = 0x0800;		 // load MO29 function control register high
		CAN_MOFCR29L = 0x0000;		 // load MO29 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 30:
	  ///  MO 30 is named as : Message Object 30
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 30 :
	  ///  - message object 30 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR30H = 0x0EA8;		 // load MO30 control register high
		CAN_MOCTR30L = 0x0000;		 // load MO30 control register low
	
	  ///  Configuration of Message Object 30 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR30H = 0x4000;		 // load MO30 arbitration register high
		CAN_MOAR30L = 0x0000;		 // load MO30 arbitration register low
	
	  ///  Configuration of Message Object 30 Data:
	
		CAN_MODATA30HH = 0x0000;	 // load MO30 Data Bytes(DB7 & DB6)
		CAN_MODATA30HL = 0x0000;	 // load MO30 Data Bytes(DB5 & DB4)
		CAN_MODATA30LH = 0x0000;	 // load MO30 Data Bytes(DB3 & DB2)
		CAN_MODATA30LL = 0x0000;	 // load MO30 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 30 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR30H = 0x3FFF;		 // load MO30 acceptance mask register high
		CAN_MOAMR30L = 0xFFFF;		 // load MO30 acceptance mask register low
	
	  ///  Configuration of Message Object 30 interrupt pointer:
	  ///  - use message pending register 0 bit position 30
	
		CAN_MOIPR30H = 0x0000;		 // load MO30 interrupt pointer register high
		CAN_MOIPR30L = 0x1E00;		 // load MO30 interrupt pointer register low
	
	  ///  Configuration of Message Object 30 FIFO/Gateway pointer:
	
		CAN_MOFGPR30H = 0x0000; 	 // load MO30 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR30L = 0x0000; 	 // load MO30 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 30 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR30H = 0x0800;		 // load MO30 function control register high
		CAN_MOFCR30L = 0x0000;		 // load MO30 function control register low
	
	  ///  -----------------------------------------------------------------------
	  ///  Configuration of Message Object 31:
	  ///  MO 31 is named as : Message Object 31
	  ///  -----------------------------------------------------------------------
	
	  ///  General Configuration of the Message Object 31 :
	  ///  - message object 31 is valid
	  ///  - message object is used as transmit object
	  ///  - this message object is assigned to list 2 (node 1)
	
		CAN_MOCTR31H = 0x0EA8;		 // load MO31 control register high
		CAN_MOCTR31L = 0x0000;		 // load MO31 control register low
	
	  ///  Configuration of Message Object 31 Arbitration:
	  ///  - priority class 1; transmit acceptance filtering is based on the list 
	  ///	 order
	  ///  - standard 11-bit identifier
	  ///  - identifier 11-bit: 	 0x000
	
		CAN_MOAR31H = 0x4000;		 // load MO31 arbitration register high
		CAN_MOAR31L = 0x0000;		 // load MO31 arbitration register low
	
	  ///  Configuration of Message Object 31 Data:
	
		CAN_MODATA31HH = 0x0000;	 // load MO31 Data Bytes(DB7 & DB6)
		CAN_MODATA31HL = 0x0000;	 // load MO31 Data Bytes(DB5 & DB4)
		CAN_MODATA31LH = 0x0000;	 // load MO31 Data Bytes(DB3 & DB2)
		CAN_MODATA31LL = 0x0000;	 // load MO31 Data Bytes(DB1 & DB0)
	
	  ///  Configuration of Message Object 31 acceptance mask:
	  ///  - only accept receive frames with matching IDE bit
	  ///  - acceptance mask 11-bit: 0x7FF
	
		CAN_MOAMR31H = 0x3FFF;		 // load MO31 acceptance mask register high
		CAN_MOAMR31L = 0xFFFF;		 // load MO31 acceptance mask register low
	
	  ///  Configuration of Message Object 31 interrupt pointer:
	  ///  - use message pending register 0 bit position 31
	
		CAN_MOIPR31H = 0x0000;		 // load MO31 interrupt pointer register high
		CAN_MOIPR31L = 0x1F00;		 // load MO31 interrupt pointer register low
	
	  ///  Configuration of Message Object 31 FIFO/Gateway pointer:
	
		CAN_MOFGPR31H = 0x0000; 	 // load MO31 FIFO/gateway pointer register 
									 // high
		CAN_MOFGPR31L = 0x0000; 	 // load MO31 FIFO/gateway pointer register 
									 // low
	
	
	  ///  Configuration of Message Object 31 Function control:
	  ///  - this object is a STANDARD MESSAGE OBJECT
	  ///  - 8 valid data bytes
	
		CAN_MOFCR31H = 0x0800;		 // load MO31 function control register high
		CAN_MOFCR31L = 0x0000;		 // load MO31 function control register low


   ///	-----------------------------------------------------------------------
   ///	Configuration of Service Request Nodes 0 - 15:
   ///	-----------------------------------------------------------------------
   ///	SRN0 service request node configuration:
   ///	- SRN0 interrupt priority level (ILVL) = 8
   ///	- SRN0 interrupt group level (GLVL) = 0
   ///	- SRN0 group priority extension (GPX) = 0

   CAN_0IC		  =  0x0060;


   ///	-----------------------------------------------------------------------
   ///	Initialization of the FIFO Pointer:
   ///	-----------------------------------------------------------------------

   for (i = 0; i < 2; i++)
   {
	 ubFIFOWritePtr[i] = (ubyte)(CAN_HWOBJ[i].uwMOFGPRL & 0x00FF);
	 ubFIFOReadPtr[i]  = (ubyte)(CAN_HWOBJ[i].uwMOFGPRL & 0x00FF);
   }

   //	-----------------------------------------------------------------------
   //	Start the CAN Nodes:
   //	-----------------------------------------------------------------------

   ///	- ------------- CAN_NCR1 ----------------------------------------------

	 CAN_NCR0 &= ~ (uword) 0x0041; // reset INIT and CCE



  // USER CODE BEGIN (Init,3)


  // USER CODE END

} //  End of function CAN_vInit
#if _Can_Baud_Self
static u8 flag0 = 0;
void CanBaud_Change(void)
{
    if(Can0BaudMatchSuccFlag == 0)
    {
		Can0BaudChangeIngFlag = 1;
		CAN_NCR0 = CAN_NCR0 | 0x0010;
		CAN_NCR0 |= 0x0041;
		if(flag0 == 0)
		{
			flag0 = 1;
			CAN_NBTR0L   =  0x1453;
		}
		else
		{
			flag0 = 0;
			CAN_NBTR0L   =  0x1449;
		}
		CAN_NCR0 &= ~ (uword) 0x0051;
		Can0BaudChangeIngFlag = 0;
    }
}
#endif
void CAN_vTransmit(ubyte ubObjNr)
{

  CAN_HWOBJ[ubObjNr].uwMOCTRH = 0x0720;  // set TXRQ,TXEN0,TXEN1,MSGVAL

} //  End of function CAN_vTransmit


//****************************************************************************
// @Function      void CAN_vConfigMsgObj(ubyte ubObjNr, stCAN_SWObj *pstObj) 
//
//----------------------------------------------------------------------------
// @Description   This function sets up the message objects. This includes 
//                the 8 data bytes, the identifier (11- or 29-bit), the 
//                acceptance mask (11- or 29-bit), the data number (0-8 
//                bytes), the DIR-bit (transmit or receive object), the 
//                IDE-bit (standard or extended  identifier), the MIDE-bit 
//                (accepts reception of both frames or matching IDE-bit 
//                frame) and  the frame counter value. 
//                The message is not sent; for this the function 
//                CAN_vTransmit must be called.
//                
//                The structure of the SW message object is defined in the 
//                header file CAN.h (see stCAN_SWObj).
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    ubObjNr: 
//                Number of the message object to be configured (0-63)
// @Parameters    *pstObj: 
//                Pointer on a message object
//
//----------------------------------------------------------------------------
// @Date          2012-3-7
//
//****************************************************************************

// USER CODE BEGIN (ConfigMsgObj,1)

// USER CODE END

void CAN_vConfigMsgObj(ubyte ubObjNr, stCAN_SWObj *pstObj)
{

  ubyte i;
	
  if(CAN_HWOBJ[ubObjNr].uwMOCTRL & 0x0100 != 0)
	{
		//IO_P10_15 = 0;
		//return;
	}
  CAN_HWOBJ[ubObjNr].uwMOCTRH = 0x0000;
  CAN_HWOBJ[ubObjNr].uwMOCTRL = 0x0020;        // reset MSGVAL

  //----- Configure identifier ---------------------------------------
  CAN_HWOBJ[ubObjNr].uwMOARH  &= ~(uword)0x3FFF;

  if(pstObj->ubMOCfg & 0x20)                   // if extended identifier
  {
    //----- Configure extended identifier(29bit) ----------------------
    CAN_HWOBJ[ubObjNr].uwMOARH  |= (uword)(0x2000 | ((pstObj->ulID >> 16) & 0x1FFF));
    CAN_HWOBJ[ubObjNr].uwMOARL   = (uword)(pstObj->ulID & 0xFFFF);
  }
  else                                         // standard identifier
  {
    //----- Configure standard identifier(11bit) ----------------------
    CAN_HWOBJ[ubObjNr].uwMOARH |= (uword)((pstObj->ulID & 0x07FF) << 2);
    CAN_HWOBJ[ubObjNr].uwMOARL = 0x0000;
  }

  //----- Configure acceptance mask -----------------------------------
  if((pstObj->ubMOCfg & 0x60) == 0x40) // if (IDE = 0 & MIDE = 1)
  {

    CAN_HWOBJ[ubObjNr].uwMOAMRH = (uword)((pstObj->ulMask & 0x07FF) << 2);
    CAN_HWOBJ[ubObjNr].uwMOAMRL = 0x0000;
  }
  else
  {

    CAN_HWOBJ[ubObjNr].uwMOAMRH = (uword)((pstObj->ulMask >> 16) & 0x1FFF);
    CAN_HWOBJ[ubObjNr].uwMOAMRL = (uword)(pstObj->ulMask & 0xFFFF);
  }

  //----- Configure Acceptance Mask -----------------------------------
  CAN_HWOBJ[ubObjNr].uwMOAMRH |= (((uword)(pstObj->ubMOCfg & 0x40)) << 7);

  //----- Configure Frame Counter -------------------------------------
  CAN_HWOBJ[ubObjNr].uwMOIPRH = pstObj->uwCounter;

  //----- Configure DLC & Data Bytes ----------------------------------
//  CAN_HWOBJ[ubObjNr].uwMOFCRH &= (~(uword)0x0FFF);
//  CAN_HWOBJ[ubObjNr].uwMOFCRH |= (((uword)(pstObj->ubMOCfg & 0x0F)) << 8 | 0x82);
  CAN_HWOBJ[ubObjNr].uwMOFCRH &= (~(uword)0x0F00);
  CAN_HWOBJ[ubObjNr].uwMOFCRH |= (((uword)(pstObj->ubMOCfg & 0x0F)) << 8 | 0x2);
  if(pstObj->ubMOCfg & 0x10)                 // if transmit direction
  {
    //----- Configure message object data bytes -----------------------
    for(i = 0; i < (pstObj->ubMOCfg & 0x0F); i++)
    {
      CAN_HWOBJ[ubObjNr].ubData[i] = pstObj->ubData[i];
    }

    CAN_HWOBJ[ubObjNr].uwMOCTRH  = 0x0E28;  // set DIR, TXEN1, TXEN0, MSGVAL
                                            // and NEWDAT
  }
  else                                      // receive direction
  {
    CAN_HWOBJ[ubObjNr].uwMOCTRH  = 0x0020;  // set MSGVAL
    CAN_HWOBJ[ubObjNr].uwMOCTRL  = 0x0800;  // reset DIR
  }

  CAN_HWOBJ[ubObjNr].uwMOCTRL  = 0x0040;  // reset RTSEL

} //  End of function CAN_vConfigMsgObj

void CAN_vLoadData(ubyte ubObjNr, ubyte *ubpubData)
{
  ubyte i;
  CAN_HWOBJ[ubObjNr].uwMOCTRH = 0x0008;       // set NEWDAT
  for(i = 0; i < (CAN_HWOBJ[ubObjNr].uwMOFCRH & 0x0F00) >> 8; i++)
  {
    CAN_HWOBJ[ubObjNr].ubData[i] = *(ubpubData++); //load MODATA
  }
  CAN_HWOBJ[ubObjNr].uwMOCTRH = 0x0020;       // set MSGVAL
  CAN_HWOBJ[ubObjNr].uwMOCTRL = 0x0040;       // reset RTSEL

} //  End of function CAN_vLoadData



/*******************************************************************************
 *@Parameter:Fmode 0-Standard Frame,1-Extended Frame
 *
 *
 *******************************************************************************/
extern	void TpFunc_Send_CANMsg_CallBack(void);
u8 Can_sendData(u32 CanId,u8 Fmode,u8 len,u8 *buf)
{
	 u8 i =0;
	 u8 msgbox = 0;
	 stCAN_SWObj CAN_SET;

	 if(Fmode == 0)
	 {
		CAN_SET.ubMOCfg = 0x18;    // message object configuration
	 }
	 else
	 {
		CAN_SET.ubMOCfg = 0x38;
	 }
	 CAN_SET.ulID = CanId; //0x1CECFF33;       // standard (11-bit)/extended (29-bit) identifier

	 CAN_SET.ulMask = 0x1FFFFFFF;     // standard (11-bit)/extended (29-bit) mask
	 for(i=0;i<len;i++)  CAN_SET.ubData[i] = buf[i];  // 8-bit data bytes
	 CAN_SET.uwCounter=0x00;  // frame counter(MOIPRnH[15-0])

	 
	 for(i =16; i < 32 ;i++)
	  {
		  if(CAN_ubRequestMsgObj(i))
		  {
			  CAN_vConfigMsgObj(i, (stCAN_SWObj*)&CAN_SET);
			  CAN_vTransmit(i);
			  if(CanId == UDS_PhyAddr_Manu)
			  {
				  TpFunc_Send_CANMsg_CallBack();
			  }
			  return 0;
		  }
	  }
	  return 1;

	 //CansendSucFlag = 0;
}
uint8 rx_buf[8] = {0};
//void CAN_viSRN0(void) interrupt CAN_SRN0INT
_interrupt(CAN_SRN0INT)  void CAN_viSRN0(void)
{
	ubyte i = 0;
	ubyte len = 0;
	uword uwSRN0NodeHandler;
	uword uwSRN0ObjHandler;
	ubyte t_msg_no_ub =0;

	// USER CODE BEGIN (SRN0,2)

	// USER CODE END

	//   -----------------------------------------------------------------------
	//   Interrupts of CAN node 0
	//   -----------------------------------------------------------------------

	uwSRN0NodeHandler = CAN_NSR0;

	if (uwSRN0NodeHandler & 0x0020)               // if ALERT
	{
		if (uwSRN0NodeHandler & 0x0080)           // if BOFF
		{
			// Indicates when the CAN controller is in busoff state.

			// USER CODE BEGIN (SRN0_NODE0,1)
			CAN_NCR0 |= 0x0001;
			//t_can0_boff_stata_ub = 0x80;		  //CAN存在BUS OFF	  
			// USER CODE END
		}

		if (uwSRN0NodeHandler & 0x0040)           // if EWRN
		{
			// One of the error counters REC or TEC reached the
			// warning limit of 96.

			// USER CODE BEGIN (SRN0_NODE0,2)

			// USER CODE END
		}

		if (uwSRN0NodeHandler & 0x0100)           // if LLE
		{
			// A list length error has been detected during message
			// acceptance filtering. The number of elements in the list
			// that belongs to this CAN node differs from the list SIZE 
			// given in the list termination pointer

			CAN_NSR0      = 0x023F;        // reset LLE

			// USER CODE BEGIN (SRN0_NODE0,3)

			// USER CODE END
		}

		if (uwSRN0NodeHandler & 0x0200)           // if LOE
		{
			// A list object error has been detected during message
			// acceptance filtering. A message object with wrong LIST 
			// index entry in the Message Object Control Register has 
			// been detected

			CAN_NSR0      = 0x013F;        // reset LOE

			// USER CODE BEGIN (SRN0_NODE0,4)

			// USER CODE END
		}

		if (CAN_NCR0 & 0x0001)           // if INIT
		{
			// Bit INIT has been set by the MultiCAN

			// USER CODE BEGIN (SRN0_NODE0,5)

			// USER CODE END
		}

		CAN_NSR0      = 0x031F;          // reset ALERT

		// USER CODE BEGIN (SRN0_NODE0,6)

		// USER CODE END
	}

	if (uwSRN0NodeHandler & 0x0008)               // if TXOK
	{
		// Indicates that a message has been transmitted successfully
		// (error free and acknowledged by at least another node).

		CAN_NSR0      = 0x0337;          // reset TXOK

		// USER CODE BEGIN (SRN0_NODE0,7)

		// USER CODE END
	}

	if (uwSRN0NodeHandler & 0x0010)               // if RXOK
	{
		// Indicates that a message has been received successfully.

		CAN_NSR0      = 0x032F;          // reset RXOK

		// USER CODE BEGIN (SRN0_NODE0,8)

		// USER CODE END
	}


	CAN_MSIMASKH = 0x0000;          // set message index mask register
	CAN_MSIMASKL = 0xFFFF;

	while (CAN_MSID0 != 0x0020)
	{
		t_msg_no_ub = (ubyte)CAN_MSID0;
		if(t_msg_no_ub < 16)
		{
			uwSRN0ObjHandler = CAN_HWOBJ[t_msg_no_ub].uwMOCTRL;
			if(uwSRN0ObjHandler & MOSTAT_RXPND)          // if message object 32 receive interrupt
			{
				if(uwSRN0ObjHandler & MOSTAT_NEWDAT)       // if NEWDAT is set
				{
					if (uwSRN0ObjHandler & MOSTAT_MSGLST)    // if MSGLST is set
					{
					}
					else
					{
						len = (ubyte)((CAN_HWOBJ[t_msg_no_ub].uwMOFCRH & 0x0F00) >> 8);
						// The CAN controller has stored a new message into this object.
						for(i=0;i<len;i++)
						{
							rx_buf[i] = CAN_HWOBJ[t_msg_no_ub].ubData[i];
						}
						//Can0RcvdMsg_Handle(t_msg_no_ub);
						if((t_msg_no_ub==0)||(t_msg_no_ub==1)||(t_msg_no_ub==2)||(t_msg_no_ub==3))
						{
							if(t_msg_no_ub==0)
							{
								EAL_CAN_ReceiveMessage(CanID_Receive_Frame_1,len,rx_buf);
							}
							else if(t_msg_no_ub==1)
							{
								EAL_CAN_ReceiveMessage(CanID_Receive_Frame_2,len,rx_buf);
							}
							else if(t_msg_no_ub==2)
							{
								EAL_CAN_ReceiveMessage(CanID_Receive_Frame_3,len,rx_buf);
							}
							else if(t_msg_no_ub==3)
							{
								EAL_CAN_ReceiveMessage(CanID_Receive_Frame_4,len,rx_buf);
							}
							#if _Can_Baud_Self
							if(Can0BaudChangeIngFlag == 0)
							{
								if(Can0BaudMatchSuccFlag == 0)
								{
									Can0BaudMatchSuccFlag = 1;
									CAN_NCR0 = CAN_NCR0 | 0x0010;
									CAN_NCR0 = 0x0041;
									CAN_NCR0 = 0; // reset INIT and CCE
								}
							}
							#endif
						}
						
					}
				 }
				 CAN_HWOBJ[t_msg_no_ub].uwMOCTRL = MOSTAT_RST_MNR;            // reset MSGLST + NEWDAT + RXPND
			}  // End of RXPND32
		}
		else
		{
			uwSRN0ObjHandler = CAN_HWOBJ[t_msg_no_ub].uwMOCTRL;
			if(uwSRN0ObjHandler & MOSTAT_TXPND)                      // if message object 31 transmit interrupt
			{
				// The transmission of the last message object
				// was successful.
				// USER CODE BEGIN (SRN0_OBJ31,6)
				//CAN0_SendConfirm(t_msg_no_ub);
				// USER CODE END
				CAN_HWOBJ[t_msg_no_ub].uwMOCTRL = MOSTAT_RST_NT;               // reset NEWDAT + TXPND
			 }  // End of TXPND31
		}
		if(t_msg_no_ub < 16)
		{
				CAN_MSPND0H = ~(uword) 0x0000; // reset PND bit
				CAN_MSPND0L = ~(uword) (0x0001<<t_msg_no_ub);
		}
		else if(t_msg_no_ub < 32)
		{
				CAN_MSPND0H = ~(uword)(0x0001<<(t_msg_no_ub-16)) ; // reset PND bit
				CAN_MSPND0L = ~(uword)0x0000;
		}
	}  // end of while CAN_MSID
}



u8 GetCanSendRst(void)
{
	if(CansendSucFlag == 1)
	{
		CansendSucFlag = 0;
		return 1;
	}
	else
	{
	  return 0;
	}
}



