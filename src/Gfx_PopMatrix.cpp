#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" Mat4 g_MatrixStack[];
extern "C" Mat4 *g_MatrixStackTop;
extern "C" void Gfx_SetWorldMatrix(Mat4 *);

extern "C" void Gfx_PopMatrix(void)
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
