#ifndef GAME_DUNGEON_SELECT_H
#define GAME_DUNGEON_SELECT_H

#include "game/vec.h"

#include "game/layout.h"

typedef struct DungeonSelect {
    char pad0[0x10];
    int phase;
    char pad14[0x20];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout background;
    Layout main;
    char state[0x10];
    int step;
    int f124;
    int f128;
    char pad12C[0x4];
    Layout popup;
    char dialog[0x100];
    char f290[0x30];
    char surface[0x30];
    float scrollX;
    float scrollY;
    char pad2F8[0x8];
    void *data;
    void *entries;
    int entryCount;
    int cursor;
    int requestFloor;
    int f314;
    char pad318[0x8];
} DungeonSelect;

#endif
