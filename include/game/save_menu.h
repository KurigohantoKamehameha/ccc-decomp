#ifndef GAME_SAVE_MENU_H
#define GAME_SAVE_MENU_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/popup_dialog.h"
#include "game/fade_rect.h"
#include "game/file_ref.h"

typedef struct SaveMenuParams {
    int cursor;
    int f4;
    unsigned char initialized;
    unsigned char f9;
#ifdef __cplusplus
    SaveMenuParams() {}
    SaveMenuParams(const SaveMenuParams &o) { cursor = o.cursor; f4 = o.f4; initialized = o.initialized; f9 = o.f9; }
#endif
} SaveMenuParams;

typedef struct SaveMenu {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    Layout indicator;
    FadeRect fade;
    FileRef text;
    StateProp state;
    SaveMenuParams params;
    char pad16C[0x4];
    PopupDialog dialog;
    int mode;
    int view;
    int entryCount;
    char pad2AC[0xC];
    unsigned char finished;
    unsigned char resetsState;
    char pad2BA[0x6];
} SaveMenu;

#endif
