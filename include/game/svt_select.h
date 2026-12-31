#ifndef GAME_SVT_SELECT_H
#define GAME_SVT_SELECT_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/popup_dialog.h"

typedef struct SvtSelectParams {
    int cursor;
    ByteFlag finished;
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const SvtSelectParams &o) const { return cursor == o.cursor && finished == o.finished; }
    bool operator!=(const SvtSelectParams &o) const { return !(*this == o); }
#endif
} SvtSelectParams;

typedef struct SvtSelect {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    ScreenState state;
    SvtSelectParams params;
    FileRef text;
    char padD8[0x8];
    PopupDialog dialog;
} SvtSelect;

#endif
