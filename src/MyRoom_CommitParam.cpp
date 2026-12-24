#include "game/my_room.h"

extern "C" {
struct P {
    int a[6];
    unsigned char on;
};

void MyRoom_SetParam(void *, struct P *);

void MyRoom_CommitParam(struct MyRoom *o)
{
    struct P p;
    p.a[0] = o->param[0];
    p.a[1] = o->param[1];
    p.a[2] = o->param[2];
    p.a[3] = o->param[3];
    p.a[4] = o->param[4];
    p.a[5] = o->param[5];
    p.on = 1;
    MyRoom_SetParam(o->state, &p);
}
}
