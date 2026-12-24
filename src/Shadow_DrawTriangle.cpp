#include "game/vec.h"
#include "game/gfx_vertex.h"

extern "C" {
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, const void *, const void *);

void Shadow_DrawTriangle(Vec4 *p, int a, unsigned int color)
{
    TexColorVertex *v = (TexColorVertex *)sceGuGetMemory(sizeof(TexColorVertex) * 3);
    int i;
    for (i = 0; i < 3; i++) {
        v[i].x = p[i].x;
        v[i].y = p[i].y;
        v[i].z = p[i].z;
        v[i].color = color;
    }
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].u = 1.0f;
    v[1].v = 0.0f;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    sceGuDrawArray(4, 0x19F, 3, 0, v);
}
}
