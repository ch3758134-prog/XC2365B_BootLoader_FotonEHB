//****************************************************************************
// @Module        Analog / Digital Converter (ADC1)
// @Filename      ADC1.c
// @Project       XC2365B.dav
//----------------------------------------------------------------------------
// @Controller    Infineon XC2365B-40F80
//
// @Compiler      TASKING VX-toolset
//
// @Codegenerator 2.0
//
// @Description   This file contains functions that use the ADC1 module.
//
//----------------------------------------------------------------------------
// @Date          2021/9/8 15:12:41
//
//****************************************************************************

// USER CODE BEGIN (ADC1_General,1)

// USER CODE END



//****************************************************************************
// @Project Includes
//****************************************************************************

#include "MAIN.h"


// USER CODE BEGIN (ADC1_General,2)

// USER CODE END


//****************************************************************************
// @Macros
//****************************************************************************

// USER CODE BEGIN (ADC1_General,3)

// USER CODE END


//****************************************************************************
// @Defines
//****************************************************************************

// USER CODE BEGIN (ADC1_General,4)

// USER CODE END


//****************************************************************************
// @Typedefs
//****************************************************************************

// USER CODE BEGIN (ADC1_General,5)

// USER CODE END


//****************************************************************************
// @Imported Global Variables
//****************************************************************************

// USER CODE BEGIN (ADC1_General,6)

// USER CODE END


//****************************************************************************
// @Global Variables
//****************************************************************************

// USER CODE BEGIN (ADC1_General,7)

// USER CODE END


//****************************************************************************
// @External Prototypes
//****************************************************************************

// USER CODE BEGIN (ADC1_General,8)

// USER CODE END


//****************************************************************************
// @Prototypes Of Local Functions
//****************************************************************************

// USER CODE BEGIN (ADC1_General,9)

// USER CODE END


//****************************************************************************
// @Function      void ADC1_vInit(void) 
//
//----------------------------------------------------------------------------
// @Description   This is the initialization function of the ADC function 
//                library. It is assumed that the SFRs used by this library 
//                are in reset state. 
//                
//                Following SFR fields will be initialized:
//                GLOBCTR  - Global Control
//                RSPR0    - Priority and Arbitration Register
//                ASENR    - Arbitration slot enable register
//                CHCTRx   - Channel Control Register x
//                RCRx     - Result Control Register x
//                KSCFG    - Module configuration Register
//                INPCR    - Input class Registers
//                CHINPRx  - Channel Interrupt register
//                EVINPRx  - Event Interrupt register
//                SYNCTR   - Synchronisation control register
//                LCBRx    - Limit check boundary register
//                PISEL    - Port input selection
//                QMR0     - Sequential 0 mode register
//                CRMR1    - Parallel mode register
//                QMR2     - Sequential 2 mode register
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2021/9/8
//
//****************************************************************************

// USER CODE BEGIN (ADC1_Init,1)

// USER CODE END

void ADC1_vInit(void)
{
  volatile unsigned int uwTemp;

  // USER CODE BEGIN (ADC1_Init,2)

  // USER CODE END

  ///  -----------------------------------------------------------------------
  ///  Configuration of ADC0 kernel configuration register:
  ///  -----------------------------------------------------------------------

  ADC0_KSCFG     =  0x0003;      // load ADC0 kernel configuration register

  ///  - the ADC module clock is enabled
  ///  - the ADC module clock = 80.00 MHz

  uwTemp         =  ADC0_KSCFG;  // dummy read to avoid pipeline effects

  ///  -----------------------------------------------------------------------
  ///  Configure global control register:
  ///  -----------------------------------------------------------------------
  ///  --- Conversion Timing -----------------
  ///  - Conversion time (CTC) = 00.85 us
  ///  - Analog clock is 1/4th of module clock and digital clock is 1/1 times 
  ///  of module clock

  ///  - the arbitration started by pending conversion request is selected

  ADC1_GLOBCTR   =  0x8003;      // load global control register

  ///  -----------------------------------------------------------------------
  ///  Configuration of Arbitration Slot enable register and also the Source 
  ///  Priority register:
  ///  -----------------------------------------------------------------------
  ///  - Arbitration Slot 0 is enabled
  ///  - Arbitration Slot 1 is disabled
  ///  - Arbitration Slot 2 is disabled
  ///  - the priority of request source 0 is low
  ///  - the wait-for-start mode is selected for source 0
  ///  - the priority of request source 1 is low
  ///  - the wait-for-start mode is selected for source 1
  ///  - the priority of request source 2 is low
  ///  - the wait-for-start mode is selected for source 2

  ADC1_ASENR     =  0x0001;      // load Arbitration Slot enable register

  ADC1_RSPR0     =  0x0000;      // load Priority and Arbitration register

  ///  -----------------------------------------------------------------------
  ///  Configuration of Channel Control Registers:
  ///  -----------------------------------------------------------------------
  ///  Configuration of Channel 4
  ///  - the result register0 is selected
  ///  - the limit check 0 is selected
  ///  - the reference voltage selected is Standard Voltage (Varef)
  ///  - the input class selected is Input Class 1
  ///  - LCBR0 is selected as upper boundary
  ///  - LCBR1 is selected as lower boundary

  ADC1_CHCTR4    =  0x0004;      // load channel control register

  ///  Configuration of Channel 5
  ///  - the result register1 is selected
  ///  - the limit check 0 is selected
  ///  - the reference voltage selected is Standard Voltage (Varef)
  ///  - the input class selected is Input Class 1
  ///  - LCBR0 is selected as upper boundary
  ///  - LCBR1 is selected as lower boundary

  ADC1_CHCTR5    =  0x1004;      // load channel control register

  ///  Configuration of Channel 6
  ///  - the result register2 is selected
  ///  - the limit check 0 is selected
  ///  - the reference voltage selected is Standard Voltage (Varef)
  ///  - the input class selected is Input Class 1
  ///  - LCBR0 is selected as upper boundary
  ///  - LCBR1 is selected as lower boundary

  ADC1_CHCTR6    =  0x2004;      // load channel control register

  ///  -----------------------------------------------------------------------
  ///  Configuration of Sample Time and Resolution:
  ///  -----------------------------------------------------------------------

  ///  10 bit resolution selected

  ADC1_INPCR0    =  0x0000;      // load input class0 register

  ///  10 bit resolution selected

  ADC1_INPCR1    =  0x0000;      // load input class1 register

  ///  -----------------------------------------------------------------------
  ///  Configuration of Result Control Registers:
  ///  -----------------------------------------------------------------------
  ///  Configuration of Result Control Register 0
  ///  - the data reduction filter is disabled
  ///  - the event interrupt is disabled
  ///  - the wait-for-read mode is disabled
  ///  - the FIFO functionality is enabled

  ADC1_RCR0      =  0x0020;      // load result control register 0

  ///  Configuration of Result Control Register 1
  ///  - the data reduction filter is disabled
  ///  - the event interrupt is disabled
  ///  - the wait-for-read mode is disabled
  ///  - the FIFO functionality is enabled

  ADC1_RCR1      =  0x0020;      // load result control register 1

  ///  Configuration of Result Control Register 2
  ///  - the data reduction filter is disabled
  ///  - the event interrupt is disabled
  ///  - the wait-for-read mode is disabled
  ///  - the FIFO functionality is enabled

  ADC1_RCR2      =  0x0020;      // load result control register 2

  ///  Configuration of Result Control Register 3
  ///  - the data reduction filter is disabled
  ///  - the event interrupt is disabled
  ///  - the wait-for-read mode is disabled
  ///  - the FIFO functionality is enabled

  ADC1_RCR3      =  0x0020;      // load result control register 3

  ///  Configuration of Result Control Register 4
  ///  - the data reduction filter is disabled
  ///  - the event interrupt is disabled
  ///  - the wait-for-read mode is disabled
  ///  - the FIFO functionality is enabled

  ADC1_RCR4      =  0x0020;      // load result control register 4

  ///  Configuration of Result Control Register 5
  ///  - the data reduction filter is disabled
  ///  - the event interrupt is disabled
  ///  - the wait-for-read mode is disabled
  ///  - the FIFO functionality is enabled

  ADC1_RCR5      =  0x0020;      // load result control register 5

  ///  Configuration of Result Control Register 6
  ///  - the data reduction filter is disabled
  ///  - the event interrupt is disabled
  ///  - the wait-for-read mode is disabled
  ///  - the FIFO functionality is enabled

  ADC1_RCR6      =  0x0020;      // load result control register 6

  ///  Configuration of Result Control Register 7
  ///  - the data reduction filter is disabled
  ///  - the event interrupt is disabled
  ///  - the wait-for-read mode is disabled
  ///  - the FIFO functionality is enabled

  ADC1_RCR7      =  0x0020;      // load result control register 7

  ///  -----------------------------------------------------------------------
  ///  Configuration of Channel Interrupt Node Pointer Register:
  ///  -----------------------------------------------------------------------

  ADC1_CHINPR0   =  0x0000;      // load channel interrupt node pointer 
                                 // register

  ///  - the SR0 line become activated if channel 4 interrupt is generated
  ///  - the SR0 line become activated if channel 5 interrupt is generated
  ///  - the SR0 line become activated if channel 6 interrupt is generated

  ADC1_CHINPR4   =  0x0000;      // load channel interrupt node pointer 
                                 // register

  ///  -----------------------------------------------------------------------
  ///  Configuration of Event Interrupt Node Pointer Register for Source 
  ///  Interrupts:
  ///  -----------------------------------------------------------------------
  ///  - the SR 0 line become activated if the event 0 interrupt is generated
  ///  - the SR 0 line become activated if the event 1 interrupt is generated
  ///  - the SR 0 line become activated if the event 2 interrupt is generated

  ADC1_EVINPR0   =  0x0000;      // load event interrupt set flag register 

  ///  -----------------------------------------------------------------------
  ///  Configuration of Event Interrupt Node Pointer Register for Result 
  ///  Interrupts:
  ///  -----------------------------------------------------------------------

  ADC1_EVINPR8   =  0x0000;      // load event interrupt set flag register 


  ADC1_EVINPR12  =  0x0000;      // load event interrupt set flag register 

  ///  -----------------------------------------------------------------------
  ///  Configuration of Service Request Nodes 0 - 3 :
  ///  -----------------------------------------------------------------------

  ///  -----------------------------------------------------------------------
  ///  Configuration of Limit Check Boundary:
  ///  -----------------------------------------------------------------------

  ADC1_LCBR0     =  0x0198;      // load limit check boundary register 0

  ADC1_LCBR1     =  0x0E64;      // load limit check boundary register 1

  ADC1_LCBR2     =  0x0554;      // load limit check boundary register 2

  ADC1_LCBR3     =  0x0AA8;      // load limit check boundary register 3

  ///  -----------------------------------------------------------------------
  ///  Configuration of Gating source and External Trigger Control:
  ///  -----------------------------------------------------------------------
  ///  - No Gating source selected for Arbitration Source 0

  ///  - the trigger input selection is not enabled for source 0

  ADC1_RSIR0     =  0x0000;      // load external trigger control register 
                                 // for Request Source 0

  ///  - No Gating source selected for Arbitration Source 1

  ///  - the trigger input TRSEL selection is not enabled for Source 1

  ADC1_RSIR1     =  0x0000;      // load external trigger control register 
                                 // for Request Source 1

  ///  - No Gating source selected for Arbitration Source 2

  ///  - the trigger input TRSEL selection is not enabled for Source 2

  ADC1_RSIR2     =  0x0000;      // load external trigger control register 
                                 // for Request Source 2

  ///  -----------------------------------------------------------------------
  ///  Configuration of Conversion Queue Mode Register:Sequential Source 0
  ///  -----------------------------------------------------------------------
  ///  - the gating line is permanently Enabled
  ///  - the external trigger is disabled

  ADC1_QMR0      =  0x0001;      // load queue mode register

  ///  -----------------------------------------------------------------------
  ///  Configuration of Conversion Queue Mode Register:Sequential Source 2
  ///  -----------------------------------------------------------------------
  ///  - the gating line is permanently Disabled
  ///  - the external trigger is disabled

  ADC1_QMR2      =  0x0000;      // load queue mode register

  ///  -----------------------------------------------------------------------
  ///  Configuration of Conversion Request Mode Registers:Parallel Source 
  ///  -----------------------------------------------------------------------
  ///  - the gating line is permanently Disabled
  ///  - the external trigger is disabled
  ///  - the source interrupt is disabled
  ///  - the autoscan functionality is disabled

  ADC1_CRMR1     =  0x0000;      // load conversion request mode register 1

  ///  -----------------------------------------------------------------------
  ///  Configuration of Synchronisation Registers:
  ///  -----------------------------------------------------------------------
  ///  - ADC1 is master 

  ADC1_SYNCTR   |=  0x0010;      // Synchronisation register

  P15_DIDIS      =  0x0070;      // Port 15 Digital input disable register

  ADC1_GLOBCTR  |=  0x0300;      // turn on Analog part


  // USER CODE BEGIN (ADC1_Init,3)

  // USER CODE END

} //  End of function ADC1_vInit


//****************************************************************************
// @Function      void ADC1_vStartSeq0ReqChNum(ubyte ubExtTrg, ubyte 
//                ubEnIntr, ubyte ubRFill, ubyte ubChannelNum) 
//
//----------------------------------------------------------------------------
// @Description   This function starts the conversion of the requested 
//                channel.
//                NOTE -
//                Before passing ubEnIntr argument as 1,make sure that Seq 0 
//                source interrupt is enabled.
//                External Trigger -> 0,Indicates software trigger 
//                (Conversion starts once this function is executed)
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    ubExtTrg: 
//                External Trigger : defines external trigger.
// @Parameters    ubEnIntr: 
//                Enable Source Interrupt : defines source interrupt
// @Parameters    ubRFill: 
//                Refill : defines the refill
// @Parameters    ubChannelNum: 
//                Channel number : Name of the Request Channel Number (0 - 
//                7)- see macros defined in the header file
//
//----------------------------------------------------------------------------
// @Date          2021/9/8
//
//****************************************************************************

void ADC1_vStartSeq0ReqChNum(ubyte ubExtTrg, ubyte ubEnIntr, ubyte ubRFill, ubyte ubChannelNum)
{

    uword uwVal = 0;
    if (ubExtTrg == 1)
    {
        uwVal = 0x0080;
    }
    if (ubEnIntr == 1)
    {
        uwVal = uwVal + 0x0040;
    }
    if (ubRFill == 1)
    {
        uwVal = uwVal + 0x0020;
    }
    uwVal = uwVal + (ubChannelNum & 0x001f);

   ADC1_QINR0 = uwVal; // requested channel 

} //  End of function ADC1_vStartSeq0ReqChNum


//****************************************************************************
// @Function      void ADC1_vStartSeq2ReqChNum(ubyte ubExtTrg, ubyte 
//                ubEnIntr, ubyte ubRFill, ubyte ubChannelNum) 
//
//----------------------------------------------------------------------------
// @Description   This function starts the conversion of the requested 
//                channel.
//                NOTE -
//                Before passing ubEnIntr argument as 1,make sure that Seq 2 
//                source interrupt is enabled.
//                External Trigger -> 0,Indicates software trigger 
//                (Conversion starts once this function is executed)
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    ubExtTrg: 
//                External Trigger : defines external trigger.
// @Parameters    ubEnIntr: 
//                Enable Source Interrupt : defines source interrupt
// @Parameters    ubRFill: 
//                Refill : defines the refill
// @Parameters    ubChannelNum: 
//                Channel number : Name of the Request Channel Number (0 - 
//                7)- see macros defined in the header file
//
//----------------------------------------------------------------------------
// @Date          2021/9/8
//
//****************************************************************************

void ADC1_vStartSeq2ReqChNum(ubyte ubExtTrg, ubyte ubEnIntr, ubyte ubRFill, ubyte ubChannelNum)
{

    uword uwVal = 0;
    if (ubExtTrg == 1)
    {
        uwVal = 0x0080;
    }
    if (ubEnIntr == 1)
    {
        uwVal = uwVal + 0x0040;
    }
    if (ubRFill == 1)
    {
        uwVal = uwVal + 0x0020;
    }
    uwVal = uwVal + (ubChannelNum & 0x001f);

  ADC1_QINR2 = uwVal; // requested channel 

} //  End of function ADC1_vStartSeq2ReqChNum


//****************************************************************************
// @Function      void ADC1_vStartParReqChNum(uword uwChannelNum) 
//
//----------------------------------------------------------------------------
// @Description   This function starts conversion request of analog 
//                channel.The possible values for the request channels are: 
//                Bit 0 = 1   ->  analog channel  0 is requested for 
//                conversion 
//                Bit 4 = 1   ->  analog channel  4 is requested for 
//                conversion 
//                Bit 8 = 1   ->  analog channel  8 is requested for 
//                conversion 
//                Bit 12 = 1  ->  analog channel 12 is requested for 
//                conversion 
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    uwChannelNum: 
//                ChannelNumber : defines the channel number for parallel 
//                source to start conversion
//
//----------------------------------------------------------------------------
// @Date          2021/9/8
//
//****************************************************************************

void ADC1_vStartParReqChNum(uword uwChannelNum)
{

   ADC1_CRCR1 |= uwChannelNum; // requested channel

} //  End of function ADC1_vStartParReqChNum


//****************************************************************************
// @Function      void ADC1_vClearPendingBits(ubyte ubSourceNum) 
//
//----------------------------------------------------------------------------
// @Description   This function clears all the pending requests for the 
//                corresponding source.
//                ubSourceNum -> ADC1_SOURCE_0,indicates seq 0 source
//                ubSourceNum -> ADC1_SOURCE_1,indicates Parallel source
//                ubSourceNum -> ADC1_SOURCE_2,indicates seq 2 source
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    ubSourceNum: 
//                SourceNumber : Source Number for which pending bits have to 
//                be cleared.
//
//----------------------------------------------------------------------------
// @Date          2021/9/8
//
//****************************************************************************

void ADC1_vClearPendingBits(ubyte ubSourceNum)
{

      if(ubSourceNum == 0) 
      {
         ADC1_QMR0 |= 0x0100; // Clear sequential source 0 pending bits 

      }
      else if(ubSourceNum == 1) 
      {
         ADC1_CRMR1 |= 0x0100; // Clear parallel source pending bits 

      }
      else
      {
         ADC1_QMR2 |= 0x0100; // Clear sequential source 2 pending bits 

      }

} //  End of function ADC1_vClearPendingBits

//****************************************************************************
// @Function      void ADC1_vAliasChNum(ubyte ubAliasChNum, ubyte ubReqChNum) 
//
//----------------------------------------------------------------------------
// @Description   This function assigns attributes of channel0 or channel1 to 
//                the requested channel
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    ubAliasChNum: 
//                AliasChNum: defines the Alias channel number (Ch0 and Ch1)
// @Parameters    ubReqChNum: 
//                ReqChNum: defines the channel number to be aliased
//
//----------------------------------------------------------------------------
// @Date          2021/9/8
//
//****************************************************************************

void ADC1_vAliasChNum(ubyte ubAliasChNum, ubyte ubReqChNum)
{

      if(ubAliasChNum == 0) 
      {
         ADC1_ALR0 = (ADC1_ALR0 & (0xff00)) | (uword)ubReqChNum; // updates requested channel to ALIAS 0 bit field 

      }
      else if(ubAliasChNum == 1) 
      {
         ADC1_ALR0 = (ADC1_ALR0 & (0x00ff)) | ((uword)ubReqChNum << 8); // updates requested channel to ALIAS 1 bit field 

      }
      else
      {
          //Do nothing 

      }

} //  End of function ADC1_vAliasChNum

//****************************************************************************
// @Function      void ADC1_vSeqSoftTrigger(ubyte ubSrc) 
//
//----------------------------------------------------------------------------
// @Description   This function sets TREV bit for the requested sequential 
//                source in the register QMRx.
//                It is applicable only when sequential source conversion 
//                request API is called with 'ubExtTrg' parameter set to '1'.
//                This API helps in triggering (software) all the sequential 
//                conversion requests which are waiting for external hardware 
//                trigger to occur.
//                Ex- ubSrc = ADC1_SOURCE_0,for sequential source 0
//                    ubSrc = ADC1_SOURCE_2,for sequential source 2
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    ubSrc: 
//                ubSrc: defines the sequential source number
//
//----------------------------------------------------------------------------
// @Date          2021/9/8
//
//****************************************************************************

void ADC1_vSeqSoftTrigger(ubyte ubSrc)
{

      if(ubSrc == 0) // sequential source 0
      {
         while(!(ADC1_QSR0 & 0x0020))  //Do until queue is empty
         {
            ADC1_QMR0 |= 0x0200; // software trigger event 
         }

      }

      else if(ubSrc == 2) //sequential source 2
      {
         while(!(ADC1_QSR2 & 0x0020))  //Do until queue is empty
         {
            ADC1_QMR2 |= 0x0200; // software trigger event 
         }

      }

      else
      {
          //Do nothing 

      }

} //  End of function ADC1_vSeqSoftTrigger



// USER CODE BEGIN (ADC1_General,10)

// USER CODE END

