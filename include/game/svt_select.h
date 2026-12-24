#ifndef GAME_SVT_SELECT_H
#define GAME_SVT_SELECT_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/popup_dialog.h"

typedef struct SvtSelectParams {
    int f0;
    unsigned char f4;
#ifdef __cplusplus
    SvtSelectParams() {}
    SvtSelectParams(const SvtSelectParams &o) { f0 = o.f0; f4 = o.f4; }
#endif
} SvtSelectParams;

typedef struct SvtSelect {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    StateProp state;
    SvtSelectParams params;
    FileRef text;
    char padD8[0x8];
    PopupDialog dialog;
} SvtSelect;

#endif
