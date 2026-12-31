// Opens the two encrypted files of the player's own Fate/Extra CCC. Checksums make sure that it opens nothing else.
#ifndef PORT_GAME_CIPHER_H
#define PORT_GAME_CIPHER_H

#include <stdint.h>

// The encrypted archive has this in front of its data, and checksums behind it.
#define GAME_CIPHER_HEAD 0x90
#define GAME_CIPHER_ARCHIVE_SIZE 1026418920
#define GAME_CIPHER_BLOCK 16

// Whether this is the start of the encrypted GAME.DNS. It is the same on the disc and in the PlayStation Store.
int GameCipher_IsArchive(const uint8_t head[GAME_CIPHER_HEAD]);
// Opens a part of its data. The place, counted without the head, and the size have to be whole blocks.
void GameCipher_OpenArchive(uint8_t *data, int size, int64_t at);
// Opens the executable of the disc or of the PlayStation Store in its place and changes the size. Returns 0 for any other file.
int GameCipher_OpenExecutable(uint8_t *data, int *size);

#endif
