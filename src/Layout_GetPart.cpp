#include "game/layout_funcs.h"

extern "C" MobPart *Layout_GetPart(Layout *layout, int part)
{
    if (!layout->mob)
        return 0;
    if (!layout->mob->layout)
        return 0;
    if (!layout->mob->layout->tasks)
        return 0;
    if (part < 0)
        return 0;
    if (!(part < layout->partCount))
        return 0;
    return (MobPart *)layout->mob->layout->tasks + part;
}
