#include "game/gfx_cmds.h"
#include "game/gfx_vertex.h"
#ifdef __cplusplus
extern "C" {
#endif

extern void *Gfx_UseTexture(int);
extern void func_0899699C(int);
extern void *sceGuGetMemory(unsigned int);
extern void Gfx_BindTexture(void *, int, int);
extern float func_08988E4C(float);
extern float func_08988F74(float);
extern void sceGuDrawArray(int, int, int, void *, void *);
extern void sceGuEnable(int);
int GfxCmd_RunRing(GfxRingCmd *c) {
    int i;
    TexColorVertex *b;
    void *k;
    float angle, add;
    k = Gfx_UseTexture(c->texture);
    if (!k) func_0899699C(9);
    b = (TexColorVertex *)sceGuGetMemory(sizeof(TexColorVertex) * (c->segments * 4 + 1));
    Gfx_BindTexture(k, c->blend, c->texture);
    angle = 0.0f;
    add = 6.2831855f / (float)c->segments;
    for (i = 0; i < c->segments * 4; i += 4) {
        b[i + 0].x = func_08988E4C(angle) * c->radius2 * c->scaleX;
        b[i + 0].y = func_08988F74(angle) * c->radius2 * c->scaleY;
        b[i + 0].z = 0.0f;
        b[i + 0].x += c->centerX;
        b[i + 0].y += c->centerY;
        b[i + 0].color = c->color2;
        b[i + 1].x = func_08988E4C(add + angle) * c->radius2 * c->scaleX;
        b[i + 1].y = func_08988F74(add + angle) * c->radius2 * c->scaleY;
        b[i + 1].z = 0.0f;
        b[i + 1].x += c->centerX;
        b[i + 1].y += c->centerY;
        b[i + 1].color = c->color2;
        b[i + 2].x = func_08988E4C(angle) * c->radius * c->scaleX;
        b[i + 2].y = func_08988F74(angle) * c->radius * c->scaleY;
        b[i + 2].z = 0.0f;
        b[i + 2].x += c->centerX;
        b[i + 2].y += c->centerY;
        b[i + 2].color = c->color;
        b[i + 3].x = func_08988E4C(add + angle) * c->radius * c->scaleX;
        b[i + 3].y = func_08988F74(add + angle) * c->radius * c->scaleY;
        b[i + 3].z = 0.0f;
        b[i + 3].x += c->centerX;
        b[i + 3].y += c->centerY;
        b[i + 3].color = c->color;
        angle += add;
        sceGuDrawArray(4, 0x80019F, 4, 0, &b[i]);
    }
    if (!k) sceGuEnable(9);
    return 1;
}
#ifdef __cplusplus
}
#endif
