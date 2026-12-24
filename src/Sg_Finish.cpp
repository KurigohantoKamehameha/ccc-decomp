#include "game/sg.h"
#include "game/sg_funcs.h"

extern "C" {
struct P {
    int a[5];
    unsigned char b;
    unsigned char on;
    unsigned char c;
    unsigned char d;
};

void Sg_Finish(Sg *sg)
{
    struct P p;
    p.a[0] = sg->params.entry;
    p.a[1] = sg->params.menuRow;
    p.a[2] = sg->params.voiceRow;
    p.a[3] = sg->params.scroll;
    p.a[4] = sg->params.textPage;
    p.b = sg->params.started;
    p.c = sg->params.f16;
    p.d = sg->params.imageShown;
    p.on = 1;
    Sg_SetParam(((char *)&sg->state), (const SgParams *)&p);
}
}
