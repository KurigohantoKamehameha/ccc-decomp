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

int GfxCmd_RunCircle(GfxCircleCmd *gfxCircleCmd)
{
    TexColorVertex *v = sceGuGetMemory((gfxCircleCmd->segments + 2) * sizeof(TexColorVertex));
    int t;
    float da, theta;
    int i;
    TexColorVertex *p;
    v[0].color = gfxCircleCmd->centerColor;
    t = Gfx_UseTexture(gfxCircleCmd->texture);
    Gfx_BindTexture(t, gfxCircleCmd->blend, gfxCircleCmd->texture);
    if (!t)
        sceGuDisable(9);
    v[0].x = gfxCircleCmd->centerX;
    v[0].y = gfxCircleCmd->centerY;
    v[0].z = 0.0f;
    theta = 0.0f;
    da = 6.2831855f / (float)gfxCircleCmd->segments;
    for (i = 0; i < gfxCircleCmd->segments + 1; i++) {
        v[i + 1].x = cosf(theta) * gfxCircleCmd->radius * gfxCircleCmd->scaleX;
        v[i + 1].y = sinf(theta) * gfxCircleCmd->radius * gfxCircleCmd->scaleY;
        v[i + 1].z = 0.0f;
        v[i + 1].x += gfxCircleCmd->centerX;
        theta += da;
        v[i + 1].y += gfxCircleCmd->centerY;
        v[i + 1].color = gfxCircleCmd->edgeColor;
    }
    sceGuDrawArray(5, 0x80019F, gfxCircleCmd->segments + 2, 0, v);
    if (!t)
        sceGuEnable(9);
    return 1;
}
}
