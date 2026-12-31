// Opens the encrypted saves of a PSP, the way programs of its firmware 4 and later write them.
#ifndef PORT_SAVE_CIPHER_H
#define PORT_SAVE_CIPHER_H

#include <stdint.h>

#define CIPHER_BLOCK 16

// The file has one more block in front than its data. When the checksum of its PARAM.SFO fits, the data is moved to the start and the
// answer is 1. Otherwise the file is damaged or belongs to another game. The buffer needs room for the size rounded up to a block.
int SaveCipher_Open(uint8_t *file, int size, const uint8_t gameKey[CIPHER_BLOCK], const uint8_t checksum[CIPHER_BLOCK]);

#endif
