#include "game/layout_funcs.h"

extern "C" {
Script *LayoutRes_GetScript(int id, int bank, unsigned char reset, unsigned char copy)
{
    Script *script = LayoutRes_Get(id, copy != 0);
    if (!script)
        return 0;
    if (reset == 1)
        LayoutRes_CenterScripts(id);
    Mob_SetFrame(script, bank);
    return script;
}
}
