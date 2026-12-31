#ifndef GAME_OPTION_MENU_H
#define GAME_OPTION_MENU_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/file_ref.h"
#include "game/option_config.h"
#include "game/save.h"

typedef struct OptionMenuParams {
    unsigned char started;
    ByteFlag finished;
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const OptionMenuParams &o) const { return started == o.started && finished == o.finished; }
    bool operator!=(const OptionMenuParams &o) const { return !(*this == o); }
#endif
} OptionMenuParams;

typedef struct OptionMenu {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    Layout layoutB0;
    Surface surfaces110[10];
    Surface surfaces430[10];
    Surface surfaces750[2];
    Layout indicator;
    FileRef text;
    ScreenState state;
    OptionMenuParams params;
    char pad872[0x2];
    OptionConfig config;
    int cursor;
    int helpChars;
    int speedRates[4][2];
    int layer;
    SaveConfig defaults;
    SaveConfig current;
    char pad8F4[0xC];
} OptionMenu;

#endif
