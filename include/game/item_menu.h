#ifndef GAME_ITEM_MENU_H
#define GAME_ITEM_MENU_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/scroll_bar.h"
#include "game/list_cursor.h"
#include "game/file_ref.h"

typedef struct ItemMenuRow {
    Surface icon;
    Surface surface50;
    Surface surfaceA0;
    Surface surfaceF0;
} ItemMenuRow;

typedef struct ItemMenuIcon {
    Surface surface0;
    Surface surface50;
} ItemMenuIcon;

typedef struct ItemMenuParams {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    unsigned char f18;
#ifdef __cplusplus
    ItemMenuParams() {}
    ItemMenuParams(const ItemMenuParams &o) { f0 = o.f0; f4 = o.f4; f8 = o.f8; fC = o.fC; f10 = o.f10; f14 = o.f14; f18 = o.f18; }
#endif
} ItemMenuParams;

typedef struct ItemMenu {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    ItemMenuRow rows[6];
    ItemMenuIcon icons[2];
    Layout indicator;
    ListCursor cursor;
    ListCursor cursor2;
    char pad9E8[0x8];
    ScrollBar scrollBar;
    FileRef text;
    StateProp state;
    ItemMenuParams params;
    int fABC;
    int fAC0;
    unsigned char fAC4;
    char padAC5[0xB];
} ItemMenu;

#endif
