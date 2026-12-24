#include "game/svt_select.h"
#include "game/svt_select_funcs.h"

struct V {
    int v;
    bool f;
};

void SvtSelect_Finish(SvtSelect *select)
{
    struct V t;
    t.v = select->params.cursor;
    t.f = true;
    SvtSelect_SetParam(((char *)&select->state), (const SvtSelectParams *)&t);
}
