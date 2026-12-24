#include "game/dead_end.h"

struct V {
    unsigned char v;
    unsigned char f;
};

extern "C" void DeadEnd_SetParam(void *, struct V *);

extern "C" void DeadEnd_StartClose(struct DeadEnd *end)
{
    struct V t;
    t.v = 0;
    t.f = end->params.finished;
    DeadEnd_SetParam(((char *)&end->state), &t);
}
