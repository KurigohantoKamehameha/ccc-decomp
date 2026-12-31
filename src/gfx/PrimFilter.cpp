#include "game/addr.h"
#include "game/camera_globals.h"
#include "game/edram_funcs.h"
#include "game/frame_globals.h"
#include "game/game_camera_funcs.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/prim_filter.h"
#include "game/prim_filter_funcs.h"
#include "game/prim_filter_globals.h"
#include "game/psp_funcs.h"
#include "game/vec.h"
#include "game/gu.h"
#include "game/vram.h"

void *PrimFilter_GetBuffer(void)
{
    return g_PrimFilterBuffer;
}

void PrimFilter_InitBuffer(void)
{
    g_PrimFilterBuffer = Edram_New(0x10000, "p:/Game2/Fate/Fate/IePSPlib/Graphic/2D/ie2d_prim_filter_psp.cpp", 0x29);
}

void PrimFilter_SetFlags(unsigned int flags)
{
    g_PrimFilterFlags = flags | g_PrimFilterFlags;
}

void PrimFilter_ClearFlags(unsigned int flags)
{
    g_PrimFilterFlags &= ~flags;
}

inline char *Back(void)
{
    int second = 0;
    if (g_FrameIndex & 1)
        second = 1;
    char *offset = 0;
    if (second)
        offset = (char *)VRAM_FRAME1;
    return offset;
}

inline void SetPos(TexColorVertex *vertex, float width, float height)
{
    vertex[0].x = 0.0f;
    vertex[0].y = 0.0f;
    vertex[0].z = 0.0f;
    vertex[1].x = width;
    vertex[1].y = 0.0f;
    vertex[1].z = 0.0f;
    vertex[2].x = 0.0f;
    vertex[2].y = height;
    vertex[2].z = 0.0f;
    vertex[3].x = width;
    vertex[3].y = height;
    vertex[3].z = 0.0f;
}

inline void SetUv(TexColorVertex *vertex, float width, float height)
{
    vertex[0].u = 0.0f;
    vertex[0].v = 0.0f;
    vertex[1].u = width;
    vertex[1].v = 0.0f;
    vertex[2].u = 0.0f;
    vertex[2].v = height;
    vertex[3].u = width;
    vertex[3].v = height;
}

inline void Col(TexColorVertex *vertex, unsigned color)
{
    for (int i = 0; i < 4; i++)
        vertex[i].color = color;
}

void PrimFilter_Capture(void)
{
    if (!(g_PrimFilterFlags & (PRIM_FILTER_BLUR_ONCE | PRIM_FILTER_COPY_ONCE | PRIM_FILTER_BLUR)))
        return;
    int blur = 0;
    if (g_PrimFilterFlags & (PRIM_FILTER_BLUR_ONCE | PRIM_FILTER_BLUR))
        blur = 1;
    g_PrimFilterFlags &= ~(PRIM_FILTER_BLUR_ONCE | PRIM_FILTER_COPY_ONCE);
    if (!g_PrimFilterBuffer)
        return;
    sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)VRAM_WORK, 0x100);
    sceGuDisable(GU_CULL_FACE);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexFunc(GU_MODULATE, GU_RGB);
    sceGuScissor(0, 0, 0x100, 0x80);
    sceGuEnable(GU_TEXTURE);
    sceGuDisable(GU_DITHER);
    sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
    sceGuDisable(GU_BLEND);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuClear(GU_CLEAR_COLOR);
    sceGuSetStatus(GU_FRAGMENT_2X, 0);
    char *edram = (char *)sceGeEdramGetAddr();
    sceGuTexImage(0, 0x200, 0x200, 0x200, Back() + (Addr)edram);
    TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(0x60);
    SetPos(vertex, 256.0f, 128.0f);
    Col(vertex, 0xFFFFFFFF);
    SetUv(vertex, 480.0f, 272.0f);
    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED_SCREEN, 4, 0, vertex);
    sceGuClearColor(0);
    sceGuEnable(GU_BLEND);
    sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)0xDC000, 0x100);
    sceGuScissor(0, 0, 0x100, 0x80);
    sceGuTexImage(0, 0x100, 0x80, 0x100, (char *)((UAddr)edram + VRAM_WORK));
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, 0xFFFFFFFF);
    sceGuClearColor(0);
    sceGuClear(GU_CLEAR_COLOR);
    if (blur)
        sceGuEnable(GU_DITHER);
    int passes = 1;
    if (blur)
        passes = 4;
    for (int i = 0; i < passes; i++) {
        TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(0x60);
        Vec2 offsets[4];
        offsets[0].x = -0.5f;
        offsets[0].y = -0.5f;
        offsets[1].x = 0.5f;
        offsets[1].y = -0.5f;
        offsets[2].x = -0.5f;
        offsets[2].y = 0.5f;
        offsets[3].x = 0.5f;
        offsets[3].y = 0.5f;
        SetPos(vertex, 256.0f, 128.0f);
        for (int j = 0; j < 4; j++) {
            if (blur) {
                vertex[j].x += offsets[i].x;
                vertex[j].y += offsets[i].y;
                vertex[j].color = 0x40FFFFFF;
            } else {
                vertex[j].color = 0xFFFFFFFF;
            }
        }
        SetUv(vertex, 256.0f, 128.0f);
        sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED_SCREEN, 4, 0, vertex);
    }
    sceGuCopyImage(
        GU_FORMAT_5551, 0, 0, 0x100, 0x80, 0x100, (char *)((UAddr)edram + 0xDC000u), 0, 0, 0x100, g_PrimFilterBuffer);
    sceGuTexFlush();
    sceGuTexSync();
    sceGuDrawBufferList((void *)GU_FORMAT_5551, (int *)Back(), 0x200);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuDepthBuffer((void *)VRAM_DEPTH, 0x200);
    sceGuClearColor(0);
    sceGuOffset(0x710, 0x778);
    Gfx_ResetState();
    sceGuEnable(GU_DEPTH_TEST);
    GameCamera_ApplyViewport((GameCamera *)g_Camera, 0);
}
