// The game's own texture files (.tex, in packs that end in .txb): to points and back, so that they can be changed as PNG pictures.
#ifndef PORT_GAME_TEXTURE_H
#define PORT_GAME_TEXTURE_H

#include <stdint.h>

// Returns 0 when this is no texture.
int GameTexture_ReadSize(const uint8_t *file, int size, int *width, int *height);
// Fills in width * height points, red in the first byte.
int GameTexture_Decode(const uint8_t *file, int size, uint32_t *pixels);
// Makes a texture like the original one from other points. Colours that do not fit into its table become similar ones.
// The result has to be freed by the caller.
uint8_t *GameTexture_Encode(const uint8_t *original, int size, const uint32_t *pixels, int *newSize);

#endif
