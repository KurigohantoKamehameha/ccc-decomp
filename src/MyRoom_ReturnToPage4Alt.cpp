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

extern "C" void MyRoom_ReturnToPage4Alt(struct MyRoom *s)
{
    struct R r;
    r.a = s->param[0];
    r.c = s->param[2];
    r.d = s->param[3];
    r.e = s->param[4];
    r.f = s->param[5];
    r.g = s->finished;
    r.b = s->params[4];
    MyRoom_SetParam(s->state, &r);
    s->page = 4;
    Layout_PlayMotion(((char *)&s->background), 17, 1, 0);
    MyRoom_SetPhase(s->state, 23);
}
