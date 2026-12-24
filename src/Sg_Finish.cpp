#include "game/sg.h"

extern "C" {
struct P {
    int a[5];
    unsigned char b;
    unsigned char on;
    unsigned char c;
    unsigned char d;
};

void Sg_SetParam(void *, struct P *);

void Sg_Finish(struct Sg *sg)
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
    Sg_SetParam(((char *)&sg->state), &p);
}
}
