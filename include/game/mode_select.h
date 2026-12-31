#ifndef GAME_MODE_SELECT_H
#define GAME_MODE_SELECT_H

#include "game/ref.h"
#include "game/layout.h"
#include "game/popup_dialog.h"

typedef struct Mob Mob;

typedef struct ModeSelect {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    REF(Mob) mob;
    int f4C;
    Layout indicator;
    FileRef text;
    char padBC[0x4];
    PopupDialog dialog;
    int state;
    int difficulty;
    char pad1F8[0x8];
} ModeSelect;

#endif
