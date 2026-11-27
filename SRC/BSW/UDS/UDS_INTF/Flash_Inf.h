#ifndef  FLASH_INF_H
#define  FLASH_INF_H

#define	FLASH_APPVALIDFLAG_ADDRESS		0xC4DF80U    	//0xC4E000U-0x80
#define	FLASH_FingerPrintInf_ADDRESS	0xC4DF80U
#define	FLASH_ProgCounter_ADDRESS	    0xC4DF89U
#define	FLASH_AppValidFlag_ADDRESS	    0xC4DFFCU

#define	FLASH_LIMIT_ADDRESS		        0xC4E000U//0xC4E000U C48000U
#define	FLASH_APPENTRY_ADDRESS	        0xc06000U		//Ó¦ÓÃ³ÌÐòÈë¿ÚµØÖ·
#define FLASH_USERSTART_ADDRESS         0xc06000U
/* Fixed RSA signature location (Manu APP check): the SHA-256 digest covers the Flash
   range FLASH_SIGNEDAPP_START_ADDRESS..FLASH_SIGNATURE_ADDRESS-1 (APP data plus its
   0xFF padding); the 256-byte RSA signature sits at FLASH_SIGNATURE_ADDRESS. */
#define FLASH_SIGNEDAPP_START_ADDRESS   0xc10000U
#define FLASH_SIGNATURE_ADDRESS        0xc4de80U

/* 24 KiB Boot layout: the first APP span ends before the MCU configuration sector.
   Range ends are exclusive. The APP execution entry remains 0xC10000. */
#define FLASH_APP_LOW_END_ADDRESS      0xc0f000UL
#define FLASH_APP_HIGH_START_ADDRESS   0xc10000UL
#define FLASH_APP_RANGE_VALID(a,n) \
    (((a) >= FLASH_USERSTART_ADDRESS) && ((a) < FLASH_LIMIT_ADDRESS) && \
     ((n) > 0UL) && ((n) <= (FLASH_LIMIT_ADDRESS - (a))) && \
     (((a) >= FLASH_APP_HIGH_START_ADDRESS) || \
      (((a) < FLASH_APP_LOW_END_ADDRESS) && ((n) <= (FLASH_APP_LOW_END_ADDRESS - (a))))))
/* Preserve the tested Manu signed image format; the low span is not signed.
   The last 128-byte APP status page is written by Boot, not by Manu download. */
#define FLASH_MANU_DOWNLOAD_RANGE_VALID(a,n) \
    (FLASH_APP_RANGE_VALID((a),(n)) && ((a) >= FLASH_SIGNEDAPP_START_ADDRESS) && \
     ((a) < FLASH_APPVALIDFLAG_ADDRESS) && ((n) <= (FLASH_APPVALIDFLAG_ADDRESS - (a))))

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
