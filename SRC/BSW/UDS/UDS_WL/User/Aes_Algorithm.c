/*----------------------------------------------------------------------------------------------------*/
/*
File Name：  	uds_AES_Self.c
Author：        	任智强
Version：      	V1.00.0000
Comment：  	定义AES算法函数
History：   	V1.00.0000      	20140122                            初始版本

*/
#include "Uds_User_Include.h"


uint32 ui32_RoutineProgDataCrc = 0;
uint32 calculate_Crc32 (uint32 crcValue,uint8 *data, uint32 len)
{
    int dataIdx;
    int bitLoop;
    uint8  aData = 0;

    for (dataIdx = 0; dataIdx < len; dataIdx++)
    {
    	aData = data[dataIdx];
    	crcValue = crcValue ^ aData;
        for (bitLoop = 0; bitLoop < 8; bitLoop++)
        {
        	  if (crcValue & 0x00000001)
					crcValue = (crcValue >> 1) ^ 0xedb88320;
			  else
					crcValue >>= 1;
        }
    }
    return crcValue;
}




u8 seedToKey_Cortex(u8 *seed, u8 length, u8 *key)
{
    u8 i;
    union{
             u8  byte[4];
             u32 wort;
          }seedlokal;
    const u32 mask = 0xC2DFF1C2;
    if (seed[0] == 0 && seed[1] == 0 && seed[2] == 0 && seed[3] == 0 )
    {

           return FALSE;
    }
    else
    {
           seedlokal.wort = ((u32)seed[0] << 24) + ((u32)seed[1] << 16) +((u32)seed[2] << 8) + (u32)seed[3];
           for (i=0; i<35; i++)
           {
              if (seedlokal.wort & 0x80000000)
              {
                  seedlokal.wort = seedlokal.wort << 1;
                  seedlokal.wort = seedlokal.wort ^ mask;
              }
              else
                            {
                                seedlokal.wort = seedlokal.wort << 1;
                            }
                     }
           for (i=0; i<length; i++)
           {
             key[3-i] = seedlokal.byte[i];
           }                                                            //Byte order
    }
    return TRUE;
}

u8 seedToKey_FotonEHB(u8 *seed, u8 length, u8 *key)
{
	u8 a,b,c,d;
	a = 0x3E;
	b = 0xD4;
	c = 0x2A;
	d = 0x3B;

	/*计算Key*/
	key[0] = (a * (seed[0] * seed[0])) + (b * (seed[1] * seed[1])) + (c * (seed[0] * seed[1]));
	key[1] = (a * seed[0]) + (b * seed[1]) + (d * (seed[0] * seed[1]));
	key[2] = (a * (seed[2] * seed[3])) + (b * (seed[3] * seed[3])) + (c * (seed[2] * seed[3]));
	key[3] = (a * (seed[2] * seed[3])) + (b * seed[3]) + (d * (seed[2] * seed[3]));

	return 1;
}



