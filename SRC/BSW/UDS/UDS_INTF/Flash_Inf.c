#include "Bootload_Inf.h"
#include "WDT.h"

pFlash_erase_sector    PFlash_erase_sector     = (pFlash_erase_sector)(0x00e0003C);
pFlash_erase_page      PFlash_erase_page       = (pFlash_erase_page)(0x00e00000);
pFlash_ProgramPage     PFlash_ProgramPage      = (pFlash_ProgramPage)(0x00e000CA);
//


uint32 Address,Addr_l,Addr_h;
boolean Fls_Erase(uint32 TargetAddress, uint32 Length)
{
	//uint32 Address,addr_l,addr_h;
	  uint8 Error;
	  uint8 ptype = Get_BootProtocolType();
	  Addr_l = TargetAddress;
	  Addr_h = (uint32)((uint32)TargetAddress + (uint32)Length);
	  Addr_l = (uint32)(Addr_l & 0xFFF000);
	  if(Addr_h & 0x000FFF)
	  {
	     Addr_h = (uint32)(Addr_h & 0xFFF000) + 0x1000;
	  }

	  CAN_vTx78();
	  DisableInterrupts;
	  if(ptype != BootProtocolCortex)
	  {
		  Error = (u8)Flash_erase_page(FLASH_APPVALIDFLAG_ADDRESS);
		  if(Error != 0)
			{
			    EnableInterrupts;
			    return(Error);
			}
	  }

	  for(Address = Addr_l; Address < Addr_h; Address += FLASH_SECTOR_SIZE)
	  {
		if(ptype == BootProtocolCortex)
		{
			 Error = (u8)Flash_erase_sector(Address);
		}
		else
		{
			 Error = (u8)Flash_erase_sector(Address);
		}
		if(Error != 0)
		{
			if(ptype == BootProtocolCortex)
			{
				 Error = (u8)Flash_erase_sector(Address);
			}
			else
			{
				 Error = (u8)Flash_erase_sector(Address);
			}
			if(Error != 0)
			{
				EnableInterrupts;
				return(Error);
			}
			else
			{
				WDT_vServiceWDT();
			 // EraseFlash_response(requestCorrectlyReceived_ResponsePending);
			}
		}
		else
		{
			WDT_vServiceWDT();
		}
	  }
	  EnableInterrupts;
//	  if(Address < addr_h)
//	  {
//			if(ptype == BootProtocolCortex)
//			{
//			    (void)Flash_erase_page(Address);
//			}
//			else
//			{
//				//(void)PFlash_erase_page(Address);
//				(void)Flash_erase_page(Address);
//			}
//	  }
	return 0;
}

boolean Fls_Write(uint32 start_add,uint8 *target, uint32 program_size)
{
	uint8 Error = 0;
	uint8 ptype = Get_BootProtocolType();
   // uint8 ptype = 2;
    if(start_add & 0x7F)
    {
    	Error = 1;
    }
    else
    {
		if(ptype == BootProtocolCortex)
		{
			Error =  (u8)Flash_ProgramPage(start_add,target);
		}
		else
		{
			Error =  (u8)Flash_ProgramPage(start_add,target);
		}
		if(Error == 1)
		{
			if(ptype == BootProtocolCortex)
			{
				 Error =  (u8)Flash_ProgramPage(start_add,target);
			}
			else
			{
				Error =  (u8)Flash_ProgramPage(start_add,target);
			}
		}
    }
	return Error;
}

uint8 Fls_Read( uint32 DestAddress)
{
	  return *(unsigned char far *)(DestAddress);
}


