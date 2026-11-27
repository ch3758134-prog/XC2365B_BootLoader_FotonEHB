////////////////////////////////////////////////////////////////////////////
//
//  File	:  xc2365b.lsl
//
//  Version	:  @(#)xc2365b.lsl	1.13	11/01/18
//
//  Description	:  Linker script file for the XC2365B
//
//  Copyright 2006-2011 Altium BV
//

#include "arch_xc16x.lsl"

#define __FLASH_START_ADDRESS	0xC00000	// Used by Eclipse to determine start of flash


// define a default variant
#if !defined(XC2365B_24F) && !defined(XC2365B_40F)
# define XC2365B_40F
#endif


// Single processor environment (spe)
#ifndef __REDEFINE_ON_CHIP_ITEMS
processor spe
{
	derivative = xc2365b;
}
#endif

derivative xc2365b
{
	core xc16x
	{
		architecture = xc16x;
	}

	bus address
	{
		mau	= 8;
		width	= 24;
		map (dest=bus:xc16x:address, dest_offset=0, size=16M);
	}

#ifndef __REDEFINE_ON_CHIP_ITEMS

#ifdef XC2365B_24F
	// 192k Flash, 26k RAM (2k DPRAM, 16k DSRAM, 8k PSRAM)

	memory PSRAM
	{
		mau	= 8;
		type	= ram;
		size	= 8k;
		priority= 1;
		map max_speed    ( dest=bus:xc16x:address, dest_offset = 0xE00000, size = 8k );
		map flash_timing ( dest=bus:xc16x:address, dest_offset = 0xE80000, size = 8k, reserved );
	}

	memory Flash0
	{
		mau	= 8;
		type	= rom;
		size	= 128k;
		map C0 ( dest=bus:xc16x:address, src_offset = 0x000000, dest_offset = 0xC00000, size = 60k );
		map C1 ( dest=bus:xc16x:address, src_offset = 0x010000, dest_offset = 0xC10000, size = 64k );
	}

	memory Flash1
	{
		mau	= 8;
		type	= rom;
		size	= 64k;
		map C4 ( dest=bus:xc16x:address, dest_offset = 0xC40000, size = 64k );
	}

#endif
#ifdef XC2365B_40F
	// 320k Flash, 34k RAM (2k DPRAM, 16k DSRAM, 16k PSRAM)

//	memory PSRAM
//	{
//		mau	= 8;
//		type	= ram;
//		size	= 16k;
//		priority= 1;
//		map max_speed    ( dest=bus:xc16x:address, dest_offset = 0xE00000, size = 16k );
//		map flash_timing ( dest=bus:xc16x:address, dest_offset = 0xE80000, size = 16k, reserved );
//	}

	memory Flash0
	{
		mau	= 8;
		type	= rom;
		size	= 256k;
		map C0 ( dest=bus:xc16x:address, src_offset = 0x000000, dest_offset = 0xC00000, size = 16k );
		//map C1 ( dest=bus:xc16x:address, src_offset = 0x010000, dest_offset = 0xC10000, size = 192k );
	}
	
//	memory Flash1
//	{
//		mau	= 8;
//		type	= rom;
//		size	= 0x1E2;
//		map C0 ( dest=bus:xc16x:address, src_offset = 0x000000, dest_offset = 0xC03E00, size = 0x1E2 );
//	}
	
	
//	memory Flash1
//	{
//		mau	= 8;
//		type	= rom;
//		size	= 0x1DE;
//		map C0 ( dest=bus:xc16x:address, src_offset = 0x000000, dest_offset = 0xE00000, size = 0x1DE);
//	}
	
	
//	memory Flash1
//	{
//		mau	= 8;
//		type	= rom;
//		size	= 0x138;
//		map C0 ( dest=bus:xc16x:address, src_offset = 0x000000, dest_offset = 0xA000, size = 0x138 );
//	}
	
	//memory Flash1
	//{
	//	mau	= 8;
	//	type	= rom;
	//	size	= 64k;
	//	//map C4 ( dest=bus:xc16x:address, dest_offset = 0xC40000, size = 64k );
	//	map C4 ( dest=bus:xc16x:address, dest_offset = 0xC40000, size = 60k );
	//	map C4 ( dest=bus:xc16x:address, dest_offset = 0xC4F000, size = 4k ,reserved);
	//}

#endif
	memory DPRAM
	{
		mau	= 8;
		type	= ram;
		size	= 2k;
		priority= 4;
		map( dest=bus:xc16x:address, dest_offset = 0x00F600, size = 2k );
	}
	memory DSRAM
	{
		mau	= 8;
		type	= ram;
		size	= 16k;
		priority= 2;
		map( dest=bus:xc16x:address, dest_offset = 0x00A000, size = 16k );
	}

//	memory DSRAM_drv
//	{
//		mau	= 8;
//		type	= ram;
//		size	= 0x200;
//		priority= 2;
//		map( dest=bus:xc16x:address, dest_offset = 0x00A000, size = 0x200 );
//	}
	
//   memory DSRAM_drv
//	{
//		mau	= 8;
//		type	= ram;
//		size	= 0x200;
//		priority= 1;
//		map( dest=bus:xc16x:address, dest_offset = 0xE00000, size = 0x200 );
//	}
	// Reserved areas
	section_setup ::huge
	{
		reserved ( tag = "FlashConfigSector" )		0xC0F000 .. 0xC10000;
		reserved ( tag = "USIC0-2 Alternate Registers" )	0x20B000 .. 0x20BC00;
		reserved ( tag = "MultiCAN Alternate Registers" )	0x208000 .. 0x20B000;
		reserved ( tag = "USIC0-2 Registers" )			0x204000 .. 0x205800;
		reserved ( tag = "MultiCAN Registers" )			0x200000 .. 0x204000;
		reserved ( tag = "SFR Area" )				0x00FE00 .. 0x010000;
		reserved ( tag = "ESFR Area" )				0x00F000 .. 0x00F200;
		reserved ( tag = "XSFR Area" )				0x00E000 .. 0x00F000;
	}
#endif


}

