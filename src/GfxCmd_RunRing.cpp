#include "game/gfx_cmds.h"
#include "game/gfx_vertex.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"
#include "game/psp_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

int GfxCmd_RunRing(GfxRingCmd *gfxRingCmd)
{
    int i;
    TexColorVertex *b;
    void *k;
    float angle, add;
    k = Gfx_UseTexture(gfxRingCmd->texture);
    if (!k)
        sceGuDisable(9);
    b = (TexColorVertex *)sceGuGetMemory(sizeof(TexColorVertex) * (gfxRingCmd->segments * 4 + 1));
    Gfx_BindTexture((TexRef *)k, gfxRingCmd->blend, gfxRingCmd->texture);
    angle = 0.0f;
    add = 6.2831855f / (float)gfxRingCmd->segments;
    for (i = 0; i < gfxRingCmd->segments * 4; i += 4) {
        b[i + 0].x = cosf(angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleX;
        b[i + 0].y = sinf(angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleY;
        b[i + 0].z = 0.0f;
        b[i + 0].x += gfxRingCmd->centerX;
        b[i + 0].y += gfxRingCmd->centerY;
        b[i + 0].color = gfxRingCmd->color2;
        b[i + 1].x = cosf(add + angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleX;
        b[i + 1].y = sinf(add + angle) * gfxRingCmd->radius2 * gfxRingCmd->scaleY;
        b[i + 1].z = 0.0f;
        b[i + 1].x += gfxRingCmd->centerX;
        b[i + 1].y += gfxRingCmd->centerY;
        b[i + 1].color = gfxRingCmd->color2;
        b[i + 2].x = cosf(angle) * gfxRingCmd->radius * gfxRingCmd->scaleX;
        b[i + 2].y = sinf(angle) * gfxRingCmd->radius * gfxRingCmd->scaleY;
        b[i + 2].z = 0.0f;
        b[i + 2].x += gfxRingCmd->centerX;
        b[i + 2].y += gfxRingCmd->centerY;
        b[i + 2].color = gfxRingCmd->color;
        b[i + 3].x = cosf(add + angle) * gfxRingCmd->radius * gfxRingCmd->scaleX;
        b[i + 3].y = sinf(add + angle) * gfxRingCmd->radius * gfxRingCmd->scaleY;
        b[i + 3].z = 0.0f;
        b[i + 3].x += gfxRingCmd->centerX;
        b[i + 3].y += gfxRingCmd->centerY;
        b[i + 3].color = gfxRingCmd->color;
        angle += add;
        sceGuDrawArray(4, (void *)0x80019F, 4, 0, &b[i]);
    }
    if (!k)
        sceGuEnable(9);
    return 1;
}
#ifdef __cplusplus
}
#endif
