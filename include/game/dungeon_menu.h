#ifndef GAME_DUNGEON_MENU_H
#define GAME_DUNGEON_MENU_H

#include "game/vec.h"

typedef struct DungeonMenu {
    char pad0[0x44];
    void *vtable;
    void *mob;
    char pad4C[0x4];
    char indicator[96];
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
    char scrollBar[4];
    char pad104[0x8C];
    int area;
    int f194;
    char pad198[0x8];
} DungeonMenu;

#endif
