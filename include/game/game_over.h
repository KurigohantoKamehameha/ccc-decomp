#ifndef GAME_GAME_OVER_H
#define GAME_GAME_OVER_H

#include "game/popup_dialog.h"

typedef struct GameOver {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    void * f48;
    void * f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
    char pad64[0xC];
    PopupDialog dialog;
    FileRef text;
    char pad1AC[0x4];
} GameOver;

#endif
