#define LAYOUT_BOOL
#include "game/layout_funcs.h"

bool Layout_CreateMobFromScript(Layout *l, Script *script, int packId)
{
    if (!script)
        return false;
    Mob *mob = Mob_CreateOrFail(1, script, -1, 0, 0);
    if (!mob)
        return false;
    l->mob = mob;
    *mob->packs = packId;
    return true;
}
