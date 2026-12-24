#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/psp_funcs.h"

extern "C" {
typedef struct ScreenFilter
{
    int enabled;
    int blend;
    unsigned int colors[12];
} ScreenFilter;

extern ScreenFilter g_ScreenFilter;

void ScreenFilter_Draw(ScreenFilter *screenFilter)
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
    if (!screenFilter) {
        screenFilter = &g_ScreenFilter;
    }
    if (!screenFilter->enabled) {
        return;
    }
    int s1 = (int)sceGuGetAllStatus();
    sceGuEnable(6);
    sceGuDisable(3);
    sceGuDisable(1);
    sceGuDepthMask(1);
    sceGuDisable(5);
    sceGuTexFilter(0, 0);
    sceGuTexFunc(0, 1);
    sceGuShadeModel(1);
    sceGuTexWrap(1, 1);
    switch (screenFilter->blend & 0xFF00) {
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
            v[j].color = screenFilter->colors[(i / 3 + j / 2) * 4 + i % 3 + j % 2];
        }
        sceGuDrawArray(4, (void *)0x80019F, 4, 0, v);
    }
    sceGuEnable(9);
    sceGuSetAllStatus((void *)s1);
}
}
