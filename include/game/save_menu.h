#ifndef GAME_SAVE_MENU_H
#define GAME_SAVE_MENU_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/popup_dialog.h"
#include "game/fade_rect.h"
#include "game/file_ref.h"

typedef struct SaveMenuParams {
    int cursor;
    int f4;
    unsigned char initialized;
    ByteFlag f9;
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const SaveMenuParams &o) const { return cursor == o.cursor && f4 == o.f4 && initialized == o.initialized && f9 == o.f9; }
    bool operator!=(const SaveMenuParams &o) const { return !(*this == o); }
#endif
} SaveMenuParams;

typedef struct SaveMenu {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    Layout indicator;
    FadeRect fade;
    FileRef text;
    ScreenState state;
    SaveMenuParams params;
    char pad16C[0x4];
    PopupDialog dialog;
    int mode;
    int view;
    int entryCount;
    REF_FUNCTION(void, finishCallback, (void));
    int resumeArea;
    int resumeEntry;
    unsigned char finished;
    unsigned char resetsState;
    char flagGuard[2];
    char pad2BC[0x4];
} SaveMenu;

#endif
