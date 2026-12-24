#ifndef GAME_OPTION_MENU_H
#define GAME_OPTION_MENU_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/file_ref.h"

typedef struct OptionMenuParams {
    unsigned char started;
    unsigned char finished;
#ifdef __cplusplus
    OptionMenuParams() {}
    OptionMenuParams(const OptionMenuParams &o) { started = o.started; finished = o.finished; }
#endif
} OptionMenuParams;

typedef struct OptionMenu {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    Layout layoutB0;
    Surface surfaces110[10];
    Surface surfaces430[10];
    Surface surfaces750[2];
    Layout indicator;
    FileRef text;
    StateProp state;
    OptionMenuParams params;
    char pad872[0x2];
    char config[28];
    int cursor;
    int helpChars;
    char pad898[0x20];
    int layer;
    char pad8BC[0x44];
} OptionMenu;

#endif
