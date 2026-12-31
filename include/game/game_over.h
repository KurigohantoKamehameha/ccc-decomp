#ifndef GAME_GAME_OVER_H
#define GAME_GAME_OVER_H

#include "game/ref.h"
#include "game/popup_dialog.h"
#include "game/mob.h"

typedef struct GameOver {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    REF(Mob) mob;
    REF(Mob) loadMob;
    int flags;
    int step;
    int choice;
    int state;
    int loadStep;
    char pad64[0xC];
    PopupDialog dialog;
    FileRef text;
    char pad1AC[0x4];
} GameOver;

#endif
