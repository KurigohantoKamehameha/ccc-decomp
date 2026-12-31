// The game's packs: the number of files, the size of each, and from the next place that can be divided by 16 on every file behind its name.
#ifndef PORT_GAME_PACK_H
#define PORT_GAME_PACK_H

#include <stddef.h>
#include <stdint.h>

#define GAME_PACK_NAME 64

typedef struct GamePack {
    const uint8_t *data;
    int count;
    int index;
    int at;
} GamePack;

typedef struct GamePackFile {
    char name[GAME_PACK_NAME + 1];
    const uint8_t *data;
    int size;
} GamePackFile;

// Returns 0 when this is no pack, it is damaged, or its files have no names.
int GamePack_Open(GamePack *pack, const uint8_t *data, int size);
// To be called `count` times
void GamePack_Next(GamePack *pack, GamePackFile *file);
// Makes a pack from as many files as it is told. The caller frees it.
uint8_t *GamePack_Make(const GamePackFile *files, int count, int *size);

// Some packs are compressed as a whole. What comes out has to be freed by the caller; it is 0 when there is no memory.
int GamePack_IsCompressed(const uint8_t *data, int size);
uint8_t *GamePack_Decompress(const uint8_t *data, int size, int *plainSize);
uint8_t *GamePack_Compress(const uint8_t *data, int size, int *packedSize);

// The name a texture has as a picture for modding: with .png instead of its own ending
void GamePack_GetPictureName(char *out, size_t size, const char *name);

#endif
