#include "PartInfo.h"
#include "WDT.h"

typedef struct
{
    uint16 did;
    uint32 appAddress;
    uint8 offset;
    uint8 length;
} PartInfoField;

#define PARTINFO_FIELD_COUNT 5U

static const PartInfoField fields[PARTINFO_FIELD_COUNT] =
{
    {0xF18AU, APP_F18A_ADDR, PARTINFO_F18A_OFFSET, PARTINFO_F18A_SIZE},
    {0xF197U, APP_F197_ADDR, PARTINFO_F197_OFFSET, PARTINFO_F197_SIZE},
    {0xF187U, APP_F187_ADDR, PARTINFO_F187_OFFSET, PARTINFO_F187_SIZE},
    {0xF189U, APP_F189_ADDR, PARTINFO_F189_OFFSET, PARTINFO_F189_SIZE},
    {0xF191U, APP_F191_ADDR, PARTINFO_F191_OFFSET, PARTINFO_F191_SIZE}
};

/* Flash_ProgramPage reads 64 words; use word-aligned RAM storage. */
static uint16 pageWords[PARTINFO_PAGE_SIZE / 2U];

boolean PartInfo_Update(void)
{
    uint16 i;
    uint16 j;
    uint8 *page;
    uint8 irq;
    uint8 error;
    boolean different;
    boolean populated;

    page = (uint8*)pageWords;
    for(i = 0U; i < PARTINFO_PAGE_SIZE; i++)
    {
        page[i] = 0xFFU;
    }
    for(i = 0U; i < PARTINFO_FIELD_COUNT; i++)
    {
        for(j = 0U; j < fields[i].length; j++)
        {
            page[fields[i].offset + j] =
                Fls_Read(fields[i].appAddress + (uint32)j);
        }
    }

    different = FALSE;
    populated = FALSE;
    for(i = 0U; i < PARTINFO_DATA_SIZE; i++)
    {
        if(page[i] != 0xFFU)
        {
            populated = TRUE;
        }
        if(page[i] != Fls_Read(PARTINFO_FLASH_ADDR + (uint32)i))
        {
            different = TRUE;
        }
    }
    /* An entirely erased APP DID record is not new part information. */
    if(populated != TRUE)
    {
        return FALSE;
    }
    if(different != TRUE)
    {
        return TRUE;
    }

    /* Do not call Fls_Erase(): it erases APP sectors and the valid flag.
       Only this one page is owned by PartInfo. */
    irq = (uint8)PSW_IEN;
    DisableInterrupts;
    WDT_vServiceWDT();
    error = (uint8)Flash_erase_page(PARTINFO_FLASH_ADDR);
    if(error == 0U)
    {
        WDT_vServiceWDT();
        error = (uint8)Flash_ProgramPage(PARTINFO_FLASH_ADDR, page);
    }
    WDT_vServiceWDT();
    PSW_IEN = irq;
    if(error != 0U)
    {
        return FALSE;
    }
    for(i = 0U; i < PARTINFO_PAGE_SIZE; i++)
    {
        if(Fls_Read(PARTINFO_FLASH_ADDR + (uint32)i) != page[i])
        {
            return FALSE;
        }
    }
    return TRUE;
}

boolean PartInfo_Read(uint16 did, uint8 *data, uint16 *length)
{
    uint16 i;
    uint16 j;
    boolean populated;

    *length = 0U;
    populated = FALSE;
    for(i = 0U; i < PARTINFO_DATA_SIZE; i++)
    {
        if(Fls_Read(PARTINFO_FLASH_ADDR + (uint32)i) != 0xFFU)
        {
            populated = TRUE;
            break;
        }
    }
    if(populated != TRUE)
    {
        return FALSE;
    }

    for(i = 0U; i < PARTINFO_FIELD_COUNT; i++)
    {
        if(fields[i].did == did)
        {
            for(j = 0U; j < fields[i].length; j++)
            {
                data[j] = Fls_Read(PARTINFO_FLASH_ADDR +
                                   (uint32)fields[i].offset + (uint32)j);
            }
            *length = fields[i].length;
            return TRUE;
        }
    }
    return FALSE;
}
