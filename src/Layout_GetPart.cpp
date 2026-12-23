#include "game/layout_funcs.h"

extern "C" MobPart *Layout_GetPart(Layout *l, int part)
{
    if (!l->mob)
        return 0;
    if (!l->mob->layout)
        return 0;
    if (!l->mob->layout->tasks)
        return 0;
    if (part < 0)
        return 0;
    if (!(part < l->partCount))
        return 0;
    return (MobPart *)l->mob->layout->tasks + part;
}
