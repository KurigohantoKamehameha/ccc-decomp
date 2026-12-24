#ifndef GAME_SHOP_H
#define GAME_SHOP_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/popup_dialog.h"
#include "game/scroll_bar.h"
#include "game/fade_rect.h"
#include "game/list_cursor.h"

typedef struct ShopParams {
    int selling;
    int menuRow;
    int f8;
    int fC;
    int scroll;
    int row;
    int quantity;
    int itemCategory;
    int itemId;
    int f24;
    signed char list[48];
    unsigned char f58;
    unsigned char f59;
    unsigned char f5A;
    unsigned char f5B;
    unsigned char f5C;
#ifdef __cplusplus
    ShopParams() {}
    ShopParams(const ShopParams &o) { selling = o.selling; menuRow = o.menuRow; f8 = o.f8; fC = o.fC; scroll = o.scroll; row = o.row; quantity = o.quantity; itemCategory = o.itemCategory; itemId = o.itemId; f24 = o.f24; for (int i = 0; i < 48; i++) list[i] = o.list[i]; f58 = o.f58; f59 = o.f59; f5A = o.f5A; f5B = o.f5B; f5C = o.f5C; }
#endif
} ShopParams;

typedef struct Shop {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    void * mob;
    char pad4C[0x4];
    Layout indicator;
    FadeRect fade;
    PopupDialog dialog;
    ListCursor cursor;
    ListCursor cursor2;
    char pad228[0x18];
    Layout layout;
    Layout listLayout;
    Surface equipIcons[3];
    Surface equippedMarks[2];
    Surface countMarks[7];
    Surface listIcons[7];
    Surface rowBacks[7];
    Surface effectIcons[2];
    Surface skillIcons[2];
    Surface confirmIcon;
    StateProp state;
    ShopParams params;
    FileRef text;
    ScrollBar scrollBar;
    char padDC0[0x4];
    int shopkeeper;
    char padDC8[0x4];
    int helpTab;
    char padDD0[0x8];
    unsigned char confirmOpen;
    char padDD9[0x7];
} Shop;

#endif
