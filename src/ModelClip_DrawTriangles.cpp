#include "game/model_clip_funcs.h"
#include "game/model_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
typedef struct Tri {
    char b[0x48];
} Tri;

int ModelClip_DrawTriangles(void *ctx, void *a, int b, int c, Tri *t, unsigned int n)
{
    void *vt = (void *)Model_GetVertexFormat((Model *)ctx, 0, c);
    unsigned int i;
    for (i = 0; i < n; i += 3, t++) {
        if (ModelClip_ClipTriangle((int)ctx, (Plane *)a, b, (TexColorVertex *)t) != 0)
            sceGuDrawArray(4, vt, 3, 0, t);
    }
    return 0;
}
}
