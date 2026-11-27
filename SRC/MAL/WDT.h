//****************************************************************************
// @Module        Watchdog Timer (WDT)
// @Filename      WDT.h
// @Project       11.dav
//----------------------------------------------------------------------------
// @Controller    Infineon XC2234L-20F66L
//
// @Compiler      TASKING VX-toolset
//
// @Codegenerator 1.0
//
// @Description   This file contains all function prototypes and macros for 
//                the WDT module.
//
//----------------------------------------------------------------------------
// @Date          2021/5/20 14:39:34
//
//****************************************************************************

// USER CODE BEGIN (WDT_Header,1)

// USER CODE END



#ifndef _WDT_H_
#define _WDT_H_

//****************************************************************************
// @Project Includes
//****************************************************************************

// USER CODE BEGIN (WDT_Header,2)

// USER CODE END


//****************************************************************************
// @Macros
//****************************************************************************

// USER CODE BEGIN (WDT_Header,3)

// USER CODE END


//****************************************************************************
// @Defines
//****************************************************************************

// USER CODE BEGIN (WDT_Header,4)

// USER CODE END


//****************************************************************************
// @Typedefs
//****************************************************************************

// USER CODE BEGIN (WDT_Header,5)

// USER CODE END


//****************************************************************************
// @Imported Global Variables
//****************************************************************************

// USER CODE BEGIN (WDT_Header,6)

// USER CODE END


//****************************************************************************
// @Global Variables
//****************************************************************************

// USER CODE BEGIN (WDT_Header,7)

// USER CODE END


//****************************************************************************
// @Prototypes Of Global Functions
//****************************************************************************

void WDT_vInit(void);
void WDT_vServiceWDT(void);
void WDT_vDisableWDT(void);
void WDT_vEnableWDT(void);
uword WDT_uwWDTStatus(void);
uword WDT_uwGetTmr(void);


// USER CODE BEGIN (WDT_Header,8)

// USER CODE END


//****************************************************************************
// @Function      void WDT_vServiceWDT(void) 
//
//----------------------------------------------------------------------------
// @Description   This function service the watchdog timer. If the watchdog 
//                timer is used in an application, it has to be regularly 
//                serviced to prevent it from overflowing. 
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2021/5/20
//
//****************************************************************************

#define  WDT_vServiceWDT()  __srvwdt()

// USER CODE BEGIN (WDT_Header,9)

// USER CODE END


//****************************************************************************
// @Function      void WDT_vDisableWDT(void) 
//
//----------------------------------------------------------------------------
// @Description   This function disables the watchdog timer.
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2021/5/20
//
//****************************************************************************

#define  WDT_vDisableWDT()  __diswdt()

// USER CODE BEGIN (WDT_Header,10)

// USER CODE END


//****************************************************************************
// @Function      void WDT_vEnableWDT(void) 
//
//----------------------------------------------------------------------------
// @Description   This function enables the watchdog timer.
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2021/5/20
//
//****************************************************************************

#define  WDT_vEnableWDT()  __enwdt()

// USER CODE BEGIN (WDT_Header,11)

// USER CODE END


//****************************************************************************
// @Function      uword WDT_uwWDTStatus(void) 
//
//----------------------------------------------------------------------------
// @Description   This macro returns the current status of the watchdog 
//                timer. The possible values for the returned status are: 
//                Bit 0 = 0   -> No WDT overflow error 
//                Bit 0 = 1   -> WDT overflow error has occurred. 
//                Bit 1 = 0   -> WDT Timer is enabled (default after reset). 
//                Bit 1 = 1   -> WDT Timer is disabled. 
//                Bit 4 = 0   -> Wake-up Oscillator (fwu) is selected as 
//                clock source 
//                Bit 4 = 1   -> System Clock (fsys) is selected as clock 
//                source
//                Bit 5 = 0   -> Watchdog window boundary feature is disabled
//                Bit 5 = 1   -> Watchdog window boundary feature is enabled
//                Bfld [9:8] = 0   -> Input Frequency Request bit set input 
//                frequency to fIN / 16384
//                Bfld [9:8] = 1   -> Input Frequency Request bit set input 
//                frequency to fIN / 256
//                Bfld [9:8] = 2   -> Input Frequency Request bit set input 
//                frequency to fIN / 4
//                Bfld [9:8] = 3   -> Input Frequency Request bit set input 
//                frequency to fIN 
//
//----------------------------------------------------------------------------
// @Returnvalue   Current status of the watchdog timer
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2021/5/20
//
//****************************************************************************

#define  WDT_uwWDTStatus()  SCU_WDTCS

// USER CODE BEGIN (WDT_Header,12)

// USER CODE END


//****************************************************************************
// @Function      uword WDT_uwGetTmr(void) 
//
//----------------------------------------------------------------------------
// @Description   This macro returns the contents of the watchdog timer. 
//
//----------------------------------------------------------------------------
// @Returnvalue   Contents of the watchdog timer
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2021/5/20
//
//****************************************************************************

#define  WDT_uwGetTmr() SCU_WDTTIM 

// USER CODE BEGIN (WDT_Header,13)

// USER CODE END



// USER CODE BEGIN (WDT_Header,14)

// USER CODE END


#endif  // ifndef _WDT_H_
