#ifndef GAME_MODE_SELECT_H
#define GAME_MODE_SELECT_H

#include "game/layout.h"
#include "game/popup_dialog.h"

typedef struct ModeSelect {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    void * mob;
    char pad4C[0x4];
    Layout indicator;
    FileRef text;
    char padBC[0x4];
    PopupDialog dialog;
    int state;
    int difficulty;
    char pad1F8[0x8];
} ModeSelect;

#endif
