#include "game/layout_funcs.h"

extern "C" MobPart *func_088B9EDC(Script *script, int part)
{
    int count = func_088B9DE4(script);
    if (count <= 0)
        return 0;
    if (!(part < count))
        return 0;
    if (!script)
        return 0;
    return (MobPart *)script->tasks + part;
}
