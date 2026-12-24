#include "game/dead_end.h"
#include "game/dead_end_funcs.h"

struct V {
    unsigned char v;
    unsigned char f;
};

void DeadEnd_StartClose(DeadEnd *end)
{
    struct V t;
    t.v = 0;
    t.f = end->params.finished;
    DeadEnd_SetParam(((char *)&end->state), (const DeadEndParams *)&t);
}
