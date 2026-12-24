#include "game/gfx_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/gfx_globals.h"

extern "C" {

void Gfx_InitMatrixStack(void)
{
    g_MatrixStackTop = g_MatrixStack;
    Vfpu_Mat4Identity(g_MatrixStack);
}
}
