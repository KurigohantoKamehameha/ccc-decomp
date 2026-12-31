#ifndef GAME_AREA_TITLE_H
#define GAME_AREA_TITLE_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/layout.h"

typedef struct AreaTitle {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    int state;
    int index;
    char name[64];
    char padF8[0x8];
} AreaTitle;

#endif
