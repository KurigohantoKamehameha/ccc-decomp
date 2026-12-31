// The buttons in the game's pictures: they are painted over with those of the device the player uses.
#ifndef PORT_SYMBOLS_H
#define PORT_SYMBOLS_H

#include "texture.h"

// How much finer than the picture a layer is
#define SYMBOL_SCALE 4

typedef struct SymbolPlace SymbolPlace;

// Once for every picture of the game. Returns another number whenever the symbols look different.
int Symbols_Update(void);
// The first button in the texture, or 0
const SymbolPlace *Symbols_Find(const Level *level);
// Takes the old buttons out of a picture, which can be larger than the texture.
void Symbols_Erase(const SymbolPlace *first, uint32_t *pixels, int width, int height, int scale);
// Paints the new ones over a picture of the same kind.
void Symbols_Paint(const SymbolPlace *first, uint32_t *pixels, int width, int height, int scale, const uint32_t *palette);
// For a renderer that reads the texture itself: puts a painted copy in its place. Copies are used again, so before that it calls
// finish, which has to draw what still waits.
void Symbols_Replace(Level *level, Fetch *fetch, void (*finish)(void));

#endif
