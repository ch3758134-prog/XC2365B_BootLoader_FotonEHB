/*
 * SA_Algorithm.h
 *
 *  Created on: 2017-4-10
 *      Author: dawad
 */

#ifndef SA_ALGORITHM_H_
#define SA_ALGORITHM_H_


extern uint32 ui32_ChecksumValue;
extern uint32 ui32_RoutineProgDataCrc;
uint32 calculate_Checksum (uint32 uChecksumValue,void *pStart, uint32 uSize);
uint32 calculate_Crc32 (uint32 crcValue,uint8 *data, uint32 len);
#define RSA2048_SIGNATURE_SIZE 256U
#define SHA256_DIGEST_SIZE 32U

void Sha256_Init(void);
void Sha256_Update(const uint8 *data, uint16 length);
void Sha256_Final(uint8 *digest);
boolean AppSignature_Verify(const uint8 *signature, const uint8 *digest);
u8 seedToKey_Cortex(u8 *seed, u8 length, u8 *key);
u8 seedToKey_FotonEHB(u8 *Seed, u8 length, u8 *Key);
unsigned char cal_crc_table(unsigned char *ptr, unsigned char len);
#endif /* SA_ALGORITHM_H_ */
