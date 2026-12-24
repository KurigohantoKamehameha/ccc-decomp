#ifndef GAME_EQUIP_MENU_H
#define GAME_EQUIP_MENU_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/popup_dialog.h"
#include "game/scroll_bar.h"
#include "game/list_cursor.h"

typedef struct EquipMenuParams {
    int scroll;
    int row;
    int startScroll;
    int startRow;
    int slot;
    int f14;
    unsigned char started;
    unsigned char initialized;
#ifdef __cplusplus
    EquipMenuParams() {}
    EquipMenuParams(const EquipMenuParams &o) { scroll = o.scroll; row = o.row; startScroll = o.startScroll; startRow = o.startRow; slot = o.slot; f14 = o.f14; started = o.started; initialized = o.initialized; }
#endif
} EquipMenuParams;

typedef struct EquipMenu {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    Surface countMarks[5];
    Surface slotIcons[2];
    Surface slotEquippedMarks[2];
    Surface effectIcons[2];
    Surface listIcons[6];
    Surface listEquippedMarks[6];
    Surface skillIcons[2];
    Layout indicator;
    ListCursor cursor;
    StateProp state;
    EquipMenuParams params;
    FileRef text;
    char pad928[0x8];
    ScrollBar scrollBar;
    PopupDialog dialog;
    int helpTab;
    char padAF4[0xC];
    unsigned char finished;
    char padB01[0xF];
} EquipMenu;

#endif
