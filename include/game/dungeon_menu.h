#ifndef GAME_DUNGEON_MENU_H
#define GAME_DUNGEON_MENU_H

#include "game/vec.h"

typedef struct DungeonMenu {
    char pad0[0x44];
    void *vtable;
    void *mob;
    char pad4C[0x4];
    char f50[108];
    int fBC;
    int fC0;
    char padC4[0x4];
    int fC8;
    char padCC[0x4];
    int fD0;
    int fD4;
    char padD8[0x10];
    int fE8;
    char padEC[0x4];
    int chara;
    int fF4;
    char padF8[0x8];
    char f100[4];
    char pad104[0x8C];
    int f190;
    int f194;
    char pad198[0x8];
} DungeonMenu;

#endif
