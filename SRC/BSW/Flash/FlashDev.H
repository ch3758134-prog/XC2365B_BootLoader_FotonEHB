
#ifndef _FLASHDEV_H_
#define _FLASHDEV_H_

//uword Flash_Check (void) ;
uword Flash_Init (ulong adr);
uword Flash_erase_sector (ulong ulSector_Addr) ;
uword Flash_erase_page (ulong ulPage_Addr) ;
uword Flash_ProgramPage (ulong page_adr, void *buf);
unsigned char ReadSpecAddr (unsigned long adr);
#endif
