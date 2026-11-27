//****************************************************************************
// @Module        General Purpose Timer Unit (GPT1)
// @Filename      GPT1.c
// @Project       BLDC.dav
//----------------------------------------------------------------------------
// @Controller    Infineon XC2331D-20F66L
//
// @Compiler      TASKING VX-toolset
//
// @Codegenerator 1.2
//
// @Description   This file contains functions that use the GPT1 module.
//
//----------------------------------------------------------------------------
// @Date          2019/9/2 18:16:22
//
//****************************************************************************

// USER CODE BEGIN (GPT1_General,1)

// USER CODE END



//****************************************************************************
// @Project Includes
//****************************************************************************

#include "MAIN.h"

// USER CODE BEGIN (GPT1_General,2)

// USER CODE END

u8 gTimer_Flag_0d125ms = 0;
u16 timer_5ms_cnt = 0;
u16 timer_10ms_cnt = 0;
//****************************************************************************
// @Macros
//****************************************************************************

// USER CODE BEGIN (GPT1_General,3)

// USER CODE END


//****************************************************************************
// @Defines
//****************************************************************************

// USER CODE BEGIN (GPT1_General,4)

// USER CODE END


//****************************************************************************
// @Typedefs
//****************************************************************************

// USER CODE BEGIN (GPT1_General,5)

// USER CODE END


//****************************************************************************
// @Imported Global Variables
//****************************************************************************

// USER CODE BEGIN (GPT1_General,6)

// USER CODE END


//****************************************************************************
// @Global Variables
//****************************************************************************

// USER CODE BEGIN (GPT1_General,7)

// USER CODE END


//****************************************************************************
// @External Prototypes
//****************************************************************************

// USER CODE BEGIN (GPT1_General,8)

// USER CODE END


//****************************************************************************
// @Prototypes Of Local Functions
//****************************************************************************

// USER CODE BEGIN (GPT1_General,9)

// USER CODE END


//****************************************************************************
// @Function      void GPT1_vInit(void) 
//
//----------------------------------------------------------------------------
// @Description   This is the initialization function of the GPT1 function 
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
// @Date          2019/9/2
//
//****************************************************************************

// USER CODE BEGIN (Init,1)

// USER CODE END

void GPT1_vInit(void)
{

  volatile unsigned int uwTemp;

  // USER CODE BEGIN (Init,2)

  // USER CODE END
  ///  -----------------------------------------------------------------------
  ///  Configuration of Timer Block Prescaler 1:
  ///  -----------------------------------------------------------------------
  GPT12E_KSCCFG  =  0x0003;      // Module Enable

  uwTemp         =  GPT12E_KSCCFG;  // dummy read to avoid pipeline effects

  ///  -----------------------------------------------------------------------
  ///  Configuration of Timer Block Prescaler 1:
  ///  -----------------------------------------------------------------------
  ///  - prescaler for timer block 1 is 8


  ///  -----------------------------------------------------------------------
  ///  Configuration of the GPT1 Core Timer 3:
  ///  -----------------------------------------------------------------------
  ///  - timer 3 works in timer mode
  ///  - external up/down control is disabled
  ///  - prescaler factor is 16
  ///  - up/down control bit is reset
  ///  - alternate output function T3OUT (P6.3) is disabled
  ///  - timer 3 output toggle latch (T3OTL) is set to 0

  GPT12E_T3CON   =  0x0000;      // load timer 3 control register
  GPT12E_T3      =  0x3CB0;    //5ms  // load timer 3 register


  ///  -----------------------------------------------------------------------
  ///  Configuration of the GPT1 Auxiliary Timer 2:
  ///  -----------------------------------------------------------------------
  ///  - timer 2 works in timer mode
  ///  - external up/down control is disabled
  ///  - prescaler factor is 8
  ///  - up/down control bit is reset

  GPT12E_T2CON   =  0x0000;      // load timer 2 control register
  GPT12E_T2      =  0xF448;    //300us  // load timer 2 register





  ///  -----------------------------------------------------------------------
  ///  Configuration of the GPT1 Auxiliary Timer 4:
  ///  -----------------------------------------------------------------------
  ///  - timer 4 works in timer mode
  ///  - external up/down control is disabled
  ///  - prescaler factor is 8
  ///  - up/down control bit is reset

  GPT12E_T4CON   =  0x0000;      // load timer 4 control register
  GPT12E_T4      =  0xFB1F;     //1ms // load timer 4 register

  ///  -----------------------------------------------------------------------
  ///  Configuration of the used GPT1 Port Pins:
  ///  -----------------------------------------------------------------------



  ///  -----------------------------------------------------------------------
  ///  Configuration of the used GPT1 Interrupts:
  ///  -----------------------------------------------------------------------
  ///  timer 2 service request node configuration:
  ///  - timer 2 interrupt priority level (ILVL) = 1
  ///  - timer 2 interrupt group level (GLVL) = 0
  ///  - timer 2 group priority extension (GPX) = 0

  //GPT12E_T2IC    =  0x0044;

  ///  timer 4 service request node configuration:
  ///  - timer 4 interrupt priority level (ILVL) = 2
  ///  - timer 4 interrupt group level (GLVL) = 0
  ///  - timer 4 group priority extension (GPX) = 0

  GPT12E_T4IC    =  0x0058;
  //GPT12E_T3IC    =  0x007F;

  ///  Use PEC channel 7 for GPT1 T3 INT:
  ///  - normal interrupt
  ///  - pointers are not modified
  ///  - transfer a word
  ///  - service End of PEC interrrupt by a EOP interrupt node is disabled
  ///  - channel link mode is disabled

  //PECC7          =  0x0000;      // load PECC7 control register

  GPT12E_T2CON_T2R  =  0;        // set timer 2 run bit
  GPT12E_T3CON_T3R  =  0;        // set timer 3 run bit
  GPT12E_T4CON_T4R  =  0;        // set timer 4 run bit
  // USER CODE BEGIN (GPT1_Function,3)
  //PECC2          =  0x0000;
  // USER CODE END

} //  End of function GPT1_viTmr4

ubyte GPT1_ubCheckEdge(ubyte TimerNr)
{
  ubyte ubReturnValue;

  ubReturnValue = 0;
  if(TimerNr == 2 && GPT12E_T2CON_T2EDGE == 1)
  {
    ubReturnValue = 1;
    GPT12E_T2CON_T2EDGE = 0;
  }

  if(TimerNr == 3 && GPT12E_T3CON_T3EDGE == 1)
  {
    ubReturnValue = 1;
    GPT12E_T3CON_T3EDGE = 0;
  }

  if(TimerNr == 4 && GPT12E_T4CON_T4EDGE == 1)
  {
    ubReturnValue = 1;
    GPT12E_T4CON_T4EDGE = 0;
  }


  return(ubReturnValue);

} //  End of function GPT1_ubCheckEdge

//****************************************************************************
// @Function      void GPT1_viTmr2(void) 
//
//----------------------------------------------------------------------------
// @Description   This is the interrupt service routine for the GPT1 timer 2. 
//                It is called up in the case of over or underflow of the 
//                timer 2 register.
//                If the incremental interface mode is selected and the 
//                interrupt for this mode is not disabled it is called up if 
//                count edge or count direction was detected.
//                
//                Please note that you have to add application specific code 
//                to this function.
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2019/9/2
//
//****************************************************************************

// USER CODE BEGIN (Tmr2,1)

// USER CODE END

_interrupt(T2INT)  void GPT1_viTmr2(void)
{
  // USER CODE BEGIN (Tmr2,2)
	//GPT12E_T2      =  0;
	//timer_100us_cnt++;
  // USER CODE END
	//HallSignScan();

  // USER CODE BEGIN (Tmr2,5)

  // USER CODE END

} //  End of function GPT1_viTmr2

//****************************************************************************
// @Function      void GPT1_viTmr4(void) 
//
//----------------------------------------------------------------------------
// @Description   This is the interrupt service routine for the GPT1 timer 4. 
//                It is called up in the case of over or underflow of the 
//                timer 4 register.
//                If the incremental interface mode is selected and the 
//                interrupt for this mode is not disabled it is called up if 
//                count edge or count direction was detected.
//                
//                Please note that you have to add application specific code 
//                to this function.
//
//----------------------------------------------------------------------------
// @Returnvalue   None
//
//----------------------------------------------------------------------------
// @Parameters    None
//
//----------------------------------------------------------------------------
// @Date          2019/9/2
//
//****************************************************************************

// USER CODE BEGIN (Tmr4,1)

// USER CODE END

//u16 this_time = 0;
//u16 last_time = 0;
//u16 diff_time = 0;
_interrupt(T4INT)  void GPT1_viTmr4(void)
{
  // USER CODE BEGIN (Tmr4,2)

	GPT12E_T4      =  0xFB1F;
//	this_time = GPT12E_T2;
//	diff_time = this_time - last_time;
//	last_time = this_time;
  // USER CODE END
	gTimer_Flag_0d125ms = 1;
	timer_5ms_cnt ++;
	timer_10ms_cnt ++;
	//diff_time = GPT12E_T2;
  // USER CODE BEGIN (Tmr4,5)
	//EAL_vGetAdcInfo_1ms();
  // USER CODE END

} //  End of function GPT1_viTmr4



u8 timer_0d125ms_query(void)
{
  	if(gTimer_Flag_0d125ms>0)
    {
  		gTimer_Flag_0d125ms  = 0;
       return  1;
    }
  	else
    {
       return  0;
    }
}

u8 timer_5ms_query(void)
{
  	if(timer_5ms_cnt>=40)
    {
       timer_5ms_cnt  = 0;
       return  1;
    }
  	else
    {
       return  0;
    }
}

u8 timer_10ms_query(void)
{
  	if(timer_10ms_cnt>=80)
    {
       timer_10ms_cnt  = 0;
       return  1;
    }
  	else
    {
       return  0;
    }
}
// USER CODE BEGIN (GPT1_General,10)

// USER CODE END

