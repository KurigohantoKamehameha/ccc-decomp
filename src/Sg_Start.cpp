#include "game/sg.h"

extern "C" {
extern struct Sg *g_Sg;
void Sg_SetParam(void *, SgParams *);

void Sg_Start(void)
{
    if (g_Sg) {
        SgParams p;
        struct Sg *o = g_Sg;
        p.entry = o->params.entry;
        p.menuRow = o->params.menuRow;
        p.voiceRow = o->params.voiceRow;
        p.scroll = o->params.scroll;
        p.textPage = o->params.textPage;
        p.started = o->params.started;
        p.finished = o->params.finished;
        p.f16 = o->params.f16;
        p.imageShown = o->params.imageShown;
        p.started = 1;
        Sg_SetParam(((char *)&o->state), &p);
    }
}
}
