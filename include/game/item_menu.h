#ifndef GAME_ITEM_MENU_H
#define GAME_ITEM_MENU_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/scroll_bar.h"
#include "game/list_cursor.h"
#include "game/file_ref.h"

typedef struct ItemMenuRow {
    Surface icon;
    Surface icon2;
    Surface equippedMark;
    Surface surfaceF0;
} ItemMenuRow;

typedef struct ItemMenuIcon {
    Surface surface0;
    Surface surface50;
} ItemMenuIcon;

typedef struct ItemMenuParams {
    int itemScroll;
    int itemRow;
    int equipScroll;
    int equipRow;
    int f10;
    int f14;
    ByteFlag started;
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const ItemMenuParams &o) const { return itemScroll == o.itemScroll && itemRow == o.itemRow && equipScroll == o.equipScroll && equipRow == o.equipRow && started == o.started && f10 == o.f10 && f14 == o.f14; }
    bool operator!=(const ItemMenuParams &o) const { return !(*this == o); }
#endif
} ItemMenuParams;

typedef struct ItemMenu {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    ItemMenuRow rows[6];
    ItemMenuIcon icons[2];
    Layout indicator;
    ListCursor itemCursor;
    ListCursor equipCursor;
    char pad9E8[0x8];
    ScrollBar scrollBar;
    FileRef text;
    ScreenState state;
    ItemMenuParams params;
    int tab;
    int helpTab;
    unsigned char finished;
    char padAC5[0xB];
} ItemMenu;

#endif
