#include "game/sg.h"

extern struct Sg *g_Sg;
void Sg_SetParam(void *, SgParams *);
void Sg_Start(void)
{
    if (g_Sg) {
        SgParams p;
        struct Sg *o = g_Sg;
        p.f0 = o->params.f0;
        p.f4 = o->params.f4;
        p.f8 = o->params.f8;
        p.fC = o->params.fC;
        p.f10 = o->params.f10;
        p.started = o->params.started;
        p.f15 = o->params.f15;
        p.f16 = o->params.f16;
        p.f17 = o->params.f17;
        p.started = 1;
        Sg_SetParam(((char *)&o->state), &p);
    }
}
