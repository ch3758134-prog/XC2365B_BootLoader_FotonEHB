#ifndef PARTINFO_H
#define PARTINFO_H

#include "Bootload_Inf.h"

/* Boot-owned page outside FLASH_LIMIT_ADDRESS (APP erase upper bound). */
#define PARTINFO_FLASH_ADDR    0xC4F000UL
#define PARTINFO_PAGE_SIZE     128U
#define PARTINFO_DATA_SIZE     66U

#define APP_F18A_ADDR          0xC47E00UL
#define APP_F197_ADDR          0xC47E40UL
#define APP_F187_ADDR          0xC47E80UL
#define APP_F189_ADDR          0xC47EA0UL
#define APP_F191_ADDR          0xC47EC0UL

#define PARTINFO_F18A_OFFSET   0x00U
#define PARTINFO_F197_OFFSET   0x05U
#define PARTINFO_F187_OFFSET   0x13U
#define PARTINFO_F189_OFFSET   0x20U
#define PARTINFO_F191_OFFSET   0x31U

#define PARTINFO_F18A_SIZE     5U
#define PARTINFO_F197_SIZE     14U
#define PARTINFO_F187_SIZE     13U
#define PARTINFO_F189_SIZE     17U
#define PARTINFO_F191_SIZE     17U

/* Called only after the existing programming checks pass. */
boolean PartInfo_Update(void);
/* TRUE: stored data available; FALSE: erased record or unknown DID. */
boolean PartInfo_Read(uint16 did, uint8 *data, uint16 *length);

#endif
