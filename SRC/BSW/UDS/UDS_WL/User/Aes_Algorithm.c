/*----------------------------------------------------------------------------------------------------*/
/*
File Name：  	uds_AES_Self.c
Author：        	任智强
Version：      	V1.00.0000
Comment：  	定义AES算法函数
History：   	V1.00.0000      	20140122                            初始版本

*/
#include "Uds_User_Include.h"
#include "WDT.h"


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



#pragma section code=boot_crypto_{name}

/* SHA256 + RSA-2048 PKCS#1 v1.5 verification */
#define RSA2048_LIMBS 128U
#define RSA2048_MONT_PRODUCT_LIMBS (2U * RSA2048_LIMBS + 2U)
#define RSA2048_DIGESTINFO_PREFIX_SIZE 19U
#define RSA2048_PKCS1_V15_HEADER_SIZE 2U
#define RSA2048_PKCS1_V15_MIN_PADDING_SIZE 8U
#define RSA2048_PKCS1_V15_BLOCK_TYPE 0x01U
#define RSA2048_PKCS1_V15_PADDING_BYTE 0xFFU
#define RSA2048_PKCS1_V15_SEPARATOR 0x00U

/* Application signature verification key configuration.
   PKCS#1 v1.5 with SHA-256, public exponent 65537.
   Key used by the signing tool; SHA-256 of the modulus (big-endian 256 bytes):
   438115b39235f7cc40b61c295acfb2e308f6a7606b0c1892d72669a1273fc2d5 */
static const uint16 appRsa2048Modulus[RSA2048_LIMBS] =
{
    0x110FU, 0xE9E9U, 0x446EU, 0x4DEFU, 0x498CU, 0x1280U, 0xA388U, 0xA5D9U,
    0x4CE6U, 0x446FU, 0x2B8BU, 0x9126U, 0xB982U, 0xF5F0U, 0x174FU, 0xB6B7U,
    0x8124U, 0x010AU, 0xE7DBU, 0x23E8U, 0xC704U, 0x8AC5U, 0x9E51U, 0xBFEFU,
    0xEA73U, 0xC975U, 0x367FU, 0xA96DU, 0x2A2EU, 0x6ED7U, 0x0BFFU, 0x80DDU,
    0xA09EU, 0x5179U, 0x1920U, 0x72A0U, 0x1FB4U, 0xE085U, 0x5B95U, 0xF755U,
    0x69F7U, 0x1721U, 0x5405U, 0x5937U, 0x6754U, 0x8D9AU, 0x7E3BU, 0xAD59U,
    0x5B6BU, 0x8372U, 0x9610U, 0xACB1U, 0x80A7U, 0x8A15U, 0x3161U, 0x7B20U,
    0x62F7U, 0x66C3U, 0xAE6CU, 0x109EU, 0x90E6U, 0x7B80U, 0xBE19U, 0x788FU,
    0x5EB9U, 0x47B6U, 0xE6A3U, 0x2D24U, 0x38D0U, 0x1DA0U, 0x1A69U, 0xEB56U,
    0x49EFU, 0xA3D7U, 0x09A2U, 0xD31CU, 0x0CF2U, 0xA458U, 0x71DDU, 0x18CAU,
    0x7517U, 0xE07BU, 0x3E17U, 0x25ABU, 0xAF15U, 0xEBBCU, 0xFB09U, 0x54E2U,
    0x5157U, 0x409FU, 0xE9E2U, 0x5E71U, 0xB347U, 0x8E43U, 0x8301U, 0x69F8U,
    0x3D5FU, 0x9F5DU, 0x2AACU, 0xD4B7U, 0xB845U, 0x0527U, 0x1999U, 0xA3D2U,
    0xDDC1U, 0xCCF1U, 0x85DEU, 0x3006U, 0x3BAAU, 0xCD4AU, 0x0BA8U, 0xF29CU,
    0xDA94U, 0xFED5U, 0x61E0U, 0x2A88U, 0xF72CU, 0x196EU, 0x3273U, 0xDB0BU,
    0x875CU, 0xE743U, 0xE5FAU, 0x2C33U, 0xBFA0U, 0x97E7U, 0xFE11U, 0xAC17U
};

static const uint16 appRsa2048R2[RSA2048_LIMBS] =
{
    0x5BEBU, 0xA232U, 0x1A8EU, 0x4412U, 0x8283U, 0xE532U, 0x0976U, 0xF0BBU,
    0x8D08U, 0xCBCCU, 0xE289U, 0x7434U, 0x43C2U, 0xEA19U, 0xD818U, 0x94DAU,
    0xFE71U, 0x299AU, 0x3570U, 0x400FU, 0xFD3DU, 0xF37EU, 0x06C0U, 0xC28FU,
    0xC3ADU, 0xB05DU, 0xDDEDU, 0x5475U, 0xF979U, 0x72C6U, 0xA9E0U, 0xFC50U,
    0x4212U, 0x028AU, 0xFB3DU, 0x55D5U, 0x72DFU, 0x49E2U, 0x1297U, 0x69D2U,
    0xB0B7U, 0x05E0U, 0x80BAU, 0xFEE7U, 0x278FU, 0xA598U, 0x2C70U, 0x2618U,
    0xE487U, 0x9EBBU, 0x1C32U, 0xE25DU, 0xBCDAU, 0xD4ACU, 0x55C6U, 0xAA47U,
    0xF592U, 0xD569U, 0x504EU, 0x92B4U, 0x8A25U, 0x1DC4U, 0xF239U, 0xCB42U,
    0x79A7U, 0xDE2FU, 0xE793U, 0x1B60U, 0xA989U, 0x4938U, 0x0EDBU, 0x0E3EU,
    0x4A1CU, 0xF69DU, 0xBE35U, 0x10CEU, 0xBCC5U, 0x05B0U, 0x44D2U, 0xFC73U,
    0x53F5U, 0x57F8U, 0xCE04U, 0xB12AU, 0xA75FU, 0x79CEU, 0xCBD9U, 0x0343U,
    0x9636U, 0x0686U, 0xEB62U, 0xE26FU, 0x1C14U, 0xC9F8U, 0xA164U, 0x1A5DU,
    0xED29U, 0xB351U, 0xA101U, 0xFC93U, 0xE675U, 0x836CU, 0x7B29U, 0x4BF3U,
    0x2C74U, 0x4C14U, 0x4DFBU, 0xAF43U, 0x2B46U, 0x4292U, 0xA6F3U, 0xD24DU,
    0x8654U, 0xD1A6U, 0xEC0EU, 0xF854U, 0x3806U, 0x6E78U, 0xC713U, 0x004EU,
    0xA206U, 0x8DEEU, 0x3AC4U, 0xE5E7U, 0x8C7EU, 0x687CU, 0xD2C2U, 0x005BU
};

static const uint16 appRsa2048N0Prime = 0x4211U;
static const uint32 appRsa2048Exponent = 65537UL;

static const uint8 sha256_DigestInfoPrefix[RSA2048_DIGESTINFO_PREFIX_SIZE] =
{
    0x30U,0x31U,0x30U,0x0DU,0x06U,0x09U,0x60U,0x86U,0x48U,0x01U,
    0x65U,0x03U,0x04U,0x02U,0x01U,0x05U,0x00U,0x04U,0x20U
};

static const uint32 sha256_K[64] =
{
    0x428A2F98UL,0x71374491UL,0xB5C0FBCFUL,0xE9B5DBA5UL,0x3956C25BUL,0x59F111F1UL,0x923F82A4UL,0xAB1C5ED5UL,
    0xD807AA98UL,0x12835B01UL,0x243185BEUL,0x550C7DC3UL,0x72BE5D74UL,0x80DEB1FEUL,0x9BDC06A7UL,0xC19BF174UL,
    0xE49B69C1UL,0xEFBE4786UL,0x0FC19DC6UL,0x240CA1CCUL,0x2DE92C6FUL,0x4A7484AAUL,0x5CB0A9DCUL,0x76F988DAUL,
    0x983E5152UL,0xA831C66DUL,0xB00327C8UL,0xBF597FC7UL,0xC6E00BF3UL,0xD5A79147UL,0x06CA6351UL,0x14292967UL,
    0x27B70A85UL,0x2E1B2138UL,0x4D2C6DFCUL,0x53380D13UL,0x650A7354UL,0x766A0ABBUL,0x81C2C92EUL,0x92722C85UL,
    0xA2BFE8A1UL,0xA81A664BUL,0xC24B8B70UL,0xC76C51A3UL,0xD192E819UL,0xD6990624UL,0xF40E3585UL,0x106AA070UL,
    0x19A4C116UL,0x1E376C08UL,0x2748774CUL,0x34B0BCB5UL,0x391C0CB3UL,0x4ED8AA4AUL,0x5B9CCA4FUL,0x682E6FF3UL,
    0x748F82EEUL,0x78A5636FUL,0x84C87814UL,0x8CC70208UL,0x90BEFFFAUL,0xA4506CEBUL,0xBEF9A3F7UL,0xC67178F2UL
};

static uint32 sha256_state[8];
static uint32 sha256_schedule[64];
static uint8 sha256_block[64];
static uint16 sha256_buffered;
static uint32 sha256_totalBytes;
static uint8 sha256_finalDigest[SHA256_DIGEST_SIZE];
static boolean sha256_finalized;

static uint32 Sha256_RotateRight(uint32 value, uint16 count)
{
    return (value >> count) | (value << (32U - count));
}

static void Sha256_Transform(const uint8 *block)
{
    uint16 i;
    uint32 a,b,c,d,e,f,g,h,t1,t2,s0,s1,choice,majority;

    for(i = 0U; i < 16U; i++)
    {
        sha256_schedule[i] = ((uint32)block[(i * 4U)] << 24) |
                             ((uint32)block[(i * 4U) + 1U] << 16) |
                             ((uint32)block[(i * 4U) + 2U] << 8) |
                             (uint32)block[(i * 4U) + 3U];
    }
    for(i = 16U; i < 64U; i++)
    {
        s0 = Sha256_RotateRight(sha256_schedule[i - 15U], 7U) ^
             Sha256_RotateRight(sha256_schedule[i - 15U], 18U) ^
             (sha256_schedule[i - 15U] >> 3);
        s1 = Sha256_RotateRight(sha256_schedule[i - 2U], 17U) ^
             Sha256_RotateRight(sha256_schedule[i - 2U], 19U) ^
             (sha256_schedule[i - 2U] >> 10);
        sha256_schedule[i] = sha256_schedule[i - 16U] + s0 + sha256_schedule[i - 7U] + s1;
    }

    a = sha256_state[0]; b = sha256_state[1]; c = sha256_state[2]; d = sha256_state[3];
    e = sha256_state[4]; f = sha256_state[5]; g = sha256_state[6]; h = sha256_state[7];
    for(i = 0U; i < 64U; i++)
    {
        s1 = Sha256_RotateRight(e, 6U) ^ Sha256_RotateRight(e, 11U) ^ Sha256_RotateRight(e, 25U);
        choice = (e & f) ^ ((~e) & g);
        t1 = h + s1 + choice + sha256_K[i] + sha256_schedule[i];
        s0 = Sha256_RotateRight(a, 2U) ^ Sha256_RotateRight(a, 13U) ^ Sha256_RotateRight(a, 22U);
        majority = (a & b) ^ (a & c) ^ (b & c);
        t2 = s0 + majority;
        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    sha256_state[0] += a; sha256_state[1] += b; sha256_state[2] += c; sha256_state[3] += d;
    sha256_state[4] += e; sha256_state[5] += f; sha256_state[6] += g; sha256_state[7] += h;
}

void Sha256_Init(void)
{
    sha256_state[0] = 0x6A09E667UL; sha256_state[1] = 0xBB67AE85UL;
    sha256_state[2] = 0x3C6EF372UL; sha256_state[3] = 0xA54FF53AUL;
    sha256_state[4] = 0x510E527FUL; sha256_state[5] = 0x9B05688CUL;
    sha256_state[6] = 0x1F83D9ABUL; sha256_state[7] = 0x5BE0CD19UL;
    sha256_buffered = 0U;
    sha256_totalBytes = 0UL;
    sha256_finalized = FALSE;
}

void Sha256_Update(const uint8 *data, uint16 length)
{
    uint16 i;
    if((sha256_finalized != FALSE) || (data == 0)) return;
    sha256_totalBytes += (uint32)length;
    for(i = 0U; i < length; i++)
    {
        sha256_block[sha256_buffered] = data[i];
        sha256_buffered++;
        if(sha256_buffered == 64U)
        {
            Sha256_Transform(sha256_block);
            sha256_buffered = 0U;
        }
    }
}

void Sha256_Final(uint8 *digest)
{
    uint16 i;
    uint32 bitLengthLow;
    uint32 bitLengthHigh;

    if(digest == 0) return;
    if(sha256_finalized != FALSE)
    {
        for(i = 0U; i < SHA256_DIGEST_SIZE; i++) digest[i] = sha256_finalDigest[i];
        return;
    }
    bitLengthLow = sha256_totalBytes << 3;
    bitLengthHigh = sha256_totalBytes >> 29;

    sha256_block[sha256_buffered++] = 0x80U;
    if(sha256_buffered > 56U)
    {
        while(sha256_buffered < 64U) sha256_block[sha256_buffered++] = 0U;
        Sha256_Transform(sha256_block);
        sha256_buffered = 0U;
    }
    while(sha256_buffered < 56U) sha256_block[sha256_buffered++] = 0U;
    sha256_block[56] = (uint8)(bitLengthHigh >> 24);
    sha256_block[57] = (uint8)(bitLengthHigh >> 16);
    sha256_block[58] = (uint8)(bitLengthHigh >> 8);
    sha256_block[59] = (uint8)bitLengthHigh;
    sha256_block[60] = (uint8)(bitLengthLow >> 24);
    sha256_block[61] = (uint8)(bitLengthLow >> 16);
    sha256_block[62] = (uint8)(bitLengthLow >> 8);
    sha256_block[63] = (uint8)bitLengthLow;
    Sha256_Transform(sha256_block);

    for(i = 0U; i < 8U; i++)
    {
        sha256_finalDigest[(i * 4U)] = (uint8)(sha256_state[i] >> 24);
        sha256_finalDigest[(i * 4U) + 1U] = (uint8)(sha256_state[i] >> 16);
        sha256_finalDigest[(i * 4U) + 2U] = (uint8)(sha256_state[i] >> 8);
        sha256_finalDigest[(i * 4U) + 3U] = (uint8)sha256_state[i];
    }
    for(i = 0U; i < SHA256_DIGEST_SIZE; i++) digest[i] = sha256_finalDigest[i];
    sha256_finalized = TRUE;
}

static uint16 rsa2048_product[RSA2048_MONT_PRODUCT_LIMBS];
static uint16 rsa2048_input[RSA2048_LIMBS];
static uint16 rsa2048_base[RSA2048_LIMBS];
static uint16 rsa2048_power[RSA2048_LIMBS];
static uint16 rsa2048_one[RSA2048_LIMBS];
static uint8 rsa2048_encodedMessage[RSA2048_SIGNATURE_SIZE];

static boolean Rsa2048_MontgomeryMultiply(const uint16 *a, const uint16 *b, uint16 *result, const uint16 *modulus, uint16 n0Prime)
{
    uint16 i,j;
    uint16 multiplier;
    uint16 highWord;
    uint16 subtractResult;
    uint16 borrow;
    uint32 carry;
    uint32 value;
    uint32 subtrahend;
    uint16 k;

    for(i = 0U; i < RSA2048_MONT_PRODUCT_LIMBS; i++) rsa2048_product[i] = 0U;
    for(i = 0U; i < RSA2048_LIMBS; i++)
    {
        carry = 0UL;
        for(j = 0U; j < RSA2048_LIMBS; j++)
        {
            k = i + j;
            value = (uint32)rsa2048_product[k] + ((uint32)a[i] * (uint32)b[j]) + carry;
            rsa2048_product[k] = (uint16)value;
            carry = value >> 16;
        }
        if((i & 0x000FU) == 0U) WDT_vServiceWDT();
        k = i + RSA2048_LIMBS;
        while((carry != 0UL) && (k < RSA2048_MONT_PRODUCT_LIMBS))
        {
            value = (uint32)rsa2048_product[k] + carry;
            rsa2048_product[k] = (uint16)value;
            carry = value >> 16;
            k++;
        }
        if(carry != 0UL) return FALSE;
    }

    for(i = 0U; i < RSA2048_LIMBS; i++)
    {
        multiplier = (uint16)((uint32)rsa2048_product[i] * (uint32)n0Prime);
        carry = 0UL;
        for(j = 0U; j < RSA2048_LIMBS; j++)
        {
            k = i + j;
            value = (uint32)rsa2048_product[k] + ((uint32)multiplier * (uint32)modulus[j]) + carry;
            rsa2048_product[k] = (uint16)value;
            carry = value >> 16;
        }
        if((i & 0x000FU) == 0U) WDT_vServiceWDT();
        k = i + RSA2048_LIMBS;
        while((carry != 0UL) && (k < RSA2048_MONT_PRODUCT_LIMBS))
        {
            value = (uint32)rsa2048_product[k] + carry;
            rsa2048_product[k] = (uint16)value;
            carry = value >> 16;
            k++;
        }
        if(carry != 0UL) return FALSE;
    }

    if(rsa2048_product[(2U * RSA2048_LIMBS) + 1U] != 0U) return FALSE;
    for(i = 0U; i < RSA2048_LIMBS; i++) result[i] = rsa2048_product[RSA2048_LIMBS + i];

    highWord = rsa2048_product[2U * RSA2048_LIMBS];
    subtractResult = (highWord != 0U) ? TRUE : FALSE;
    if(subtractResult == FALSE)
    {
        for(i = RSA2048_LIMBS; i > 0U; i--)
        {
            if(result[i - 1U] > modulus[i - 1U])
            {
                subtractResult = TRUE;
                break;
            }
            if(result[i - 1U] < modulus[i - 1U]) break;
            if(i == 1U) subtractResult = TRUE;
        }
    }
    if(subtractResult != FALSE)
    {
        borrow = 0U;
        for(i = 0U; i < RSA2048_LIMBS; i++)
        {
            subtrahend = (uint32)modulus[i] + (uint32)borrow;
            value = (uint32)result[i];
            if(value < subtrahend)
            {
                result[i] = (uint16)(value + 0x10000UL - subtrahend);
                borrow = 1U;
            }
            else
            {
                result[i] = (uint16)(value - subtrahend);
                borrow = 0U;
            }
        }
        if(highWord < borrow) return FALSE;
        highWord = (uint16)(highWord - borrow);
    }
    if(highWord != 0U) return FALSE;
    return TRUE;
}

static boolean Rsa2048_VerifyEncodedDigest(const uint8 *encodedMessage, const uint8 *digest)
{
    uint16 i;
    uint16 position;
    uint8 mismatch = 0U;

    if((encodedMessage[0] != RSA2048_PKCS1_V15_SEPARATOR) || (encodedMessage[1] != RSA2048_PKCS1_V15_BLOCK_TYPE)) return FALSE;
    position = RSA2048_PKCS1_V15_HEADER_SIZE;
    while((position < RSA2048_SIGNATURE_SIZE) && (encodedMessage[position] == RSA2048_PKCS1_V15_PADDING_BYTE)) position++;
    if((position < (RSA2048_PKCS1_V15_HEADER_SIZE + RSA2048_PKCS1_V15_MIN_PADDING_SIZE)) ||
       (position >= RSA2048_SIGNATURE_SIZE) ||
       (encodedMessage[position] != RSA2048_PKCS1_V15_SEPARATOR)) return FALSE;
    position++;
    if((RSA2048_SIGNATURE_SIZE - position) != (RSA2048_DIGESTINFO_PREFIX_SIZE + SHA256_DIGEST_SIZE)) return FALSE;
    for(i = 0U; i < RSA2048_DIGESTINFO_PREFIX_SIZE; i++) mismatch |= (uint8)(encodedMessage[position + i] ^ sha256_DigestInfoPrefix[i]);
    position += RSA2048_DIGESTINFO_PREFIX_SIZE;
    for(i = 0U; i < SHA256_DIGEST_SIZE; i++) mismatch |= (uint8)(encodedMessage[position + i] ^ digest[i]);
    return (mismatch == 0U) ? TRUE : FALSE;
}

static boolean Rsa2048_VerifySha256(const uint8 *signature, const uint8 *digest, const uint16 *modulus, const uint16 *r2, uint16 n0Prime, uint32 exponent)
{
    uint16 i;
    uint32 exponentMask;
    boolean exponentStarted = FALSE;
    if((signature == 0) || (digest == 0) || (modulus == 0) || (r2 == 0) || (exponent == 0UL)) return FALSE;

    for(i = 0U; i < RSA2048_LIMBS; i++)
    {
        rsa2048_input[i] = ((uint16)signature[(RSA2048_SIGNATURE_SIZE - 2U) - (i * 2U)] << 8) |
                           (uint16)signature[(RSA2048_SIGNATURE_SIZE - 1U) - (i * 2U)];
    }
    for(i = RSA2048_LIMBS; i > 0U; i--)
    {
        if(rsa2048_input[i - 1U] > modulus[i - 1U]) return FALSE;
        if(rsa2048_input[i - 1U] < modulus[i - 1U]) break;
        if(i == 1U) return FALSE;
    }

    if(Rsa2048_MontgomeryMultiply(rsa2048_input, r2, rsa2048_base, modulus, n0Prime) == FALSE) return FALSE;
    exponentMask = 0x80000000UL;
    while(exponentMask != 0UL)
    {
        if(exponentStarted == FALSE)
        {
            if((exponent & exponentMask) != 0UL)
            {
                for(i = 0U; i < RSA2048_LIMBS; i++) rsa2048_power[i] = rsa2048_base[i];
                exponentStarted = TRUE;
            }
        }
        else
        {
            if(Rsa2048_MontgomeryMultiply(rsa2048_power, rsa2048_power, rsa2048_power, modulus, n0Prime) == FALSE) return FALSE;
            if((exponent & exponentMask) != 0UL)
            {
                if(Rsa2048_MontgomeryMultiply(rsa2048_power, rsa2048_base, rsa2048_power, modulus, n0Prime) == FALSE) return FALSE;
            }
        }
        exponentMask >>= 1;
    }
    if(exponentStarted == FALSE) return FALSE;
    for(i = 0U; i < RSA2048_LIMBS; i++) rsa2048_one[i] = 0U;
    rsa2048_one[0] = 1U;
    if(Rsa2048_MontgomeryMultiply(rsa2048_power, rsa2048_one, rsa2048_power, modulus, n0Prime) == FALSE) return FALSE;

    for(i = 0U; i < RSA2048_LIMBS; i++)
    {
        rsa2048_encodedMessage[(RSA2048_SIGNATURE_SIZE - 1U) - (i * 2U)] = (uint8)rsa2048_power[i];
        rsa2048_encodedMessage[(RSA2048_SIGNATURE_SIZE - 2U) - (i * 2U)] = (uint8)(rsa2048_power[i] >> 8);
    }
    return Rsa2048_VerifyEncodedDigest(rsa2048_encodedMessage, digest);
}

boolean AppSignature_Verify(const uint8 *signature, const uint8 *digest)
{
    return Rsa2048_VerifySha256(signature, digest, appRsa2048Modulus, appRsa2048R2,
                                appRsa2048N0Prime, appRsa2048Exponent);
}

#pragma endsection
