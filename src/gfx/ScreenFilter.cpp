#include "game/addr.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/psp_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/screen_filter_globals.h"
#include "game/vec.h"
#include "game/gu.h"
#include "game/gfx_cmd.h"
#ifdef CCC_PORT
#include "wide.h"
#endif

void *ScreenFilter_Get(void)
{
    return ((char *)&g_ScreenFilter);
}

void ScreenFilter_Clear(void)
{
    (Addr) memset(&g_ScreenFilter, 0, 0x38);
}

void ScreenFilter_Set(Addr src)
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
    Addr savedStatus = (Addr)sceGuGetAllStatus();
    sceGuEnable(GU_DITHER);
    sceGuDisable(GU_STENCIL_TEST);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDepthMask(1);
    sceGuDisable(GU_CULL_FACE);
    sceGuTexFilter(GU_NEAREST, GU_NEAREST);
    sceGuTexFunc(GU_MODULATE, GU_RGBA);
    sceGuShadeModel(1);
    sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    switch (screenFilter->blend & 0xFF00) {
    case GFX_BLEND_ADD:
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, 0xFFFFFFFF);
        break;
    case GFX_BLEND_SUBTRACT:
        sceGuBlendFunc(GU_REVERSE_SUBTRACT, GU_SRC_ALPHA, GU_FIXED, 0, 0xFFFFFFFF);
        break;
    case GFX_BLEND_SUBTRACT_SCREEN:
        sceGuBlendFunc(GU_SUBTRACT, GU_SRC_ALPHA, GU_OTHER_COLOR, 0, 0);
        break;
    default:
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
        break;
    }
    sceGuEnable(GU_BLEND);
    sceGuSetStatus(GU_FRAGMENT_2X, 0);
    sceGuDisable(GU_TEXTURE);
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
#ifdef CCC_PORT
        // The tint also goes over what a picture of another shape shows more of.
        for (int j = 0; j < 4; j++)
            Wide_ReachEdges(&vertex[j].x, &vertex[j].y);
#endif
        sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED_SCREEN, 4, 0, vertex);
    }
    sceGuEnable(GU_TEXTURE);
    sceGuSetAllStatus((void *)savedStatus);
}
