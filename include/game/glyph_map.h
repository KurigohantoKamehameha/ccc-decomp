#ifndef GAME_GLYPH_MAP_H
#define GAME_GLYPH_MAP_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct GlyphMap {
    REF(void) table;
    int cellWidth;
    int cellHeight;
    char padC[0x4];
} GlyphMap;

#endif
