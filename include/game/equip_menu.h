#ifndef GAME_EQUIP_MENU_H
#define GAME_EQUIP_MENU_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/byte_flag.h"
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
    ByteFlag initialized;
#ifdef __cplusplus
    EquipMenuParams() {}
    EquipMenuParams(const EquipMenuParams &o) : scroll(o.scroll), row(o.row), startScroll(o.startScroll), startRow(o.startRow), slot(o.slot), f14(o.f14), started(o.started), initialized(o.initialized) {}
#endif
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const EquipMenuParams &o) const { return scroll == o.scroll && row == o.row && startScroll == o.startScroll && startRow == o.startRow && slot == o.slot && started == o.started && initialized == o.initialized; }
    bool operator!=(const EquipMenuParams &o) const { return !(*this == o); }
#endif
} EquipMenuParams;

typedef struct EquipMenu {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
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
    ScreenState state;
    EquipMenuParams params;
    FileRef text;
    char pad928[0x8];
    ScrollBar scrollBar;
    PopupDialog dialog;
    int helpTab;
    int savedScroll;
    int savedRow;
    int repeatDelay;
    unsigned char finished;
    char padB01[0x3];
    int fB04;
    char padB08[0x8];
} EquipMenu;

#endif
