#include "game/sg.h"

struct P { int a[5]; unsigned char b; unsigned char on; unsigned char c; unsigned char d; };

void Sg_SetParam(void *, struct P *);
void Sg_Finish(struct Sg *sg)
{
    struct P p;
    p.a[0] = sg->params.f0;
    p.a[1] = sg->params.f4;
    p.a[2] = sg->params.f8;
    p.a[3] = sg->params.fC;
    p.a[4] = sg->params.f10;
    p.b = sg->params.started;
    p.c = sg->params.f16;
    p.d = sg->params.f17;
    p.on = 1;
    Sg_SetParam(((char *)&sg->state), &p);
}
