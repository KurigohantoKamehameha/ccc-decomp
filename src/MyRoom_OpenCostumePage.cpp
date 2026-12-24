#include "game/my_room_param.h"
#include "game/save.h"
#include "game/my_room.h"
#include "game/layout_funcs.h"
#include "game/my_room_funcs.h"

void MyRoom_OpenCostumePage(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param[0];
    r.nextCursor = myRoom->param[1];
    r.glassColumn = myRoom->param[2];
    r.glassRow = myRoom->param[3];
    r.legColumn = myRoom->param[4];
    r.legRow = myRoom->param[5];
    r.finished = myRoom->finished;
    switch (g_Save.playerId) {
    case 0:
        r.nextCursor = myRoom->params[7];
        myRoom->page = 7;
        break;
    case 1:
        r.nextCursor = myRoom->params[9];
        myRoom->page = 9;
        break;
    }
    MyRoom_SetParam(myRoom->state, &r);
    Layout_PlayMotion(&myRoom->background, 0x13, 1, 0);
    MyRoom_SetPhase((MyRoom *)myRoom->state, 0x1A);
}
