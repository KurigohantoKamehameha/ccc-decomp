#include "game_cipher.h"

#include "../codec/aes.h"
#include "../psp/hash.h"

#include <string.h>

#define BLOCK GAME_CIPHER_BLOCK
#define EXECUTABLE_HEAD 0x150
#define EXECUTABLE_SIZE 2858833
#define EXECUTABLE_FILE_SIZE 2859184
#define ARCHIVE_MARK 0x1D1E6409D62B0957ull

typedef struct Executable {
    uint64_t mark;
    uint8_t key[BLOCK];
} Executable;

static const Executable s_Executables[] = {
    // The disc
    {0xD305C3865CEBB6EAull, {0x44, 0x6A, 0x4F, 0x86, 0x0B, 0xEA, 0xD4, 0xF7, 0x6F, 0xD3, 0x94, 0xCC, 0xA7, 0xB6, 0x6D, 0x07}},
    // The PlayStation Store
    {0x6C34EB206DF449FBull, {0x80, 0x5C, 0x11, 0x68, 0x59, 0xA7, 0x4B, 0xD4, 0x29, 0x3A, 0x8F, 0xF3, 0xB2, 0x17, 0x4D, 0xF6}},
};

static const uint8_t s_ArchiveKey[BLOCK] = {0x9C, 0x9B, 0x13, 0x72, 0xF8, 0xC6, 0x40, 0xCF, 0x1C, 0x62, 0xF5, 0xD5, 0x92, 0xDD, 0xB5, 0x82};
// The number of the block follows in the last four bytes.
static const uint8_t s_ArchiveStart[BLOCK - 4] = {0x61, 0x2A, 0xA5, 0xFC, 0xD4, 0xE7, 0x0D, 0x80, 0x25, 0x44, 0x0D, 0xC7};

int GameCipher_IsArchive(const uint8_t head[GAME_CIPHER_HEAD])
{
    return Hash_Make64(head, GAME_CIPHER_HEAD, 0) == ARCHIVE_MARK;
}

static void MakeCounter(uint8_t counter[BLOCK], uint32_t number)
{
    int i;
    memcpy(counter, s_ArchiveStart, sizeof(s_ArchiveStart));
    for (i = 0; i < 4; i++)
        counter[sizeof(s_ArchiveStart) + i] = (uint8_t)(number >> i * 8);
}

void GameCipher_OpenArchive(uint8_t *data, int size, int64_t at)
{
    uint32_t number = (uint32_t)(at / BLOCK);
    uint8_t before[BLOCK] = {0}, counter[BLOCK];
    Aes aes;
    int i;
    Aes_SetKey(&aes, s_ArchiveKey);
    if (number)
        MakeCounter(before, number);
    for (i = 0; i < size; i += BLOCK) {
        uint8_t stream[BLOCK];
        MakeCounter(counter, ++number);
        memcpy(stream, counter, BLOCK);
        Aes_Decrypt(&aes, stream);
        Aes_Xor(stream, before);
        Aes_Xor(data + i, stream);
        memcpy(before, counter, BLOCK);
    }
}

int GameCipher_OpenExecutable(uint8_t *data, int *size)
{
    const uint64_t mark = *size == EXECUTABLE_FILE_SIZE ? Hash_Make64(data, (size_t)*size, 0) : 0;
    size_t i;
    for (i = 0; i < sizeof(s_Executables) / sizeof(s_Executables[0]); i++) {
        uint8_t before[BLOCK] = {0};
        Aes aes;
        int at;
        if (s_Executables[i].mark != mark)
            continue;
        Aes_SetKey(&aes, s_Executables[i].key);
        for (at = 0; at + EXECUTABLE_HEAD < *size; at += BLOCK) {
            const uint8_t *from = data + EXECUTABLE_HEAD + at;
            uint8_t block[BLOCK], next[BLOCK];
            memcpy(next, from, BLOCK);
            memcpy(block, from, BLOCK);
            Aes_Decrypt(&aes, block);
            Aes_Xor(block, before);
            memcpy(data + at, block, BLOCK);
            memcpy(before, next, BLOCK);
        }
        *size = EXECUTABLE_SIZE;
        return 1;
    }
    return 0;
}
