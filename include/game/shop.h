#ifndef GAME_SHOP_H
#define GAME_SHOP_H

#include "game/ref.h"
#include "game/shop_slot.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/popup_dialog.h"
#include "game/scroll_bar.h"
#include "game/fade_rect.h"
#include "game/list_cursor.h"

typedef struct Mob Mob;

typedef struct ShopParams {
    int selling;
    int menuRow;
    int keepSelected;
    int equipSlot;
    int scroll;
    int row;
    int quantity;
    int itemCategory;
    int itemId;
    int f24;
    signed char list[48];
    unsigned char f58;
    unsigned char closing;
    unsigned char choosingSlot;
    unsigned char leaving;
    ByteFlag leavingCategory;
} ShopParams;

typedef struct Shop {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    REF(Mob) mob;
    char pad4C[0x4];
    Layout indicator;
    FadeRect fade;
    PopupDialog dialog;
    ListCursor cursor;
    ListCursor cursor2;
    ShopSlot slot;
    char padSlot[0x8];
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
    ScreenState state;
    ShopParams params;
    FileRef text;
    ScrollBar scrollBar;
    REF(const char) cursorPart;
    int shopkeeper;
    int fDC8;
    int helpTab;
    int repeatDelay;
    unsigned char fDD4;
    unsigned char fDD5;
    unsigned char itemListReady;
    unsigned char equipListReady;
    unsigned char confirmOpen;
    unsigned char limitBuzzed;
    char padDDA[0x6];
} Shop;

#endif
