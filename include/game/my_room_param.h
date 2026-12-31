#ifndef GAME_MY_ROOM_PARAM_H
#define GAME_MY_ROOM_PARAM_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct MyRoomParam {
    int cursor;
    int nextCursor;
    int glassColumn;
    int glassRow;
    int legColumn;
    int legRow;
    unsigned char finished;
#ifdef __cplusplus
    MyRoomParam() {}
    MyRoomParam(const MyRoomParam &o) : cursor(o.cursor), nextCursor(o.nextCursor), glassColumn(o.glassColumn), glassRow(o.glassRow), legColumn(o.legColumn), legRow(o.legRow), finished(o.finished) {}
#endif
} MyRoomParam;

typedef struct MyRoomPartNames {
    REF(const char) part;
    REF(const char) part2;
    REF(const char) part3;
} MyRoomPartNames;

#endif
