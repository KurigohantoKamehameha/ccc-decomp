#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
void Gfx_SetWorldMatrix(const void *m)
{
    sceGuSetMatrix(2, (const float *)m);
}
}
