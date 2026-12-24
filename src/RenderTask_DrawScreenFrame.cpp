#include "game/gfx_vertex.h"
#include "game/mob_layout.h"

extern "C" {

typedef struct {
    char pad00[0x8];
    int blend;
    int flip;
    int priority;
    char pad14[0x10];
    int redStyle;
    char pad28[0x15F];
    unsigned char alpha;
} Sub;
extern int g_DialogWindowLayer;
extern void Gfx_DrawPoly(float, float, TexColorVertex *, int, int, int, int, int);
extern void *SkillIcon_Get(void);
extern void SkillIcon_RequestFromFrame(void *);
int RenderTask_DrawScreenFrame(MobLayout *a0, Sub *a1) {
    TexColorVertex v[4];
    if (a1->alpha == 0) {
        return 1;
    }
    int layer = 0;
    unsigned int bgB, bgG, bgR;
    unsigned int brdB, brdG, brdR;
    if (a1->redStyle == 0) {
        bgB = 0xA0000;
        bgG = 0x600;
        bgR = 0x3;
        brdB = 0x820000;
        brdG = 0x8900;
        brdR = 0x13;
    } else {
        bgB = 0xA0000;
        bgG = 0x0;
        bgR = 0x8;
        brdB = 0x280000;
        brdG = 0x2800;
        brdR = 0xBC;
    }
    layer = a0->layer;
    if (g_DialogWindowLayer >= 0) {
        layer = g_DialogWindowLayer;
    }
    int i;
    for (i = 0; i < 4; i++) {
        v[i].u = 0.0f;
        v[i].v = 0.0f;
        v[i].z = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        v[i].color = (((unsigned int)(int)((float)a1->alpha * 204.0f / 255.0f) << 24) | bgB) | (bgG | bgR);
    }
    v[0].x = 3.0f;
    v[0].y = 3.0f;
    v[1].x = 477.0f;
    v[1].y = 3.0f;
    v[2].x = 3.0f;
    v[2].y = 269.0f;
    v[3].x = 477.0f;
    v[3].y = 269.0f;
    Gfx_DrawPoly(0.0f, 0.0f, v, a1->blend, a1->flip, -1, layer, a1->priority);
    for (i = 0; i < 4; i++) {
        v[i].color = (((unsigned int)(int)((float)a1->alpha * 255.0f / 255.0f) << 24) | brdB) | (brdG | brdR);
    }
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[1].x = 3.0f;
    v[1].y = 0.0f;
    v[2].x = 0.0f;
    v[2].y = 272.0f;
    v[3].x = 3.0f;
    v[3].y = 272.0f;
    Gfx_DrawPoly(0.0f, 0.0f, v, 0x100, a1->flip, -1, layer, a1->priority);
    v[0].x = 3.0f;
    v[0].y = 0.0f;
    v[1].x = 477.0f;
    v[1].y = 0.0f;
    v[2].x = 3.0f;
    v[2].y = 3.0f;
    v[3].x = 477.0f;
    v[3].y = 3.0f;
    Gfx_DrawPoly(0.0f, 0.0f, v, 0x100, a1->flip, -1, layer, a1->priority);
    v[0].x = 477.0f;
    v[0].y = 0.0f;
    v[1].x = 480.0f;
    v[1].y = 0.0f;
    v[2].x = 477.0f;
    v[2].y = 272.0f;
    v[3].x = 480.0f;
    v[3].y = 272.0f;
    Gfx_DrawPoly(0.0f, 0.0f, v, 0x100, a1->flip, -1, layer, a1->priority);
    v[0].x = 3.0f;
    v[0].y = 269.0f;
    v[1].x = 477.0f;
    v[1].y = 269.0f;
    v[2].x = 3.0f;
    v[2].y = 272.0f;
    v[3].x = 477.0f;
    v[3].y = 272.0f;
    Gfx_DrawPoly(0.0f, 0.0f, v, 0x100, a1->flip, -1, layer, a1->priority);
    void *p = SkillIcon_Get();
    if (p) {
        SkillIcon_RequestFromFrame(p);
    }
    return 1;
}
}
