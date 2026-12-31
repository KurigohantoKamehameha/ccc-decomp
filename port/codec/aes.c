#include "aes.h"

#include <string.h>

#define BLOCK AES_BLOCK
#define ROUNDS AES_ROUNDS

static uint8_t s_Box[256], s_BoxBack[256];
// What a byte of each row does to its column when a round is undone. A gigabyte of game data goes through here.
static uint32_t s_Undo[4][256];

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

static uint32_t Join(uint8_t a, uint8_t b, uint8_t c, uint8_t d)
{
    return (uint32_t)a << 24 | (uint32_t)b << 16 | (uint32_t)c << 8 | d;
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
    for (value = 0; value < 256; value++) {
        const uint8_t back = s_BoxBack[value];
        const uint8_t parts[4] = {Multiply(back, 14), Multiply(back, 9), Multiply(back, 13), Multiply(back, 11)};
        for (i = 0; i < 4; i++)
            s_Undo[i][value] = Join(parts[-i & 3], parts[(1 - i) & 3], parts[(2 - i) & 3], parts[(3 - i) & 3]);
    }
}

static uint32_t UndoMix(const uint8_t *column)
{
    return s_Undo[0][s_Box[column[0]]] ^ s_Undo[1][s_Box[column[1]]] ^ s_Undo[2][s_Box[column[2]]] ^ s_Undo[3][s_Box[column[3]]];
}

void Aes_SetKey(Aes *aes, const uint8_t key[BLOCK])
{
    uint8_t *all = aes->rounds[0];
    uint8_t constant = 1;
    int i;
    if (!s_Box[0])
        MakeBoxes();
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
    for (i = 0; i < (ROUNDS + 1) * 4; i++) {
        const uint8_t *word = all + i * 4;
        const int isEnd = i < 4 || i >= ROUNDS * 4;
        aes->back[i / 4][i % 4] = isEnd ? Join(word[0], word[1], word[2], word[3]) : UndoMix(word);
    }
}

void Aes_Xor(uint8_t *to, const uint8_t *from)
{
    int i;
    for (i = 0; i < BLOCK; i++)
        to[i] ^= from[i];
}

void Aes_Encrypt(const Aes *aes, uint8_t block[BLOCK])
{
    int round, i;
    Aes_Xor(block, aes->rounds[0]);
    for (round = 1; round <= ROUNDS; round++) {
        uint8_t moved[BLOCK];
        for (i = 0; i < BLOCK; i++)
            moved[i] = s_Box[block[(i + i % 4 * 4) % BLOCK]];
        for (i = 0; i < BLOCK; i++) {
            const uint8_t *column = moved + i / 4 * 4;
            const uint8_t a = column[i % 4], b = column[(i + 1) % 4];
            block[i] = round == ROUNDS ? a : Double(a ^ b) ^ b ^ column[(i + 2) % 4] ^ column[(i + 3) % 4];
        }
        Aes_Xor(block, aes->rounds[round]);
    }
}

void Aes_Decrypt(const Aes *aes, uint8_t block[BLOCK])
{
    uint32_t now[4], next[4];
    int round, i;
    for (i = 0; i < 4; i++)
        now[i] = Join(block[i * 4], block[i * 4 + 1], block[i * 4 + 2], block[i * 4 + 3]) ^ aes->back[ROUNDS][i];
    for (round = ROUNDS - 1; round > 0; round--) {
        for (i = 0; i < 4; i++)
            next[i] = s_Undo[0][now[i] >> 24] ^ s_Undo[1][now[(i + 3) & 3] >> 16 & 255] ^ s_Undo[2][now[(i + 2) & 3] >> 8 & 255] ^
                      s_Undo[3][now[(i + 1) & 3] & 255] ^ aes->back[round][i];
        memcpy(now, next, sizeof(now));
    }
    for (i = 0; i < BLOCK; i++) {
        const uint32_t from = now[(i / 4 + 4 - i % 4) & 3];
        block[i] = s_BoxBack[from >> (24 - i % 4 * 8) & 255];
    }
    Aes_Xor(block, aes->rounds[0]);
}
