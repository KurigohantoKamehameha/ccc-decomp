#ifndef GAME_DUNGEON_SELECT_H
#define GAME_DUNGEON_SELECT_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/layout.h"

typedef struct DungeonFloor {
    char name[96];
    int chapter;
    int area;
    int clearedArea;
    int altArea;
    int altClearedArea;
    int entry;
    int clearedEntry;
    int openFlag;
    int clearFlag;
    int seenFlag;
    int fanCount;
    int altFlag;
} DungeonFloor;

typedef struct DungeonSelect {
    char pad0[0x10];
    int phase;
    char pad14[0x20];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout background;
    Layout main;
    char state[0x10];
    int step;
    int cursor;
    int choice;
    unsigned char finished;
    char pad12D[0x3];
    Layout popup;
    char dialog[0x100];
    int dialogState;
    char pad294[0x2C];
    char fade[0x30];
    float scrollX;
    float scrollY;
    char pad2F8[0x8];
    REF(void) data;
    REF(DungeonFloor) entries;
    int entryCount;
    int requestArea;
    int requestEntry;
    int chapter;
    char pad318[0x8];
} DungeonSelect;

#endif
