#ifndef GAME_MY_ROOM_PARAM_H
#define GAME_MY_ROOM_PARAM_H

#include "game/vec.h"

typedef struct MyRoomParam {
    int cursor;
    int nextCursor;
    int glassColumn;
    int glassRow;
    int legColumn;
    int legRow;
    unsigned char finished;
    char pad19[0x3];
} MyRoomParam;

typedef struct MyRoomPartNames {
    int part;
    int part2;
    int part3;
} MyRoomPartNames;

#endif
