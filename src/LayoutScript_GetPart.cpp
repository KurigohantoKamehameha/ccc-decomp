#include "game/layout_funcs.h"
#include "game/layout_script_funcs.h"

MobPart *LayoutScript_GetPart(Script *script, int part)
{
    int count = LayoutScript_GetPartCount(script);
    if (count <= 0)
        return 0;
    if (!(part < count))
        return 0;
    if (!script)
        return 0;
    return (MobPart *)script->tasks + part;
}
