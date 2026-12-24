#ifndef GAME_EQUIP_MENU_H
#define GAME_EQUIP_MENU_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/popup_dialog.h"
#include "game/scroll_bar.h"
#include "game/list_cursor.h"

typedef struct EquipMenuParams {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    unsigned char f18;
    unsigned char f19;
#ifdef __cplusplus
    EquipMenuParams() {}
    EquipMenuParams(const EquipMenuParams &o) { f0 = o.f0; f4 = o.f4; f8 = o.f8; fC = o.fC; f10 = o.f10; f14 = o.f14; f18 = o.f18; f19 = o.f19; }
#endif
} EquipMenuParams;

typedef struct EquipMenu {
    int f0;
    int f4;
    char pad8[0x20];
    int f28;
    char pad2C[0x8];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    Surface surfacesB0[5];
    Surface surfaces240[2];
    Surface surfaces2E0[2];
    Surface surfaces380[2];
    Surface surfaces420[6];
    Surface surfaces600[6];
    Surface surfaces7E0[2];
    Layout indicator;
    ListCursor cursor;
    StateProp state;
    EquipMenuParams params;
    FileRef text;
    char pad928[0x8];
    ScrollBar scrollBar;
    PopupDialog dialog;
    int fAF0;
    char padAF4[0xC];
    unsigned char fB00;
    char padB01[0xF];
} EquipMenu;

#endif
