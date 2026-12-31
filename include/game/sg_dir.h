#ifndef GAME_SG_DIR_H
#define GAME_SG_DIR_H

#include "game/ref.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/file_ref.h"

typedef struct SgDir {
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
    int kind;
    char pad218[0x4];
    unsigned char finished;
    char pad21D[0x3];
} SgDir;

#endif
