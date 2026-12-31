#ifndef GAME_INFO_MAT_POP_H
#define GAME_INFO_MAT_POP_H

#include "game/ref.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/file_ref.h"

typedef struct InfoMatPop {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    Surface icons[4];
    ScreenState state;
    char pad204[0x4];
    FileRef text;
    int level;
    int delay;
    int iconCount;
    int kind;
    int f224;
    char pad228[0x8];
} InfoMatPop;

#endif
