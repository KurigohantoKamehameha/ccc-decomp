#include "game/my_room.h"
#include "game/layout_funcs.h"
#include "game/my_room_funcs.h"

struct R {
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    unsigned char g;
};

void MyRoom_ReturnToPage4Alt(MyRoom *myRoom)
{
    struct R r;
    r.a = myRoom->param[0];
    r.c = myRoom->param[2];
    r.d = myRoom->param[3];
    r.e = myRoom->param[4];
    r.f = myRoom->param[5];
    r.g = myRoom->finished;
    r.b = myRoom->params[4];
    MyRoom_SetParam(myRoom->state, (const MyRoomParam *)&r);
    myRoom->page = 4;
    Layout_PlayMotion(&myRoom->background, 17, 1, 0);
    MyRoom_SetPhase((MyRoom *)myRoom->state, 23);
}
