#ifndef GAME_DUNGEON_MENU_H
#define GAME_DUNGEON_MENU_H

#include "game/ref.h"
#include "game/layout.h"
#include "game/scroll_bar.h"

#include "game/vec.h"

typedef struct Mob Mob;

typedef struct DungeonMenu {
    char pad0[0x44];
    REF(void) vtable;
    REF(Mob) mob;
    char pad4C[0x4];
    Layout indicator;
    int scrollFlags;
    int step;
    int listStep;
    int tab;
    int helpMode;
    int tabCursor;
    int itemCount;
    int visibleItems;
    int itemRow;
    int itemCursor;
    char padD8[0x10];
    int skillCount;
    int visibleSkills;
    int skillRow;
    int skillCursor;
    char padF8[0x8];
    ScrollBar scrollBar;
    int area;
    int f194;
    char pad198[0x8];
} DungeonMenu;

#endif
