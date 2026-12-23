#include "game/layout_funcs.h"

unsigned char Layout_CreateMob(Layout *l, int id, int packId)
{
    Script *script = LayoutRes_Get(id, 1);
    if (!script)
        return 0;
    Layout_CreateMobFromScript(l, script, packId);
    return 1;
}
