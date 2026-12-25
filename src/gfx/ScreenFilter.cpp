#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/psp_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/screen_filter_globals.h"
#include "game/vec.h"

void *ScreenFilter_Get(void)
{
    return ((char *)&g_ScreenFilter);
}

void ScreenFilter_Clear(void)
{
    (int)memset(&g_ScreenFilter, 0, 0x38);
}

void ScreenFilter_Set(int src)
{
    memcpy(&g_ScreenFilter, (const void *)src, 0x38);
}

void ScreenFilter_SetEnabled(int enabled)
{
    (*(int *)&g_ScreenFilter) = enabled;
}

void ScreenFilter_Draw(ScreenFilter *screenFilter)
{
    Vec4A points[6];
    points[0].x = 0.0f;
    points[0].y = 0.0f;
    points[1].x = 160.0f;
    points[1].y = 0.0f;
    points[2].x = 320.0f;
    points[2].y = 0.0f;
    points[3].x = 0.0f;
    points[3].y = 136.0f;
    points[4].x = 160.0f;
    points[4].y = 136.0f;
    points[5].x = 320.0f;
    points[5].y = 136.0f;
    if (!screenFilter) {
        screenFilter = &g_ScreenFilter;
    }
    if (!screenFilter->enabled) {
        return;
    }
    int savedStatus = (int)sceGuGetAllStatus();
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
        TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(0x60);
        vertex[0].x = points[i].x;
        vertex[0].y = points[i].y;
        vertex[0].z = 0.0f;
        vertex[1].x = points[i].x + 160.0f;
        vertex[1].y = points[i].y;
        vertex[1].z = 0.0f;
        vertex[2].x = points[i].x;
        vertex[2].y = points[i].y + 136.0f;
        vertex[2].z = 0.0f;
        vertex[3].x = points[i].x + 160.0f;
        vertex[3].y = points[i].y + 136.0f;
        vertex[3].z = 0.0f;
        vertex[0].u = 0.0f;
        vertex[0].v = 0.0f;
        vertex[1].u = 0.0f;
        vertex[1].v = 0.0f;
        vertex[2].u = 0.0f;
        vertex[2].v = 0.0f;
        vertex[3].u = 0.0f;
        vertex[3].v = 0.0f;
        for (int j = 0; j < 4; j++) {
            vertex[j].color = screenFilter->colors[(i / 3 + j / 2) * 4 + i % 3 + j % 2];
        }
        sceGuDrawArray(4, (void *)0x80019F, 4, 0, vertex);
    }
    sceGuEnable(9);
    sceGuSetAllStatus((void *)savedStatus);
}
