#ifndef GAME_MY_ROOM_PARAM_H
#define GAME_MY_ROOM_PARAM_H

#include "game/vec.h"

typedef struct MyRoomParam {
    int page;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    unsigned char f18;
    char pad19[0x3];
} MyRoomParam;

#endif
