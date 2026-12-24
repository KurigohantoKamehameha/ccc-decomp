#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"

unsigned char Layout_CreateMob(Layout *layout, int id, int packId)
{
    Script *script = LayoutRes_Get(id, 1);
    if (!script)
        return 0;
    Layout_CreateMobFromScript(layout, script, packId);
    return 1;
}
