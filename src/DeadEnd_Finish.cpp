#include "game/dead_end.h"

struct V {
    unsigned char v;
    bool f;
};

extern "C" void DeadEnd_SetParam(void *, struct V *);

extern "C" void DeadEnd_Finish(struct DeadEnd *end)
{
    struct V t;
    t.v = end->params.busy;
    t.f = true;
    DeadEnd_SetParam(((char *)&end->state), &t);
}
