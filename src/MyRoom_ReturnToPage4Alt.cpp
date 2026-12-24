#include "game/funcs.h"
#include "game/protos.h"
#include "game/my_room.h"

struct R {
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    unsigned char g;
};

extern "C" void MyRoom_SetParam(void *, struct R *);
extern "C" void MyRoom_SetPhase(void *, int);

extern "C" void MyRoom_ReturnToPage4Alt(MyRoom *myRoom)
{
    struct R r;
    r.a = myRoom->param[0];
    r.c = myRoom->param[2];
    r.d = myRoom->param[3];
    r.e = myRoom->param[4];
    r.f = myRoom->param[5];
    r.g = myRoom->finished;
    r.b = myRoom->params[4];
    MyRoom_SetParam(myRoom->state, &r);
    myRoom->page = 4;
    Layout_PlayMotion(((char *)&myRoom->background), 17, 1, 0);
    MyRoom_SetPhase(myRoom->state, 23);
}
