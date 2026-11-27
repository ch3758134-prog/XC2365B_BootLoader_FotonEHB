#ifndef  FLASH_INF_H
#define  FLASH_INF_H

#define	FLASH_APPVALIDFLAG_ADDRESS		0xC4DF80U    	//0xC4E000U-0x80
#define	FLASH_FingerPrintInf_ADDRESS	0xC4DF80U
#define	FLASH_ProgCounter_ADDRESS	    0xC4DF89U
#define	FLASH_AppValidFlag_ADDRESS	    0xC4DFFCU

#define	FLASH_LIMIT_ADDRESS		        0xC4E000U//0xC4E000U C48000U
#define	FLASH_APPENTRY_ADDRESS	        0xc04000U		//应用程序入口地址
#define FLASH_USERSTART_ADDRESS         0xc04000U

#define	BSL_FLS_DRV_START				0xE00000U
#define	BSL_FLS_DRV_END					0xE00200U

#define	PAGE_SIZE						0x80  //0x80
#define	INVALID_PAGE_SIZE				0U

#define	 FLASH_SECTOR_SIZE              0x1000

typedef uword (*pFlash_Init) (ulong adr);
typedef uword (*pFlash_erase_sector) (ulong ulSector_Addr) ;
typedef uword (*pFlash_erase_page) (ulong ulPage_Addr) ;
typedef uword (*pFlash_ProgramPage) (ulong page_adr, void *buf);

boolean Fls_Erase(uint32 TargetAddress, uint32 Length);
boolean Fls_Write(u32 start_add,u8 *target, u32 program_size);
uint8 Fls_Read( uint32 DestAddress);
void Fls_Test(void);
#endif
