#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"
#include "game/gfx_globals.h"

extern "C" {

void Gfx_StartList(void)
{
    sceGuStart(0, g_GuDisplayList, 0x80000);
}
}
