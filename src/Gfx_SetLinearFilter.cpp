#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"

void Gfx_SetLinearFilter(void)
{
    sceGuTexFilter(1, 1);
}
