#ifndef GAME_POEM_H
#define GAME_POEM_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/layout.h"

#include "game/poem_light_source.h"

typedef struct Poem {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    PoemLightSource lightSource;
    Layout title;
    Layout poem;
    char fade[0x30];
    int phase;
    int kind;
    REF(void) effectPacks[2];
    REF(void) startEffect;
    char pad154[0x4];
    int step;
    int count;
    int voice;
    int delay;
    unsigned char finished;
    unsigned char ownsEffects;
    char pad16A[0x2];
} Poem;

#endif
