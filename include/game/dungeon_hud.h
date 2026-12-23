#ifndef GAME_DUNGEON_HUD_H
#define GAME_DUNGEON_HUD_H

#include "game/vec.h"

typedef struct DungeonHud {
    char pad0[0x44];
    void *vtable;
    void *layout;
    void *mob;
    char pad50[0x100];
    int f150;
    char pad154[0x8];
    unsigned int flags;
    char pad160[0x10];
    char f170[32][129];
    int f1190[32];
    int f1210[32];
    int f1290[32];
    int f1310[32];
    int f1390;
    int f1394;
    int f1398;
    int f139C;
    int f13A0;
    int f13A4;
    int f13A8;
    int f13AC;
    int f13B0;
    int f13B4;
    int f13B8;
    char f13BC[2][129];
    char pad14BE[0x2];
    char f14C0[280];
    int f15D8;
    char pad15DC[0x14];
    char message[32][129];
    int messageIds[32];
    int f2690;
    int f2694;
    int f2698;
    int f269C;
    int f26A0;
    int state;
    char pad26A8[0x4];
    int f26AC;
    char f26B0[129];
    char pad2731[0x7];
    unsigned char visible;
    char pad2739[0x7];
} DungeonHud;

#endif
