#include "game/layout_funcs.h"

extern "C" MobPart *func_088B9E60(Mob *mob, int part)
{
    int count = func_088B9DB0(mob);
    if (count <= 0)
        return 0;
    if (!(part < count))
        return 0;
    if (!mob->layout)
        return 0;
    return (MobPart *)mob->layout->tasks + part;
}
