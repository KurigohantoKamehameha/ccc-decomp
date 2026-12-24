#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
extern char g_GuDisplayList[];

void Gfx_StartList(void)
{
    sceGuStart(0, g_GuDisplayList, 0x80000);
}
}
