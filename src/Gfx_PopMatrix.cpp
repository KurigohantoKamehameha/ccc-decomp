#include "game/vec.h"
#include "game/gfx_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" Mat4 g_MatrixStack[];
extern "C" Mat4 *g_MatrixStackTop;

void Gfx_PopMatrix(void)
{
    if (g_MatrixStackTop > g_MatrixStack) {
        g_MatrixStackTop--;
        Gfx_SetWorldMatrix(g_MatrixStackTop);
    } else {
        Mat4 m;
        Vfpu_Mat4Identity(&m);
        Gfx_SetWorldMatrix(&m);
    }
}
