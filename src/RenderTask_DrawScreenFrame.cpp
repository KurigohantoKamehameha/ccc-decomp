#include "game/mob_layout.h"

extern "C" {
typedef struct {
    float u, v;
    unsigned int color;
    float x, y, z;
} Vtx;

typedef struct {
    char pad00[0x8];
    int f08;
    int f0C;
    int f10;
    char pad14[0x10];
    int f24;
    char pad28[0x15F];
    unsigned char f187;
} Sub;
extern int g_DialogWindowLayer;
extern void Gfx_DrawPoly(float, float, Vtx *, int, int, int, int, int);
extern void *func_0888E758(void);
extern void func_0888E7BC(void *);
int RenderTask_DrawScreenFrame(MobLayout *a0, Sub *a1) {
    Vtx v[4];
    if (a1->f187 == 0) {
        return 1;
    }
    int layer = 0;
    unsigned int bgB, bgG, bgR;
    unsigned int brdB, brdG, brdR;
    if (a1->f24 == 0) {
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
        v[i].color = (((unsigned int)(int)((float)a1->f187 * 204.0f / 255.0f) << 24) | bgB) | (bgG | bgR);
    }
    v[0].x = 3.0f;
    v[0].y = 3.0f;
    v[1].x = 477.0f;
    v[1].y = 3.0f;
    v[2].x = 3.0f;
    v[2].y = 269.0f;
    v[3].x = 477.0f;
    v[3].y = 269.0f;
    Gfx_DrawPoly(0.0f, 0.0f, v, a1->f08, a1->f0C, -1, layer, a1->f10);
    for (i = 0; i < 4; i++) {
        v[i].color = (((unsigned int)(int)((float)a1->f187 * 255.0f / 255.0f) << 24) | brdB) | (brdG | brdR);
    }
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[1].x = 3.0f;
    v[1].y = 0.0f;
    v[2].x = 0.0f;
    v[2].y = 272.0f;
    v[3].x = 3.0f;
    v[3].y = 272.0f;
    Gfx_DrawPoly(0.0f, 0.0f, v, 0x100, a1->f0C, -1, layer, a1->f10);
    v[0].x = 3.0f;
    v[0].y = 0.0f;
    v[1].x = 477.0f;
    v[1].y = 0.0f;
    v[2].x = 3.0f;
    v[2].y = 3.0f;
    v[3].x = 477.0f;
    v[3].y = 3.0f;
    Gfx_DrawPoly(0.0f, 0.0f, v, 0x100, a1->f0C, -1, layer, a1->f10);
    v[0].x = 477.0f;
    v[0].y = 0.0f;
    v[1].x = 480.0f;
    v[1].y = 0.0f;
    v[2].x = 477.0f;
    v[2].y = 272.0f;
    v[3].x = 480.0f;
    v[3].y = 272.0f;
    Gfx_DrawPoly(0.0f, 0.0f, v, 0x100, a1->f0C, -1, layer, a1->f10);
    v[0].x = 3.0f;
    v[0].y = 269.0f;
    v[1].x = 477.0f;
    v[1].y = 269.0f;
    v[2].x = 3.0f;
    v[2].y = 272.0f;
    v[3].x = 477.0f;
    v[3].y = 272.0f;
    Gfx_DrawPoly(0.0f, 0.0f, v, 0x100, a1->f0C, -1, layer, a1->f10);
    void *p = func_0888E758();
    if (p) {
        func_0888E7BC(p);
    }
    return 1;
}
}
