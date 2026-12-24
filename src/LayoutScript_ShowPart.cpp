#include "game/layout_script_funcs.h"
#include "game/layout_funcs.h"

struct U {
    unsigned f;
};

bool LayoutScript_ShowPart(void *script, void *part, bool on)
{
    struct U *u = (U *)LayoutScript_GetPart((Script *)script, (int)part);
    if (!u)
        return false;
    if (on == true)
        u->f &= ~4;
    else
        u->f |= 4;
    return true;
}
