#include "game/dead_end.h"
#include "game/dead_end_funcs.h"

struct V {
    unsigned char v;
    bool f;
};

void DeadEnd_Finish(DeadEnd *end)
{
    struct V t;
    t.v = end->params.busy;
    t.f = true;
    DeadEnd_SetParam(((char *)&end->state), (const DeadEndParams *)&t);
}
