//****************************************************************************
// @Module        Watchdog Timer (WDT)
// @Filename      WDT.c
// @Project       11.dav
//----------------------------------------------------------------------------
// @Controller    Infineon XC2234L-20F66L
//
// @Compiler      TASKING VX-toolset
//
// @Codegenerator 1.0
//
// @Description   This file contains functions that use the WDT module.
//
//----------------------------------------------------------------------------
// @Date          2021/5/20 14:39:34
//
//****************************************************************************

// USER CODE BEGIN (WDT_General,1)

// USER CODE END



//****************************************************************************
// @Project Includes
//****************************************************************************

#include  "XC23xxBREGS.H"
#include  "WDT.h"
// USER CODE BEGIN (WDT_General,2)

// USER CODE END


//****************************************************************************
// @Macros
//****************************************************************************

// USER CODE BEGIN (WDT_General,3)

// USER CODE END


//****************************************************************************
// @Defines
//****************************************************************************

// USER CODE BEGIN (WDT_General,4)

// USER CODE END


//****************************************************************************
// @Typedefs
//****************************************************************************

// USER CODE BEGIN (WDT_General,5)

// USER CODE END


//****************************************************************************
// @Imported Global Variables
//****************************************************************************

// USER CODE BEGIN (WDT_General,6)

// USER CODE END


//****************************************************************************
// @Global Variables
//****************************************************************************

// USER CODE BEGIN (WDT_General,7)

// USER CODE END


//****************************************************************************
// @External Prototypes
//****************************************************************************

// USER CODE BEGIN (WDT_General,8)

// USER CODE END



//****************************************************************************
// @Prototypes Of Local Functions
//****************************************************************************

// USER CODE BEGIN (WDT_General,9)

// USER CODE END


//****************************************************************************
// @Function      void WDT_vInit(void) 
//
//----------------------------------------------------------------------------
// @Description   This is the initialization function of the WDT function 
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
// @Date          2021/5/20
//
//****************************************************************************

// USER CODE BEGIN (Init,1)

// USER CODE END

void WDT_vInit(void)
{
  // USER CODE BEGIN (Init,2)

  // USER CODE END

  ///  - DISWDT/ENWDT always executable
  ///  - the input frequency is Fin / 16384
  ///  - period in normal watchdog mode =  500.122 ms
  ///  - period in time-out mode =  819.200 usec

  CPUCON1       |=  0x0010;      // CPU Control Register 1
  SCU_WDTREL     =  0xF676;    // 500.122 ms  // WDT Reload Register
//  SCU_WDTREL     =  0xFE17;  //100.147ms
  SCU_WDTCS     |=  0x0000;      // WDT Control and Status Register

  // USER CODE BEGIN (Init,3)
  WDT_vEnableWDT();
  // USER CODE END

} //  End of function WDT_vInit




// USER CODE BEGIN (WDT_General,10)

// USER CODE END

