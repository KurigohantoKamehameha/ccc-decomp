#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/gfx_globals.h"

extern "C" {

void Gfx_SetProjectionMatrix(const float *m)
{
    sceVfpuMemcpy((unsigned int *)g_ProjectionMatrix, (const unsigned int *)m, 0x40);
    sceGuSetMatrix(0, m);
}
}
