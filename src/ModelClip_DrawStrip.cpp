#include "game/gfx_vertex.h"
#include "game/model_clip_funcs.h"
#include "game/model_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
int ModelClip_DrawStrip(void *ctx, void *a, int b, int c, TexColorVertex *texColorVertex, unsigned int n)
{
    void *vt = (void *)Model_GetVertexFormat((Model *)ctx, 0, c);
    unsigned int i;
    for (i = 0; i + 2 < n; i++, texColorVertex++) {
        if (ModelClip_ClipTriangle((int)ctx, (Plane *)a, b, texColorVertex) != 0)
            sceGuDrawArray(4, vt, 3, 0, texColorVertex);
    }
    return 0;
}
}
