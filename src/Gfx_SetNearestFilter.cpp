#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"

void Gfx_SetNearestFilter(void)
{
    sceGuTexFilter(0, 0);
}
