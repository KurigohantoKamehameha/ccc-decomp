#ifndef PORT_AES_H
#define PORT_AES_H

#include <stdint.h>

// AES with keys of 128 bits, one block at a time
#define AES_BLOCK 16
#define AES_ROUNDS 10

typedef struct Aes {
    uint8_t rounds[AES_ROUNDS + 1][AES_BLOCK];
    // The same keys the other way round, as Aes_Decrypt needs them
    uint32_t back[AES_ROUNDS + 1][4];
} Aes;

void Aes_SetKey(Aes *aes, const uint8_t key[AES_BLOCK]);
void Aes_Encrypt(const Aes *aes, uint8_t block[AES_BLOCK]);
void Aes_Decrypt(const Aes *aes, uint8_t block[AES_BLOCK]);
void Aes_Xor(uint8_t *to, const uint8_t *from);

#endif
