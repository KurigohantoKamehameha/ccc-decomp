#include "game/layout_funcs.h"

unsigned char func_088B9A04(Layout *l, int id, int packId)
{
    Script *script = LayoutRes_Get(id, 1);
    if (!script)
        return 0;
    func_088B9A70(l, script, packId);
    return 1;
}
