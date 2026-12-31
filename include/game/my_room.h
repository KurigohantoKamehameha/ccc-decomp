#ifndef GAME_MY_ROOM_H
#define GAME_MY_ROOM_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/vec.h"

typedef struct MyRoomItem {
    REF(const char) name;
    REF(const char) part;
    REF(const char) part2;
    REF(const char) part3;
    int textId;
    int helpTextId;
    float offsetY;
    int costumeId;
} MyRoomItem;

#include "game/layout.h"
#include "game/my_room_param.h"
#include "game/screen_state.h"

typedef struct MyRoom {
    char pad0[0x10];
    int phase;
    char pad14[0x20];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout background;
    Layout main;
    ScreenState state;
    MyRoomParam param;
    Layout popup;
    char file[0xC];
    REF(void) view;
    int mode;
    int page;
    int pendingResult;
    int result;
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
    unsigned char changed;
    unsigned char glassPickerActive;
    unsigned char legPickerActive;
    unsigned char viewerActive;
    unsigned char ready;
    bool iconVisible;
    char pad5EA[0x2];
} MyRoom;

#endif
