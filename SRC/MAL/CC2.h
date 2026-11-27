//****************************************************************************
// @Module        Capture / Compare Unit 2 (CAPCOM2)
// @Filename      CC2.h
// @Project       HP_ABS90.dav
//----------------------------------------------------------------------------
// @Controller    Infineon XC2331D-20F66L
//
// @Compiler      Keil
//
// @Codegenerator 1.2
//
// @Description   This file contains all function prototypes and macros for 
//                the CC2 module.
//
//----------------------------------------------------------------------------
// @Date          2017-11-22 14:49:44
//
//****************************************************************************

// USER CODE BEGIN (CC2_Header,1)

// USER CODE END



#ifndef _CC2_H_
#define _CC2_H_

//****************************************************************************
// @Project Includes
//****************************************************************************

// USER CODE BEGIN (CC2_Header,2)

// USER CODE END


//****************************************************************************
// @Macros
//****************************************************************************

// USER CODE BEGIN (CC2_Header,3)

// USER CODE END


//****************************************************************************
// @Defines
//****************************************************************************

//   This parameter identifies CAPCOM2 timer 7
#define CC2_TIMER_7 7

//   This parameter identifies CAPCOM2 timer 8
#define CC2_TIMER_8 8

//   This parameter identifies CAPCOM2 channel 19
#define CC2_CC_19 19

//   This parameter identifies CAPCOM2 channel 20
#define CC2_CC_20 20

//   This parameter identifies CAPCOM2 channel 21
#define CC2_CC_21 21

//   This parameter identifies CAPCOM2 channel 22
#define CC2_CC_22 22

//   This parameter identifies CAPCOM2 channel 23
#define CC2_CC_23 23

// USER CODE BEGIN (CC2_Header,4)

// USER CODE END


//****************************************************************************
// @Typedefs
//****************************************************************************

// USER CODE BEGIN (CC2_Header,5)

// USER CODE END


//****************************************************************************
// @Imported Global Variables
//****************************************************************************

// USER CODE BEGIN (CC2_Header,6)

// USER CODE END


//****************************************************************************
// @Global Variables
//****************************************************************************

// USER CODE BEGIN (CC2_Header,7)

// USER CODE END


//****************************************************************************
// @Prototypes Of Global Functions
//****************************************************************************

void CC2_vInit(void);


// USER CODE BEGIN (CC2_Header,8)

// USER CODE END


//****************************************************************************
// @Macro         CC2_vStartTmr(TimerNr) 
//
//----------------------------------------------------------------------------
// @Description   This macro starts the selected CAPCOM2 timer. The timer 
//                continues counting from where it stopped. 
//                
//                The following definitions for TimerNr are available: 
//                CC2_TIMER_7
//                CC2_TIMER_8
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    TimerNr: 
//                Name of the CAPCOM2 timer to be started
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_vStartTmr(TimerNr) CC2_vStartTmr_##TimerNr()
#define CC2_vStartTmr_CC2_TIMER_7() CC2_T78CON_T7R = 1
#define CC2_vStartTmr_CC2_TIMER_8() CC2_T78CON_T8R = 1


//****************************************************************************
// @Macro         CC2_vStopTmr(TimerNr) 
//
//----------------------------------------------------------------------------
// @Description   This macro stops the selected CAPCOM2 timer. The content of 
//                the timer register remains unchanged. 
//                
//                The following definitions for TimerNr are available: 
//                CC2_TIMER_7
//                CC2_TIMER_8
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    TimerNr: 
//                Name of the CAPCOM2 timer to be stopped
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_vStopTmr(TimerNr) CC2_vStopTmr_##TimerNr()
#define CC2_vStopTmr_CC2_TIMER_7() CC2_T78CON_T7R = 0
#define CC2_vStopTmr_CC2_TIMER_8() CC2_T78CON_T8R = 0


//****************************************************************************
// @Macro         CC2_vClearTmr(TimerNr) 
//
//----------------------------------------------------------------------------
// @Description   This macro stops the selected CAPCOM2 timer and sets the 
//                timer register to 0. 
//                
//                The following definitions for TimerNr are available: 
//                CC2_TIMER_7
//                CC2_TIMER_8
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    TimerNr: 
//                Name of the CAPCOM2 timer to be cleared
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_vClearTmr(TimerNr) CC2_vClearTmr_##TimerNr()
#define CC2_vClearTmr_CC2_TIMER_7() CC2_T78CON_T7R = 0; CC2_T7 = 0x0000
#define CC2_vClearTmr_CC2_TIMER_8() CC2_T78CON_T8R = 0; CC2_T8 = 0x0000


//****************************************************************************
// @Macro         CC2_uwReadTmr(TimerNr) 
//
//----------------------------------------------------------------------------
// @Description   This macro returns the content of the CAPCOM2 timer. The 
//                timer is not stopped. CPU access to the timer register has 
//                a higher priority than a timer increment or a reload. 
//                
//                The following definitions for TimerNr are available: 
//                CC2_TIMER_7
//                CC2_TIMER_8
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   Current 16-bit value of the timer register
//
//----------------------------------------------------------------------------
// @Parameters    TimerNr: 
//                Name of the CAPCOM2 timer to be readed
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_uwReadTmr(TimerNr) CC2_uwReadTmr_##TimerNr()
#define CC2_uwReadTmr_CC2_TIMER_7() CC2_T7
#define CC2_uwReadTmr_CC2_TIMER_8() CC2_T8


//****************************************************************************
// @Macro         CC2_vLoadTmr(TimerNr, Value) 
//
//----------------------------------------------------------------------------
// @Description   This macro loads the timer register of the selected CAPCOM2 
//                timer with the requested value. The timer need not be 
//                stopped for this happen as a CPU access to the timer 
//                register has a higher priority than a timer increment or a 
//                reload. 
//                
//                The following definitions for TimerNr are available: 
//                CC2_TIMER_7
//                CC2_TIMER_8
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    TimerNr: 
//                Name of the CAPCOM2 timer to be loaded
// @Parameters    Value: 
//                16-bit Value with which the CAPCOM2 timer is to be loaded
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_vLoadTmr(TimerNr, Value) CC2_vLoadTmr_##TimerNr(Value)
#define CC2_vLoadTmr_CC2_TIMER_7(Value) CC2_T7 = Value
#define CC2_vLoadTmr_CC2_TIMER_8(Value) CC2_T8 = Value


//****************************************************************************
// @Macro         CC2_vSetReload(TimerNr, Value) 
//
//----------------------------------------------------------------------------
// @Description   This macro loads the reload register of the selected 
//                CAPCOM2 timer.
//                
//                The following definitions for TimerNr are available: 
//                CC2_TIMER_7
//                CC2_TIMER_8
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    TimerNr: 
//                Name of the CAPCOM2 timer to be used
// @Parameters    Value: 
//                16-bit Value with which the CAPCOM2 timer reload register 
//                is to be loaded
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_vSetReload(TimerNr, Value) CC2_vSetReload_##TimerNr(Value)
#define CC2_vSetReload_CC2_TIMER_7(Value) CC2_T7REL = Value
#define CC2_vSetReload_CC2_TIMER_8(Value) CC2_T8REL = Value


//****************************************************************************
// @Macro         CC2_vSetCCxReg(RegName, Value) 
//
//----------------------------------------------------------------------------
// @Description   This macro loads the selected CAPCOM2 register with the 
//                parameter Value. 
//                
//                The following definitions are available for RegName (only 
//                for enabled CAPCOM2 channels): 
//                CC2_CC_16 .. CC2_CC_31
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    RegName: 
//                Name of the CAPCOM2 channel to be loaded
// @Parameters    Value: 
//                16-bit Value with which the CAPCOM2 register is to be loaded
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_vSetCCxReg(RegName, Value) CC2_vSetCCxReg_##RegName(Value)
#define CC2_vSetCCxReg_CC2_CC_16(Value) CC2_CC16 = Value
#define CC2_vSetCCxReg_CC2_CC_17(Value) CC2_CC17 = Value
#define CC2_vSetCCxReg_CC2_CC_18(Value) CC2_CC18 = Value
#define CC2_vSetCCxReg_CC2_CC_19(Value) CC2_CC19 = Value
#define CC2_vSetCCxReg_CC2_CC_20(Value) CC2_CC20 = Value
#define CC2_vSetCCxReg_CC2_CC_21(Value) CC2_CC21 = Value
#define CC2_vSetCCxReg_CC2_CC_22(Value) CC2_CC22 = Value
#define CC2_vSetCCxReg_CC2_CC_23(Value) CC2_CC23 = Value
#define CC2_vSetCCxReg_CC2_CC_24(Value) CC2_CC24 = Value
#define CC2_vSetCCxReg_CC2_CC_25(Value) CC2_CC25 = Value
#define CC2_vSetCCxReg_CC2_CC_26(Value) CC2_CC26 = Value
#define CC2_vSetCCxReg_CC2_CC_27(Value) CC2_CC27 = Value
#define CC2_vSetCCxReg_CC2_CC_28(Value) CC2_CC28 = Value
#define CC2_vSetCCxReg_CC2_CC_29(Value) CC2_CC29 = Value
#define CC2_vSetCCxReg_CC2_CC_30(Value) CC2_CC30 = Value
#define CC2_vSetCCxReg_CC2_CC_31(Value) CC2_CC31 = Value


//****************************************************************************
// @Macro         CC2_uwGetCCxReg(RegName) 
//
//----------------------------------------------------------------------------
// @Description   This macro returns the content of the selected CAPCOM2 
//                register.
//                The following definitions are available for RegName (only 
//                for enabled CAPCOM2 channels): 
//                CC2_CC_16 .. CC2_CC_31
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   Current 16-bit value of the CAPCOM2 register
//
//----------------------------------------------------------------------------
// @Parameters    RegName: 
//                Name of the CAPCOM2 channel to be readed
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_uwGetCCxReg(RegName) CC2_uwGetCCxReg_##RegName()
#define CC2_uwGetCCxReg_CC2_CC_16() CC2_CC16
#define CC2_uwGetCCxReg_CC2_CC_17() CC2_CC17
#define CC2_uwGetCCxReg_CC2_CC_18() CC2_CC18
#define CC2_uwGetCCxReg_CC2_CC_19() CC2_CC19
#define CC2_uwGetCCxReg_CC2_CC_20() CC2_CC20
#define CC2_uwGetCCxReg_CC2_CC_21() CC2_CC21
#define CC2_uwGetCCxReg_CC2_CC_22() CC2_CC22
#define CC2_uwGetCCxReg_CC2_CC_23() CC2_CC23
#define CC2_uwGetCCxReg_CC2_CC_24() CC2_CC24
#define CC2_uwGetCCxReg_CC2_CC_25() CC2_CC25
#define CC2_uwGetCCxReg_CC2_CC_26() CC2_CC26
#define CC2_uwGetCCxReg_CC2_CC_27() CC2_CC27
#define CC2_uwGetCCxReg_CC2_CC_28() CC2_CC28
#define CC2_uwGetCCxReg_CC2_CC_29() CC2_CC29
#define CC2_uwGetCCxReg_CC2_CC_30() CC2_CC30
#define CC2_uwGetCCxReg_CC2_CC_31() CC2_CC31


//****************************************************************************
// @Macro         CC2_vEnableSingleEvent(Channel) 
//
//----------------------------------------------------------------------------
// @Description   This macro enables a single event for the selected CAPCOM2 
//                channel. Use this macro only for channels where the single 
//                event mode is enabled.
//                
//                The following definitions are available for Channel: 
//                CC2_CC_16 .. CC2_CC_31
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    Channel: 
//                Number of the CAPCOM2 channel
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_vEnableSingleEvent(Channel) CC2_vEnableSingleEvent_##Channel()
#define CC2_vEnableSingleEvent_CC2_CC_16() CC2_SEE |= ((uword)0x0001 << 0)
#define CC2_vEnableSingleEvent_CC2_CC_17() CC2_SEE |= ((uword)0x0001 << 1)
#define CC2_vEnableSingleEvent_CC2_CC_18() CC2_SEE |= ((uword)0x0001 << 2)
#define CC2_vEnableSingleEvent_CC2_CC_19() CC2_SEE |= ((uword)0x0001 << 3)
#define CC2_vEnableSingleEvent_CC2_CC_20() CC2_SEE |= ((uword)0x0001 << 4)
#define CC2_vEnableSingleEvent_CC2_CC_21() CC2_SEE |= ((uword)0x0001 << 5)
#define CC2_vEnableSingleEvent_CC2_CC_22() CC2_SEE |= ((uword)0x0001 << 6)
#define CC2_vEnableSingleEvent_CC2_CC_23() CC2_SEE |= ((uword)0x0001 << 7)
#define CC2_vEnableSingleEvent_CC2_CC_24() CC2_SEE |= ((uword)0x0001 << 8)
#define CC2_vEnableSingleEvent_CC2_CC_25() CC2_SEE |= ((uword)0x0001 << 9)
#define CC2_vEnableSingleEvent_CC2_CC_26() CC2_SEE |= ((uword)0x0001 << 10)
#define CC2_vEnableSingleEvent_CC2_CC_27() CC2_SEE |= ((uword)0x0001 << 11)
#define CC2_vEnableSingleEvent_CC2_CC_28() CC2_SEE |= ((uword)0x0001 << 12)
#define CC2_vEnableSingleEvent_CC2_CC_29() CC2_SEE |= ((uword)0x0001 << 13)
#define CC2_vEnableSingleEvent_CC2_CC_30() CC2_SEE |= ((uword)0x0001 << 14)
#define CC2_vEnableSingleEvent_CC2_CC_31() CC2_SEE |= ((uword)0x0001 << 15)


//****************************************************************************
// @Macro         CC2_vSelectDoubleRegisterCompareMode(Channel, Mode) 
//
//----------------------------------------------------------------------------
// @Description   This macro selects the double register mode for the 
//                selected CAPCOM2 channel. Use this macro only for channels 
//                where the double register compare mode is enabled.
//                
//                The following definitions are available for Channel: 
//                CC2_CC_24 .. CC2_CC_31
//                (see @Defines in header file)
//                
//                The following definitions are available for Mode: 
//                0 - mode is controlled via channel of bank 1
//                1 - mode is disabled
//                2 - mode is enabled
//                
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    Channel: 
//                Number of the CAPCOM2 channel
// @Parameters    Mode: 
//                Double register mode
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_vSelectDoubleRegisterCompareMode(Channel, Mode) CC2_vSelectDoubleRegisterCompareMode_##Channel(Mode)
#define CC2_vSelectDoubleRegisterCompareMode_CC2_CC_24(Mode) CC2_DRM = (CC2_DRM & ~(uword)0x0003) | (Mode)
#define CC2_vSelectDoubleRegisterCompareMode_CC2_CC_25(Mode) CC2_DRM = (CC2_DRM & ~(uword)0x000C) | (Mode << 2)
#define CC2_vSelectDoubleRegisterCompareMode_CC2_CC_26(Mode) CC2_DRM = (CC2_DRM & ~(uword)0x0030) | (Mode << 4)
#define CC2_vSelectDoubleRegisterCompareMode_CC2_CC_27(Mode) CC2_DRM = (CC2_DRM & ~(uword)0x00C0) | (Mode << 6)
#define CC2_vSelectDoubleRegisterCompareMode_CC2_CC_28(Mode) CC2_DRM = (CC2_DRM & ~(uword)0x0300) | (Mode << 8)
#define CC2_vSelectDoubleRegisterCompareMode_CC2_CC_29(Mode) CC2_DRM = (CC2_DRM & ~(uword)0x0C00) | (Mode << 10)
#define CC2_vSelectDoubleRegisterCompareMode_CC2_CC_30(Mode) CC2_DRM = (CC2_DRM & ~(uword)0x3000) | (Mode << 12)
#define CC2_vSelectDoubleRegisterCompareMode_CC2_CC_31(Mode) CC2_DRM = (CC2_DRM & ~(uword)0xC000) | (Mode << 14)


//****************************************************************************
// @Macro         CC2_vSetCCxOUT(Channel) 
//
//----------------------------------------------------------------------------
// @Description   This macro sets the output of the selected CAPCOM2 channel 
//                to 1. If the output register is connected to a port pin 
//                then the pin is set to 1 too. 
//                
//                The following definitions are available for Channel (only 
//                for enabled CAPCOM2 channels): 
//                CC2_CC_16 .. CC2_CC_31
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    Channel: 
//                Name of the CAPCOM2 channel whose output should be set
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_vSetCCxOUT(Channel) CC2_vSetCCxOUT_##Channel()
#define CC2_vSetCCxOUT_CC2_CC_16() CC2_OUT_CC0IO = 1
#define CC2_vSetCCxOUT_CC2_CC_17() CC2_OUT_CC1IO = 1
#define CC2_vSetCCxOUT_CC2_CC_18() CC2_OUT_CC2IO = 1
#define CC2_vSetCCxOUT_CC2_CC_19() CC2_OUT_CC3IO = 1
#define CC2_vSetCCxOUT_CC2_CC_20() CC2_OUT_CC4IO = 1
#define CC2_vSetCCxOUT_CC2_CC_21() CC2_OUT_CC5IO = 1
#define CC2_vSetCCxOUT_CC2_CC_22() CC2_OUT_CC6IO = 1
#define CC2_vSetCCxOUT_CC2_CC_23() CC2_OUT_CC7IO = 1
#define CC2_vSetCCxOUT_CC2_CC_24() CC2_OUT_CC8IO = 1
#define CC2_vSetCCxOUT_CC2_CC_25() CC2_OUT_CC9IO = 1
#define CC2_vSetCCxOUT_CC2_CC_26() CC2_OUT_CC10IO = 1
#define CC2_vSetCCxOUT_CC2_CC_27() CC2_OUT_CC11IO = 1
#define CC2_vSetCCxOUT_CC2_CC_28() CC2_OUT_CC12IO = 1
#define CC2_vSetCCxOUT_CC2_CC_29() CC2_OUT_CC13IO = 1
#define CC2_vSetCCxOUT_CC2_CC_30() CC2_OUT_CC14IO = 1
#define CC2_vSetCCxOUT_CC2_CC_31() CC2_OUT_CC15IO = 1


//****************************************************************************
// @Macro         CC2_vResetCCxOUT(Channel) 
//
//----------------------------------------------------------------------------
// @Description   This macro sets the output of the selected CAPCOM2 channel 
//                to 0. If the output register is connected to a port pin 
//                then the pin is set to 0 too. 
//                
//                The following definitions are available for Channel (only 
//                for enabled CAPCOM2 channels): 
//                CC2_CC_16 .. CC2_CC_31
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    Channel: 
//                Name of the CAPCOM2 channel whose output should be reset
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_vResetCCxOUT(Channel) CC2_vResetCCxOUT_##Channel()
#define CC2_vResetCCxOUT_CC2_CC_16() CC2_OUT_CC0IO = 0
#define CC2_vResetCCxOUT_CC2_CC_17() CC2_OUT_CC1IO = 0
#define CC2_vResetCCxOUT_CC2_CC_18() CC2_OUT_CC2IO = 0
#define CC2_vResetCCxOUT_CC2_CC_19() CC2_OUT_CC3IO = 0
#define CC2_vResetCCxOUT_CC2_CC_20() CC2_OUT_CC4IO = 0
#define CC2_vResetCCxOUT_CC2_CC_21() CC2_OUT_CC5IO = 0
#define CC2_vResetCCxOUT_CC2_CC_22() CC2_OUT_CC6IO = 0
#define CC2_vResetCCxOUT_CC2_CC_23() CC2_OUT_CC7IO = 0
#define CC2_vResetCCxOUT_CC2_CC_24() CC2_OUT_CC8IO = 0
#define CC2_vResetCCxOUT_CC2_CC_25() CC2_OUT_CC9IO = 0
#define CC2_vResetCCxOUT_CC2_CC_26() CC2_OUT_CC10IO = 0
#define CC2_vResetCCxOUT_CC2_CC_27() CC2_OUT_CC11IO = 0
#define CC2_vResetCCxOUT_CC2_CC_28() CC2_OUT_CC12IO = 0
#define CC2_vResetCCxOUT_CC2_CC_29() CC2_OUT_CC13IO = 0
#define CC2_vResetCCxOUT_CC2_CC_30() CC2_OUT_CC14IO = 0
#define CC2_vResetCCxOUT_CC2_CC_31() CC2_OUT_CC15IO = 0


//****************************************************************************
// @Macro         CC2_ubGetCCxOUT(Channel) 
//
//----------------------------------------------------------------------------
// @Description   This macro returns the output state of selected CAPCOM2 
//                channel. 
//                The following definitions are available for Channel (only 
//                for enabled CAPCOM2 channels): 
//                CC2_CC_16 .. CC2_CC_31
//                (see @Defines in header file)
//
//----------------------------------------------------------------------------
// @Returnvalue   Current value of the CAPCOM2 output
//
//----------------------------------------------------------------------------
// @Parameters    Channel: 
//                Name of the CAPCOM2 channel whose output should be read
//
//----------------------------------------------------------------------------
// @Date          2017-11-22
//
//****************************************************************************

#define CC2_ubGetCCxOUT(Channel) CC2_ubGetCCxOUT_##Channel()
#define CC2_ubGetCCxOUT_CC2_CC_16() CC2_OUT_CC0IO
#define CC2_ubGetCCxOUT_CC2_CC_17() CC2_OUT_CC1IO
#define CC2_ubGetCCxOUT_CC2_CC_18() CC2_OUT_CC2IO
#define CC2_ubGetCCxOUT_CC2_CC_19() CC2_OUT_CC3IO
#define CC2_ubGetCCxOUT_CC2_CC_20() CC2_OUT_CC4IO
#define CC2_ubGetCCxOUT_CC2_CC_21() CC2_OUT_CC5IO
#define CC2_ubGetCCxOUT_CC2_CC_22() CC2_OUT_CC6IO
#define CC2_ubGetCCxOUT_CC2_CC_23() CC2_OUT_CC7IO
#define CC2_ubGetCCxOUT_CC2_CC_24() CC2_OUT_CC8IO
#define CC2_ubGetCCxOUT_CC2_CC_25() CC2_OUT_CC9IO
#define CC2_ubGetCCxOUT_CC2_CC_26() CC2_OUT_CC10IO
#define CC2_ubGetCCxOUT_CC2_CC_27() CC2_OUT_CC11IO
#define CC2_ubGetCCxOUT_CC2_CC_28() CC2_OUT_CC12IO
#define CC2_ubGetCCxOUT_CC2_CC_29() CC2_OUT_CC13IO
#define CC2_ubGetCCxOUT_CC2_CC_30() CC2_OUT_CC14IO
#define CC2_ubGetCCxOUT_CC2_CC_31() CC2_OUT_CC15IO


//****************************************************************************
// @Interrupt Vectors
//****************************************************************************

#define CC2_T7INT    0x26
#define CC2_CC19INT    0x13
#define CC2_CC20INT    0x14
#define CC2_CC21INT    0x15
#define CC2_CC22INT    0x16








#endif  // ifndef _CC2_H_

