#include "game/gfx_cmds.h"
#include "game/gfx_vertex.h"

extern "C" {
TexColorVertex *sceGuGetMemory(int);
int Gfx_UseTexture(int);
void Gfx_BindTexture(int, int, int);
void sceGuDisable(int);
void sceGuDrawArray(int, int, int, void *, void *);
void sceGuEnable(int);
float cosf(float);
float sinf(float);

int GfxCmd_RunCircle(GfxCircleCmd *o)
{
    TexColorVertex *v = sceGuGetMemory((o->segments + 2) * sizeof(TexColorVertex));
    int t;
    float da, theta;
    int i;
    TexColorVertex *p;
    v[0].color = o->centerColor;
    t = Gfx_UseTexture(o->texture);
    Gfx_BindTexture(t, o->blend, o->texture);
    if (!t)
        sceGuDisable(9);
    v[0].x = o->centerX;
    v[0].y = o->centerY;
    v[0].z = 0.0f;
    theta = 0.0f;
    da = 6.2831855f / (float)o->segments;
    for (i = 0; i < o->segments + 1; i++) {
        v[i + 1].x = cosf(theta) * o->radius * o->scaleX;
        v[i + 1].y = sinf(theta) * o->radius * o->scaleY;
        v[i + 1].z = 0.0f;
        v[i + 1].x += o->centerX;
        theta += da;
        v[i + 1].y += o->centerY;
        v[i + 1].color = o->edgeColor;
    }
    sceGuDrawArray(5, 0x80019F, o->segments + 2, 0, v);
    if (!t)
        sceGuEnable(9);
    return 1;
}
}
