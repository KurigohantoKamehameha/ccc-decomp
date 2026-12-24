#include "game/vec.h"
#include "game/gfx_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" Mat4 g_MatrixStack[];
extern "C" Mat4 *g_MatrixStackTop;

void Gfx_PushMatrix(Mat4 *m)
{
    if (g_MatrixStackTop < g_MatrixStack + 32) {
        g_MatrixStackTop++;
        sceVfpuMemcpy((unsigned int *)g_MatrixStackTop, (const unsigned int *)m, 0x40);
        Gfx_SetWorldMatrix(m);
    } else {
        Gfx_SetWorldMatrix(m);
    }
}
