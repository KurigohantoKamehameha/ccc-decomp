#ifndef GAME_OPTION_MENU_H
#define GAME_OPTION_MENU_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/file_ref.h"

typedef struct OptionMenuParams {
    unsigned char f0;
    unsigned char f1;
#ifdef __cplusplus
    OptionMenuParams() {}
    OptionMenuParams(const OptionMenuParams &o) { f0 = o.f0; f1 = o.f1; }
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
    char f874[28];
    int f890;
    int f894;
    char pad898[0x20];
    int f8B8;
    char pad8BC[0x44];
} OptionMenu;

#endif
