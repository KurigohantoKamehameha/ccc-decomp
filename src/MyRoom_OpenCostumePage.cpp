#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/my_room.h"
struct R { int a; int b; int c; int d; int e; int f; unsigned char g; };

extern "C" void MyRoom_SetParam(void *, struct R *);
extern "C" void MyRoom_SetPhase(void *, int);
extern "C" void MyRoom_OpenCostumePage(struct MyRoom *s)
{
    struct R r;
    r.a = s->f124[0];
    r.b = s->f124[1];
    r.c = s->f124[2];
    r.d = s->f124[3];
    r.e = s->f124[4];
    r.f = s->f124[5];
    r.g = s->f13C;
    switch (g_Save.f8) {
    case 0:
        r.b = s->params[7];
        s->f1B4 = 7;
        break;
    case 1:
        r.b = s->params[9];
        s->f1B4 = 9;
        break;
    }
    MyRoom_SetParam(s->state, &r);
    Layout_PlayMotion(((char *)&s->background), 0x13, 1, 0);
    MyRoom_SetPhase(s->state, 0x1A);
}
