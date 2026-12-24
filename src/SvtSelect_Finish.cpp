#include "game/svt_select.h"

struct V {
    int v;
    bool f;
};

extern "C" void SvtSelect_SetParam(void *, struct V *);

extern "C" void SvtSelect_Finish(struct SvtSelect *select)
{
    struct V t;
    t.v = select->params.cursor;
    t.f = true;
    SvtSelect_SetParam(((char *)&select->state), &t);
}
