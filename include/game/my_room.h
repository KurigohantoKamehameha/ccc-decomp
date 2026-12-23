#ifndef GAME_MY_ROOM_H
#define GAME_MY_ROOM_H

#include "game/vec.h"

typedef struct MyRoomItem {
    const char *name;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    float f18;
    int f1C;
} MyRoomItem;

#include "game/layout.h"

typedef struct MyRoom {
    char pad0[0x10];
    int f10;
    char pad14[0x20];
    unsigned char f34;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout background;
    Layout main;
    char state[0x10];
    int step;
    int f124[6];
    unsigned char f13C;
    char pad13D[0x3];
    Layout popup;
    char file[0xC];
    void *view;
    int mode;
    int f1B4;
    int f1B8;
    int f1BC;
    MyRoomItem topItems[5];
    int topCount;
    MyRoomItem playerCostumes[6];
    int playerCostumeCount;
    MyRoomItem servantCostumes[6];
    int servantCostumeCount;
    MyRoomItem items3[2];
    int items3Count;
    MyRoomItem maleItems[6];
    int maleItemCount;
    MyRoomItem femaleItems[6];
    int femaleItemCount;
    int params[11];
    unsigned char f5E4;
    unsigned char f5E5;
    unsigned char f5E6;
    unsigned char f5E7;
    unsigned char f5E8;
    unsigned char f5E9;
    char pad5EA[0x2];
} MyRoom;

#endif
