#ifndef GAME_COSTUME_PALETTES_H
#define GAME_COSTUME_PALETTES_H

typedef struct Palette16x32 {
    int colors[16];
} Palette16x32;

// The palettes of a body as the pack has them, to start from when a costume color changes.
typedef struct CostumePalettes {
    Palette16x32 palettes[3];
} CostumePalettes;

#endif
