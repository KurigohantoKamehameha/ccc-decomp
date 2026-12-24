#include "game/my_room.h"
#include "game/my_room_funcs.h"

extern "C" {
struct P {
    int a[6];
    unsigned char on;
};

void MyRoom_CommitParam(MyRoom *myRoom)
{
    struct P p;
    p.a[0] = myRoom->param[0];
    p.a[1] = myRoom->param[1];
    p.a[2] = myRoom->param[2];
    p.a[3] = myRoom->param[3];
    p.a[4] = myRoom->param[4];
    p.a[5] = myRoom->param[5];
    p.on = 1;
    MyRoom_SetParam(myRoom->state, (const MyRoomParam *)&p);
}
}
