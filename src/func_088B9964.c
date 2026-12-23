#include "game/layout_funcs.h"

Script *func_088B9964(int id, int bank, unsigned char reset, unsigned char copy)
{
    Script *script = LayoutRes_Get(id, copy != 0);
    if (!script)
        return 0;
    if (reset == 1)
        func_088B988C(id);
    Mob_SetFrame(script, bank);
    return script;
}
