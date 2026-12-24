#include "game/my_room_param.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/my_room.h"

extern "C" void MyRoom_SetParam(void *, struct MyRoomParam *);
extern "C" void MyRoom_SetPhase(void *, int);

extern "C" void MyRoom_OpenPage1Alt(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param[0];
    r.glassColumn = myRoom->param[2];
    r.glassRow = myRoom->param[3];
    r.legColumn = myRoom->param[4];
    r.legRow = myRoom->param[5];
    r.finished = myRoom->finished;
    r.nextCursor = myRoom->params[1];
    MyRoom_SetParam(myRoom->state, &r);
    myRoom->page = 1;
    Layout_PlayMotion(((char *)&myRoom->background), 3, 1, 0);
    MyRoom_SetPhase(myRoom->state, 1);
}
