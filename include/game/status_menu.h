#ifndef GAME_STATUS_MENU_H
#define GAME_STATUS_MENU_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/gauge.h"
#include "game/file_ref.h"

typedef struct StatusMenuParams {
    unsigned char f0;
#ifdef __cplusplus
    StatusMenuParams() {}
    StatusMenuParams(const StatusMenuParams &o) { f0 = o.f0; }
#endif
} StatusMenuParams;

typedef struct StatusMenu {
    char pad0[0x14];
    char f14[0x1];
    char pad15[0x1F];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    Surface surfacesB0[2];
    Surface surface150;
    Surface surfaces1A0[2];
    Surface surfaces240[2];
    Gauge gauge2E0;
    Gauge gauge320;
    Surface surfaces360[5];
    Surface surfaces4F0[5];
    Surface surfaces680[5];
    Surface surfaces810[5];
    Surface surfaces9A0[2];
    Surface surfaceA40;
    Gauge gaugeA90;
    Gauge gaugeAD0;
    Surface surfacesB10[10];
    Surface surfaceE30;
    Surface surfaceE80;
    Surface surfaceED0;
    Layout indicator;
    FileRef text;
    StateProp state;
    StatusMenuParams params;
    char padFA1[0x3];
    int fFA4;
    int fFA8;
    int fFAC;
    int fFB0;
    int fFB4;
    unsigned char fFB8;
    char padFB9[0x7];
} StatusMenu;

#endif
