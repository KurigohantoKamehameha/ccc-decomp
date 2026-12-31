#include "save_cipher.h"

#include "../codec/aes.h"

#include <string.h>

#define BLOCK CIPHER_BLOCK

// The same numbers in every PSP
static const uint8_t s_SeedKey[BLOCK] = {0x5D, 0xC7, 0x11, 0x39, 0xD0, 0x19, 0x38, 0xBC, 0x02, 0x7F, 0xDD, 0xDC, 0xB0, 0x83, 0x7D, 0x9D};
static const uint8_t s_DataKey[BLOCK] = {0x03, 0xB3, 0x02, 0xE8, 0x5F, 0xF3, 0x81, 0xB1, 0x3B, 0x8D, 0xAA, 0x2A, 0x90, 0xFF, 0x5E, 0x61};
static const uint8_t s_CheckKey[BLOCK] = {0x32, 0x29, 0x5B, 0xD5, 0xEA, 0xF7, 0xA3, 0x42, 0x16, 0xC8, 0x8E, 0x48, 0xFF, 0x50, 0xD3, 0x71};
static const uint8_t s_SeedBefore[BLOCK] = {0xEC, 0x6D, 0x29, 0x59, 0x26, 0x35, 0xA5, 0x7F, 0x97, 0x2A, 0x0D, 0xBC, 0xA3, 0x26, 0x33, 0x00};
static const uint8_t s_SeedAfter[BLOCK] = {0x70, 0x44, 0xA3, 0xAE, 0xEF, 0x5D, 0xA5, 0xF2, 0x85, 0x7F, 0xF2, 0xD6, 0x94, 0xF5, 0x36, 0x3B};
static const uint8_t s_CheckMask[BLOCK] = {0xCB, 0x15, 0xF4, 0x07, 0xF9, 0x6A, 0x52, 0x3C, 0x04, 0xB9, 0xB2, 0xEE, 0x5C, 0x53, 0xFA, 0x86};

// The checksum is a CMAC over whole blocks, followed by one more step with the key of the game.
static int HasChecksum(const uint8_t *file, int size, const uint8_t gameKey[BLOCK], const uint8_t checksum[BLOCK])
{
    uint8_t sum[BLOCK] = {0}, last[BLOCK] = {0};
    Aes aes;
    int at, i;
    Aes_SetKey(&aes, s_CheckKey);
    Aes_Encrypt(&aes, last);
    for (i = 0; i < BLOCK; i++)
        sum[i] = (uint8_t)(last[i] << 1 | (i < BLOCK - 1 ? last[i + 1] >> 7 : 0));
    sum[BLOCK - 1] ^= last[0] & 0x80 ? 0x87 : 0;
    memcpy(last, sum, BLOCK);
    memset(sum, 0, BLOCK);
    for (at = 0; at < size; at += BLOCK) {
        Aes_Xor(sum, file + at);
        if (at + BLOCK == size)
            Aes_Xor(sum, last);
        Aes_Encrypt(&aes, sum);
    }
    Aes_Xor(sum, s_CheckMask);
    Aes_Xor(sum, gameKey);
    Aes_Encrypt(&aes, sum);
    return !memcmp(sum, checksum, BLOCK);
}

int SaveCipher_Open(uint8_t *file, int size, const uint8_t gameKey[BLOCK], const uint8_t checksum[BLOCK])
{
    const int whole = (size + BLOCK - 1) & ~(BLOCK - 1);
    uint8_t counter[BLOCK], before[BLOCK] = {0};
    uint32_t number = 1;
    Aes aes;
    int at;
    if (size <= BLOCK)
        return 0;
    memset(file + size, 0, whole - size);
    if (!HasChecksum(file, whole, gameKey, checksum))
        return 0;
    memcpy(counter, file, BLOCK);
    Aes_Xor(counter, gameKey);
    Aes_Xor(counter, s_SeedBefore);
    Aes_SetKey(&aes, s_SeedKey);
    Aes_Decrypt(&aes, counter);
    Aes_Xor(counter, s_SeedAfter);
    Aes_SetKey(&aes, s_DataKey);
    for (at = 0; at + BLOCK < whole; at += BLOCK, number++) {
        uint8_t stream[BLOCK];
        int i;
        for (i = 0; i < 4; i++)
            counter[12 + i] = (uint8_t)(number >> i * 8);
        memcpy(stream, counter, BLOCK);
        Aes_Decrypt(&aes, stream);
        Aes_Xor(stream, before);
        memcpy(before, counter, BLOCK);
        memcpy(file + at, file + at + BLOCK, BLOCK);
        Aes_Xor(file + at, stream);
    }
    return 1;
}
