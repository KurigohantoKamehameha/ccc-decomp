#include "game/vec.h"
#include "game/gfx_vertex.h"

extern "C" {
void *sceGuGetMemory(int);
float cosf(float);
float sinf(float);
void Vfpu_Mat4TransformVec4(struct Vec4A *, void *, struct Vec4A *);
void sceGuDrawArray(int, int, int, void *, void *);

void Gfx_DrawDisc(void *a0, Vec3 *a1, Vec3WA *segsArg, unsigned int centerCol, unsigned int edgeCol, float radius)
{
    int segs = (int)segsArg;
    float theta = 0.0f;
    struct TexColorVertex *v = (struct TexColorVertex *)sceGuGetMemory((segs + 2) * sizeof(struct TexColorVertex));
    float da;
    int i;
    v[0].color = centerCol;
    v[0].u = theta;
    v[0].v = theta;
    v[0].x = a1->x;
    v[0].y = a1->y;
    v[0].z = a1->z;
    da = 360.0f / (float)segs;
    for (i = segs + 1; i > 0; i--) {
        struct Vec4A pt;
        float rad = theta * 0.017453292f;
        pt.x = cosf(rad) * radius;
        pt.y = 0.0f;
        pt.z = sinf(rad) * radius;
        pt.w = 1.0f;
        if (a0) {
            Vfpu_Mat4TransformVec4(&pt, a0, &pt);
        }
        v[i].x = pt.x + a1->x;
        v[i].y = pt.y + a1->y;
        v[i].z = pt.z + a1->z;
        v[i].color = edgeCol;
        v[i].u = 0.0f;
        v[i].v = 0.0f;
        theta = da + theta;
    }
    sceGuDrawArray(5, 0x19F, segs + 2, 0, v);
}
}
