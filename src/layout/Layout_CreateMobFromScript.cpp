#define LAYOUT_BOOL
#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

bool Layout_CreateMobFromScript(Layout *layout, Script *script, int packId)
{
    if (!script)
        return false;
    Mob *mob = Mob_CreateOrFail(1, script, -1, 0, 0);
    if (!mob)
        return false;
    layout->mob = mob;
    *mob->packs = packId;
    return true;
}
