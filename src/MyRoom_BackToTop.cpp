#include "game/my_room_param.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/my_room.h"

extern "C" void MyRoom_SetParam(void *, struct MyRoomParam *);
extern "C" void MyRoom_SetPhase(void *, int);

extern "C" void MyRoom_BackToTop(MyRoom *myRoom)
{
    struct MyRoomParam r;
    r.cursor = myRoom->param[0];
    r.glassColumn = myRoom->param[2];
    r.glassRow = myRoom->param[3];
    r.legColumn = myRoom->param[4];
    r.legRow = myRoom->param[5];
    r.finished = myRoom->finished;
    r.nextCursor = myRoom->params[0];
    MyRoom_SetParam(myRoom->state, &r);
    myRoom->page = 0;
    myRoom->pendingResult = 7;
    Layout_PlayMotion(((char *)&myRoom->background), 4, 1, 0);
    MyRoom_SetPhase(myRoom->state, 1);
}
