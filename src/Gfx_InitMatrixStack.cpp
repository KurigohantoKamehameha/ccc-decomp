#include "game/gfx_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern char g_MatrixStack[];
extern void *g_MatrixStackTop;

void Gfx_InitMatrixStack(void)
{
    g_MatrixStackTop = g_MatrixStack;
    Vfpu_Mat4Identity(g_MatrixStack);
}
}
