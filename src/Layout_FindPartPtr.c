#include "game/layout_funcs.h"

MobPart *Layout_FindPartPtr(Mob *mob, const char *name)
{
    int part;
    part = func_088B9DB0(mob);
    if (part <= 0 || !mob->layout || (part = Mob_FindPart(mob->layout, name), part < 0)) {
        return 0;
    }
    return (MobPart *)mob->layout->tasks + part;
}
