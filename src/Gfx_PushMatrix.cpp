#include "game/vec.h"

extern "C" Mat4 g_MatrixStack[];
extern "C" Mat4 *g_MatrixStackTop;
extern "C" void Gfx_SetWorldMatrix(Mat4 *);
extern "C" void sceVfpuMemcpy(void *, const void *, int);

extern "C" void Gfx_PushMatrix(Mat4 *m)
{
    if (g_MatrixStackTop < g_MatrixStack + 32) {
        g_MatrixStackTop++;
        sceVfpuMemcpy(g_MatrixStackTop, m, 0x40);
        Gfx_SetWorldMatrix(m);
    } else {
        Gfx_SetWorldMatrix(m);
    }
}
