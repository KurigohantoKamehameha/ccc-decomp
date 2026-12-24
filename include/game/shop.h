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
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int quantity;
    int item;
    int kind;
    int f24;
    signed char list[48];
    unsigned char f58;
    unsigned char f59;
    unsigned char f5A;
    unsigned char f5B;
    unsigned char f5C;
#ifdef __cplusplus
    ShopParams() {}
    ShopParams(const ShopParams &o) { selling = o.selling; f4 = o.f4; f8 = o.f8; fC = o.fC; f10 = o.f10; f14 = o.f14; quantity = o.quantity; item = o.item; kind = o.kind; f24 = o.f24; for (int i = 0; i < 48; i++) list[i] = o.list[i]; f58 = o.f58; f59 = o.f59; f5A = o.f5A; f5B = o.f5B; f5C = o.f5C; }
#endif
} ShopParams;

typedef struct Shop {
    int f0;
    int f4;
    char pad8[0x2C];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    void * f48;
    char pad4C[0x4];
    Layout indicator;
    FadeRect fade;
    PopupDialog dialog;
    ListCursor cursor;
    ListCursor cursor2;
    char pad228[0x18];
    Layout layout;
    Layout layout2A0;
    Surface surfaces300[3];
    Surface surfaces3F0[2];
    Surface surfaces490[7];
    Surface surfaces6C0[7];
    Surface surfaces8F0[7];
    Surface surfacesB20[2];
    Surface surfacesBC0[2];
    Surface surfaceC60;
    StateProp state;
    ShopParams params;
    FileRef text;
    ScrollBar scrollBar;
    char padDC0[0x4];
    int fDC4;
    char padDC8[0x4];
    int fDCC;
    char padDD0[0x8];
    unsigned char fDD8;
    char padDD9[0x7];
} Shop;

#endif
