#include "game/gfx_vertex.h"
#include "game/vec.h"

extern "C" {

typedef struct Obj
{
    int enabled;
    int blend;
    unsigned int colors[12];
} Obj;

extern Obj g_ScreenFilter;
extern int sceGuGetAllStatus(void);
extern void sceGuEnable(int);
extern void sceGuDisable(int);
extern void sceGuDepthMask(int);
extern void sceGuTexFilter(int, int);
extern void sceGuTexFunc(int, int);
extern void sceGuShadeModel(int);
extern void sceGuTexWrap(int, int);
extern void sceGuBlendFunc(int, int, int, unsigned int, unsigned int);
extern void sceGuSetStatus(int, int);
extern void *sceGuGetMemory(int);
extern void sceGuDrawArray(int, int, int, void *, void *);
extern void sceGuSetAllStatus(int);

void ScreenFilter_Draw(Obj *a0)
{
    Vec4A pts[6];
    pts[0].x = 0.0f;
    pts[0].y = 0.0f;
    pts[1].x = 160.0f;
    pts[1].y = 0.0f;
    pts[2].x = 320.0f;
    pts[2].y = 0.0f;
    pts[3].x = 0.0f;
    pts[3].y = 136.0f;
    pts[4].x = 160.0f;
    pts[4].y = 136.0f;
    pts[5].x = 320.0f;
    pts[5].y = 136.0f;
    if (!a0) {
        a0 = &g_ScreenFilter;
    }
    if (!a0->enabled) {
        return;
    }
    int s1 = sceGuGetAllStatus();
    sceGuEnable(6);
    sceGuDisable(3);
    sceGuDisable(1);
    sceGuDepthMask(1);
    sceGuDisable(5);
    sceGuTexFilter(0, 0);
    sceGuTexFunc(0, 1);
    sceGuShadeModel(1);
    sceGuTexWrap(1, 1);
    switch (a0->blend & 0xFF00) {
    case 0x100:
        sceGuBlendFunc(0, 2, 10, 0, 0xFFFFFFFF);
        break;
    case 0x200:
        sceGuBlendFunc(2, 2, 10, 0, 0xFFFFFFFF);
        break;
    case 0x300:
        sceGuBlendFunc(1, 2, 0, 0, 0);
        break;
    default:
        sceGuBlendFunc(0, 2, 3, 0, 0);
        break;
    }
    sceGuEnable(4);
    sceGuSetStatus(0x15, 0);
    sceGuDisable(9);
    for (int i = 0; i < 6; i++) {
        TexColorVertex *v = (TexColorVertex *)sceGuGetMemory(0x60);
        v[0].x = pts[i].x;
        v[0].y = pts[i].y;
        v[0].z = 0.0f;
        v[1].x = pts[i].x + 160.0f;
        v[1].y = pts[i].y;
        v[1].z = 0.0f;
        v[2].x = pts[i].x;
        v[2].y = pts[i].y + 136.0f;
        v[2].z = 0.0f;
        v[3].x = pts[i].x + 160.0f;
        v[3].y = pts[i].y + 136.0f;
        v[3].z = 0.0f;
        v[0].u = 0.0f;
        v[0].v = 0.0f;
        v[1].u = 0.0f;
        v[1].v = 0.0f;
        v[2].u = 0.0f;
        v[2].v = 0.0f;
        v[3].u = 0.0f;
        v[3].v = 0.0f;
        for (int j = 0; j < 4; j++) {
            v[j].color = a0->colors[(i / 3 + j / 2) * 4 + i % 3 + j % 2];
        }
        sceGuDrawArray(4, 0x80019F, 4, 0, v);
    }
    sceGuEnable(9);
    sceGuSetAllStatus(s1);
}
}
