#ifndef GAME_DUNGEON_MENU_H
#define GAME_DUNGEON_MENU_H

#include "game/vec.h"

typedef struct DungeonMenu {
    char pad0[0x44];
    void *vtable;
    void *mob;
    char pad4C[0x4];
    char indicator[108];
    int tab;
    int helpMode;
    char padC4[0x4];
    int itemCount;
    char padCC[0x4];
    int itemRow;
    int itemCursor;
    char padD8[0x10];
    int skillCount;
    char padEC[0x4];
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
