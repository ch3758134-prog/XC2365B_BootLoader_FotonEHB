//****************************************************************************
// @Module        Analog / Digital Converter  (ADC0)
// @Filename      ADC0.h
// @Project       abs12v.dav
//----------------------------------------------------------------------------
// @Controller    Infineon XC2331D-20F66L
//
// @Compiler      TASKING VX-toolset
//
// @Codegenerator 1.0
//
// @Description   This file contains all function prototypes and macros for 
//                the ADC0 module.
//
//----------------------------------------------------------------------------
// @Date          2021/3/2 14:08:06
//
//****************************************************************************

// USER CODE BEGIN (ADC0_Header,1)

// USER CODE END


#ifndef _ADC0_H_

#define _ADC0_H_

//****************************************************************************
// @Project Includes
//****************************************************************************

// USER CODE BEGIN (ADC0_Header,2)

// USER CODE END



//****************************************************************************
// @Macros
//****************************************************************************

// USER CODE BEGIN (ADC0_Header,3)

// USER CODE END


//****************************************************************************
// @Defines
//****************************************************************************

//   This parameter identifies ADC0 analog channel 0
#define ADC0_ANA_0 0

//   This parameter identifies ADC0 analog channel 1
#define ADC0_ANA_1 1

//   This parameter identifies ADC0 analog channel 2
#define ADC0_ANA_2 2

//   This parameter identifies ADC0 analog channel 3
#define ADC0_ANA_3 3

//   This parameter identifies ADC0 analog channel 4
#define ADC0_ANA_4 4

//   This parameter identifies ADC0 analog channel 5
#define ADC0_ANA_5 5

//   This parameter identifies ADC0 analog channel 6
#define ADC0_ANA_6 6

//   This parameter identifies ADC0 analog channel 7
#define ADC0_ANA_7 7

//   This parameter identifies ADC0 analog channel 8
#define ADC0_ANA_8 8

//   This parameter identifies ADC0 analog channel 9
#define ADC0_ANA_9 9

//   This parameter identifies ADC0 analog channel 10
#define ADC0_ANA_10 10

//   This parameter identifies ADC0 analog channel 11
#define ADC0_ANA_11 11

//   This parameter identifies ADC0 analog channel 12
#define ADC0_ANA_12 12

//   This parameter identifies ADC0 analog channel 13
#define ADC0_ANA_13 13

//   This parameter identifies ADC0 analog channel 14
#define ADC0_ANA_14 14

//   This parameter identifies ADC0 analog channel 15
#define ADC0_ANA_15 15

//   This parameter identifies ADC0 -Source 0
#define ADC0_SOURCE_0 0

//   This parameter identifies ADC0 -Source 1
#define ADC0_SOURCE_1 1

//   This parameter identifies ADC0 -Source 2
#define ADC0_SOURCE_2 2


// USER CODE BEGIN (ADC0_Header,4)

// USER CODE END


//****************************************************************************
// @Typedefs
//****************************************************************************


// USER CODE BEGIN (ADC0_Header,5)

// USER CODE END


//****************************************************************************
// @Imported Global Variables
//****************************************************************************

// USER CODE BEGIN (ADC0_Header,6)

// USER CODE END


//****************************************************************************
// @Global Variables
//****************************************************************************

// USER CODE BEGIN (ADC0_Header,7)

// USER CODE END


//****************************************************************************
// @Prototypes Of Global Functions
//****************************************************************************

void ADC0_vInit(void);
void ADC0_vStartSeq0ReqChNum(ubyte ubExtTrg, ubyte ubEnIntr, ubyte ubRFill, ubyte ubChannelNum);
void ADC0_vStartSeq2ReqChNum(ubyte ubExtTrg, ubyte ubEnIntr, ubyte ubRFill, ubyte ubChannelNum);
void ADC0_vClearPendingBits(ubyte ubSourceNum);
void ADC0_vStartParReqChNum(uword uwChannelNum);
void ADC0_vAliasChNum(ubyte ubAliasChNum, ubyte ubReqChNum);
void ADC0_vSeqSoftTrigger(ubyte ubSrc);


// USER CODE BEGIN (ADC0_Header,8)

// USER CODE END


//****************************************************************************
// @Macro         void ADC0_vSetLoadEvent()
//
//----------------------------------------------------------------------------
// @Description   This macro sets software load event for parallel source
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2021/3/2
//
//****************************************************************************

#define ADC0_vSetLoadEvent()  (ADC0_CRMR1 |= 0x0200)

//****************************************************************************
// @Macro         uword ADC0_uwBusy()
//
//----------------------------------------------------------------------------
// @Description   This macro checks the conversion state of the current ADC
//                channel by examination of the busy flag (BUSY).It returns
//                '1' while a conversion is running.
//
//----------------------------------------------------------------------------
// @Returnvalue   Returns a 1 if A/D converter is active, else 0
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2021/3/2
//
//****************************************************************************

#define ADC0_uwBusy()  (ADC0_GLOBSTR & 0x0001)

//****************************************************************************
// @Macro         void ADC0_vSetSeq2QueueFlush()
//
//----------------------------------------------------------------------------
// @Description   This macro Flushes the Sequential source 2 Queue
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2021/3/2
//
//****************************************************************************

#define ADC0_vSetSeq2QueueFlush()  (ADC0_QMR2 |= 0x0400)

//****************************************************************************
// @Macro         uword ADC0_uwGetSeq2QueueEmpty()
//
//----------------------------------------------------------------------------
// @Description   This macro checks whether Sequential source 2 Queue depth
//                is empty or not
//
//----------------------------------------------------------------------------
// @Returnvalue   Returns '1' if sequential 2 queue is empty, else '0'
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2021/3/2
//
//****************************************************************************

#define ADC0_uwGetSeq2QueueEmpty()  ((ADC0_QSR2 & 0x0020) >> 5)

//****************************************************************************
// @Macro         uword ADC0_uwGetResultData(RegNum)
//
//----------------------------------------------------------------------------
// @Description   This macro returns the left aligned, 10-bit result data of 
//                the last conversion from requested result register
//                Ex- RegNum = RESULT_REG_0,for Result register 0
//                    RegNum = RESULT_REG_2,for Result register 2
//                  - For 8 bit resolution user has to right shift the result
//                    by 2 bits as shown below
//                    uwResult = ADC0_uwGetResultData(RESULT_REG_0);
//                    uwResult >>= 2;
//                NOTE -
//                If this macro is called before ADC0_uwGetResultChNum macro 
//                for the same result register then channel information will 
//                be lost.So always call ADC0_uwGetResultChNum macro before 
//                this macro if channel information is required.
//
//----------------------------------------------------------------------------
// @Returnvalue   Returns result data from requested result register
//
//----------------------------------------------------------------------------
// @Parameters    RegNum:
//                RegNum: defines the result register number
//
//----------------------------------------------------------------------------
// @Date          2021/3/2
//
//****************************************************************************

#define ADC0_uwGetResultData(RegNum)  (ADC0_uwGetResultData_##RegNum)
#define ADC0_uwGetResultData_RESULT_REG_0 ((ADC0_RCR0 & 0x1000) ? ((ADC0_RESR0 & 0x0fff) >> 2) : 0)

//****************************************************************************
// @Macro         ubyte ADC0_ubGetResultChNum(RegNum)
//
//----------------------------------------------------------------------------
// @Description   This macro returns channel number from requested result
//                register
//                Ex- RegNum = RESULT_REG_0,for Result register 0
//                    RegNum = RESULT_REG_2,for Result register 2
//                NOTE -
//                If only channel information is required then make sure that
//                you call ADC0_vClearValidBit macro after reading the
//                channel number.
//
//----------------------------------------------------------------------------
// @Returnvalue   Returns channel number from requested result register
//
//----------------------------------------------------------------------------
// @Parameters    RegNum:
//                RegNum: defines the result register number
//
//----------------------------------------------------------------------------
// @Date          2021/3/2
//
//****************************************************************************

#define ADC0_ubGetResultChNum(RegNum)  (ADC0_ubGetResultChNum_##RegNum)
#define ADC0_ubGetResultChNum_RESULT_REG_0 ((ADC0_RCR0 & 0x1000) ? ((ADC0_RESRV0 & 0xf000) >> 12) : 0)

//****************************************************************************
// @Macro         uword ADC0_uwResultValid(RegNum)
//
//----------------------------------------------------------------------------
// @Description   This macro indicates that the contents of the result
//                register x is valid or not valid.
//
//----------------------------------------------------------------------------
// @Returnvalue   1 for valid and 0 for not valid
//
//----------------------------------------------------------------------------
// @Parameters    RegNum:
//                RegNum: defines the result register number
//
//----------------------------------------------------------------------------
// @Date          2021/3/2
//
//****************************************************************************

#define ADC0_uwResultValid(RegNum)  (ADC0_uwResultValid_##RegNum)
#define ADC0_uwResultValid_RESULT_REG_0 ((ADC0_RCR0 & 0x1000) && 0x1000) 

//****************************************************************************
// @Macro         ubyte ADC0_ubGetResultStatusChNum()
//
//----------------------------------------------------------------------------
// @Description   This macro returns the channel number of latest result
//                register(view without extension 'V') that has been read out.
//
//                NOTE : This macro has to be called only after reading the
//                channel Result data.
//
//----------------------------------------------------------------------------
// @Returnvalue   Channel number
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2021/3/2
//
//****************************************************************************

#define ADC0_ubGetResultStatusChNum()  ( ADC0_RSSR & 0x001F )
//****************************************************************************
// @Macro         void ADC0_vClearValidBit(RegNum)
//
//----------------------------------------------------------------------------
// @Description   This macro clears valid bit flag for the requested result
//                register
//                Ex- RegNum = RESULT_REG_0,for Result register 0
//                    RegNum = RESULT_REG_2,for Result register 2
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    RegNum:
//                RegNum: defines the result register number
//
//----------------------------------------------------------------------------
// @Date          2021/3/2
//
//****************************************************************************

#define ADC0_vClearValidBit(RegNum)  (ADC0_vClearValidBit_##RegNum)
#define ADC0_vClearValidBit_RESULT_REG_0 (ADC0_VFR = 0x0001)

//****************************************************************************
// @Interrupt Vectors
//****************************************************************************


// USER CODE BEGIN (ADC0_Header,9)

// USER CODE END


#endif  // ifndef _ADC0_H_
