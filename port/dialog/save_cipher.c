#include "save_cipher.h"

#include <string.h>

#define BLOCK CIPHER_BLOCK
#define ROUNDS 10

// The same numbers in every PSP
static const uint8_t s_SeedKey[BLOCK] = {0x5D, 0xC7, 0x11, 0x39, 0xD0, 0x19, 0x38, 0xBC, 0x02, 0x7F, 0xDD, 0xDC, 0xB0, 0x83, 0x7D, 0x9D};
static const uint8_t s_DataKey[BLOCK] = {0x03, 0xB3, 0x02, 0xE8, 0x5F, 0xF3, 0x81, 0xB1, 0x3B, 0x8D, 0xAA, 0x2A, 0x90, 0xFF, 0x5E, 0x61};
static const uint8_t s_CheckKey[BLOCK] = {0x32, 0x29, 0x5B, 0xD5, 0xEA, 0xF7, 0xA3, 0x42, 0x16, 0xC8, 0x8E, 0x48, 0xFF, 0x50, 0xD3, 0x71};
static const uint8_t s_SeedBefore[BLOCK] = {0xEC, 0x6D, 0x29, 0x59, 0x26, 0x35, 0xA5, 0x7F, 0x97, 0x2A, 0x0D, 0xBC, 0xA3, 0x26, 0x33, 0x00};
static const uint8_t s_SeedAfter[BLOCK] = {0x70, 0x44, 0xA3, 0xAE, 0xEF, 0x5D, 0xA5, 0xF2, 0x85, 0x7F, 0xF2, 0xD6, 0x94, 0xF5, 0x36, 0x3B};
static const uint8_t s_CheckMask[BLOCK] = {0xCB, 0x15, 0xF4, 0x07, 0xF9, 0x6A, 0x52, 0x3C, 0x04, 0xB9, 0xB2, 0xEE, 0x5C, 0x53, 0xFA, 0x86};

typedef struct Aes {
    uint8_t rounds[ROUNDS + 1][BLOCK];
} Aes;

static uint8_t s_Box[256], s_BoxBack[256];

static uint8_t Double(uint8_t value)
{
    return (uint8_t)(value << 1 ^ (value & 0x80 ? 0x1B : 0));
}

static uint8_t Multiply(uint8_t a, uint8_t b)
{
    uint8_t product = 0;
    for (; b; b >>= 1) {
        if (b & 1)
            product ^= a;
        a = Double(a);
    }
    return product;
}

static void MakeBoxes(void)
{
    int value, other, i;
    for (value = 0; value < 256; value++) {
        uint8_t inverse = 0, box;
        for (other = 1; value && other < 256; other++) {
            if (Multiply((uint8_t)value, (uint8_t)other) == 1)
                inverse = (uint8_t)other;
        }
        box = inverse;
        for (i = 1; i < 5; i++)
            box ^= (uint8_t)(inverse << i | inverse >> (8 - i));
        s_Box[value] = box ^ 0x63;
        s_BoxBack[box ^ 0x63] = (uint8_t)value;
    }
}

static void SetKey(Aes *aes, const uint8_t key[BLOCK])
{
    uint8_t *all = aes->rounds[0];
    uint8_t constant = 1;
    int i;
    memcpy(all, key, BLOCK);
    for (i = BLOCK; i < (ROUNDS + 1) * BLOCK; i += 4) {
        uint8_t word[4];
        int k;
        memcpy(word, all + i - 4, 4);
        if (i % BLOCK == 0) {
            const uint8_t first = word[0];
            word[0] = s_Box[word[1]] ^ constant;
            word[1] = s_Box[word[2]];
            word[2] = s_Box[word[3]];
            word[3] = s_Box[first];
            constant = Double(constant);
        }
        for (k = 0; k < 4; k++)
            all[i + k] = all[i + k - BLOCK] ^ word[k];
    }
}

static void Xor(uint8_t *to, const uint8_t *from)
{
    int i;
    for (i = 0; i < BLOCK; i++)
        to[i] ^= from[i];
}

static void Encrypt(const Aes *aes, uint8_t block[BLOCK])
{
    int round, i;
    Xor(block, aes->rounds[0]);
    for (round = 1; round <= ROUNDS; round++) {
        uint8_t moved[BLOCK];
        for (i = 0; i < BLOCK; i++)
            moved[i] = s_Box[block[(i + i % 4 * 4) % BLOCK]];
        for (i = 0; i < BLOCK; i++) {
            const uint8_t *column = moved + i / 4 * 4;
            const uint8_t a = column[i % 4], b = column[(i + 1) % 4];
            block[i] = round == ROUNDS ? a : Double(a ^ b) ^ b ^ column[(i + 2) % 4] ^ column[(i + 3) % 4];
        }
        Xor(block, aes->rounds[round]);
    }
}

static void Decrypt(const Aes *aes, uint8_t block[BLOCK])
{
    int round, i;
    for (round = ROUNDS; round > 0; round--) {
        uint8_t mixed[BLOCK];
        Xor(block, aes->rounds[round]);
        for (i = 0; i < BLOCK; i += 4) {
            const uint8_t *in = block + i;
            // Two steps before the mixing of the other direction turn it around.
            const uint8_t even = round == ROUNDS ? 0 : Double(Double(in[0] ^ in[2])), odd = round == ROUNDS ? 0 : Double(Double(in[1] ^ in[3]));
            const uint8_t c[4] = {in[0] ^ even, in[1] ^ odd, in[2] ^ even, in[3] ^ odd};
            int k;
            for (k = 0; k < 4; k++)
                mixed[i + k] = round == ROUNDS ? c[k] : Double(c[k] ^ c[(k + 1) % 4]) ^ c[(k + 1) % 4] ^ c[(k + 2) % 4] ^ c[(k + 3) % 4];
        }
        for (i = 0; i < BLOCK; i++)
            block[(i + i % 4 * 4) % BLOCK] = s_BoxBack[mixed[i]];
    }
    Xor(block, aes->rounds[0]);
}

// The checksum is a CMAC over whole blocks, followed by one more step with the key of the game.
static int HasChecksum(const uint8_t *file, int size, const uint8_t gameKey[BLOCK], const uint8_t checksum[BLOCK])
{
    uint8_t sum[BLOCK] = {0}, last[BLOCK] = {0};
    Aes aes;
    int at, i;
    SetKey(&aes, s_CheckKey);
    Encrypt(&aes, last);
    for (i = 0; i < BLOCK; i++)
        sum[i] = (uint8_t)(last[i] << 1 | (i < BLOCK - 1 ? last[i + 1] >> 7 : 0));
    sum[BLOCK - 1] ^= last[0] & 0x80 ? 0x87 : 0;
    memcpy(last, sum, BLOCK);
    memset(sum, 0, BLOCK);
    for (at = 0; at < size; at += BLOCK) {
        Xor(sum, file + at);
        if (at + BLOCK == size)
            Xor(sum, last);
        Encrypt(&aes, sum);
    }
    Xor(sum, s_CheckMask);
    Xor(sum, gameKey);
    Encrypt(&aes, sum);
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
    if (!s_Box[0])
        MakeBoxes();
    memset(file + size, 0, whole - size);
    if (!HasChecksum(file, whole, gameKey, checksum))
        return 0;
    memcpy(counter, file, BLOCK);
    Xor(counter, gameKey);
    Xor(counter, s_SeedBefore);
    SetKey(&aes, s_SeedKey);
    Decrypt(&aes, counter);
    Xor(counter, s_SeedAfter);
    SetKey(&aes, s_DataKey);
    for (at = 0; at + BLOCK < whole; at += BLOCK, number++) {
        uint8_t stream[BLOCK];
        int i;
        for (i = 0; i < 4; i++)
            counter[12 + i] = (uint8_t)(number >> i * 8);
        memcpy(stream, counter, BLOCK);
        Decrypt(&aes, stream);
        Xor(stream, before);
        memcpy(before, counter, BLOCK);
        memcpy(file + at, file + at + BLOCK, BLOCK);
        Xor(file + at, stream);
    }
    return 1;
}
