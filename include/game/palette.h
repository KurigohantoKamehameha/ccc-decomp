#ifndef GAME_PALETTE_H
#define GAME_PALETTE_H

#include "game/ref.h"
#include "game/vec.h"

// What Palette_GetKind returns; -1 is unknown.
enum PaletteKind {
    PALETTE_16_COLORS_16BIT,
    PALETTE_16_COLORS_32BIT,
    PALETTE_256_COLORS_16BIT,
    PALETTE_256_COLORS_32BIT
};

// What Palette_GetFormat returns: the first two are swapped compared to the hardware's order.
enum PaletteFormat {
    PALETTE_FORMAT_5551,
    PALETTE_FORMAT_565,
    PALETTE_FORMAT_4444,
    PALETTE_FORMAT_8888
};

typedef struct Palette {
    unsigned short format;
    unsigned short count;
    int size;
    int f8;
    REF(void) colors;
} Palette;

#endif
