//****************************************************************************
// @Module        Project Settings
// @Filename      MAIN.h
// @Project       HP_ABS90.dav
//----------------------------------------------------------------------------
// @Controller    Infineon XC2331D-20F66L
//
// @Compiler      Keil
//
// @Codegenerator 1.2
//
// @Description   This file contains all function prototypes and macros for 
//                the MAIN module.
//
//----------------------------------------------------------------------------
// @Date          2017-11-14 10:29:10
//
//****************************************************************************

// USER CODE BEGIN (MAIN_Header,1)

// USER CODE END



#ifndef _MAIN_H_
#define _MAIN_H_

//****************************************************************************
// @Project Includes
//****************************************************************************

// USER CODE BEGIN (MAIN_Header,2)

// USER CODE END


//****************************************************************************
// @Macros
//****************************************************************************

// USER CODE BEGIN (MAIN_Header,3)

// USER CODE END


//****************************************************************************
// @Defines
//****************************************************************************
//#define KEIL

//#define SEG(func) (unsigned int)(((unsigned long)((void (far*)(void))func) >> 16))
//#define SOF(func) (unsigned int)(((void (far *) (void))func))


#define TASKING_VIPER

#define far  __far
#define _inline  inline
#define _nop  __nop
#define _interrupt  __interrupt


// USER CODE BEGIN (MAIN_Header,4)

// USER CODE END


//****************************************************************************
// @Typedefs
//****************************************************************************

// USER CODE BEGIN (MAIN_Header,5)

// USER CODE END


//****************************************************************************
// @Imported Global Variables
//****************************************************************************

// USER CODE BEGIN (MAIN_Header,6)

// USER CODE END


//****************************************************************************
// @Global Variables
//****************************************************************************

// USER CODE BEGIN (MAIN_Header,7)

// USER CODE END


//****************************************************************************
// @Prototypes Of Global Functions
//****************************************************************************


void MAIN_vUnlockProtecReg(void);

void MAIN_vLockProtecReg(void);

void MAIN_vChangeFreq(void);


// USER CODE BEGIN (MAIN_Header,8)

// USER CODE END


//****************************************************************************
// @Interrupt Vectors
//****************************************************************************

// USER CODE BEGIN (MAIN_Header,9)

// USER CODE END



//****************************************************************************
// @Project Includes
//****************************************************************************

//#include <Intrins.h>
#define E_OK     0x00
#define E_NOT_OK   0x01



#include  "XC23xxBREGS.H"

#include  "mcu_Init.h"
#include  "SCS.h"
#include  "GPT1.h"
#include  "IO.h"
#include  "CC2.h"
#include  "ADC0.h"
#include  "CAN.h"
#include  "USIC0.h"
#include  "USIC1.h"
#include  "FlashDev.h"
#include  "Driver_SBC1076.h"

#define DisableInterrupts  PSW_IEN = 0
#define EnableInterrupts   PSW_IEN = 1

#define  _CAN_500K_           	1
#define  _CAN_250K_           	2

#define _CAN_Baud_Select        _CAN_500K_
//#define _Can_Baud_Self   		1


#define Power_SBC1076  			1
#define Power_LDO      			2
#define Power_Type    			Power_LDO


void MAIN_vInit(void);
// USER CODE BEGIN (MAIN_Header,10)
void Main_ParameterInit(void);




// USER CODE END


#endif  // ifndef _MAIN_H_
