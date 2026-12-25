#include "game/camera_globals.h"
#include "game/edram_funcs.h"
#include "game/frame_globals.h"
#include "game/game_camera_funcs.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/prim_filter_funcs.h"
#include "game/prim_filter_globals.h"
#include "game/psp_funcs.h"
#include "game/vec.h"

extern "C" {
extern const char D_089BE420[];
char *sceGeEdramGetAddr(void);
}

void *PrimFilter_GetBuffer(void)
{
    return g_PrimFilterBuffer;
}

void PrimFilter_InitBuffer(void)
{
    g_PrimFilterBuffer = Edram_New(0x10000, D_089BE420, 0x29);
}

void PrimFilter_SetFlags(unsigned int m)
{
    g_PrimFilterFlags = m | g_PrimFilterFlags;
}

void PrimFilter_ClearFlags(unsigned int m)
{
    g_PrimFilterFlags &= ~m;
}

inline char *Back(void)
{
    int second = 0;
    if (g_FrameIndex & 1)
        second = 1;
    char *b = 0;
    if (second)
        b = (char *)0x44000;
    return b;
}

inline void SetPos(TexColorVertex *vertex, float w, float h)
{
    vertex[0].x = 0.0f;
    vertex[0].y = 0.0f;
    vertex[0].z = 0.0f;
    vertex[1].x = w;
    vertex[1].y = 0.0f;
    vertex[1].z = 0.0f;
    vertex[2].x = 0.0f;
    vertex[2].y = h;
    vertex[2].z = 0.0f;
    vertex[3].x = w;
    vertex[3].y = h;
    vertex[3].z = 0.0f;
}

inline void SetUv(TexColorVertex *vertex, float w, float h)
{
    vertex[0].u = 0.0f;
    vertex[0].v = 0.0f;
    vertex[1].u = w;
    vertex[1].v = 0.0f;
    vertex[2].u = 0.0f;
    vertex[2].v = h;
    vertex[3].u = w;
    vertex[3].v = h;
}

inline void Col(TexColorVertex *vertex, unsigned c)
{
    for (int i = 0; i < 4; i++)
        vertex[i].color = c;
}

void PrimFilter_Capture(void)
{
    if (!(g_PrimFilterFlags & 7))
        return;
    int blur = 0;
    if (g_PrimFilterFlags & 5)
        blur = 1;
    g_PrimFilterFlags &= ~3;
    if (!g_PrimFilterBuffer)
        return;
    sceGuDrawBufferList((void *)1, (int *)0xCC000, 0x100);
    sceGuDisable(5);
    sceGuTexFilter(1, 1);
    sceGuTexFunc(0, 0);
    sceGuScissor(0, 0, 0x100, 0x80);
    sceGuEnable(9);
    sceGuDisable(6);
    sceGuTexMode(1, 0, 0, 0);
    sceGuDisable(4);
    sceGuDisable(1);
    sceGuClear(1);
    sceGuSetStatus(0x15, 0);
    char *ed = sceGeEdramGetAddr();
    sceGuTexImage(0, 0x200, 0x200, 0x200, Back() + (int)ed);
    TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(0x60);
    SetPos(vertex, 256.0f, 128.0f);
    Col(vertex, 0xFFFFFFFF);
    SetUv(vertex, 480.0f, 272.0f);
    sceGuDrawArray(4, (void *)0x80019F, 4, 0, vertex);
    sceGuClearColor(0);
    sceGuEnable(4);
    sceGuDrawBufferList((void *)1, (int *)0xDC000, 0x100);
    sceGuScissor(0, 0, 0x100, 0x80);
    sceGuTexImage(0, 0x100, 0x80, 0x100, (char *)((unsigned)ed + 0xCC000u));
    sceGuBlendFunc(0, 2, 10, 0, 0xFFFFFFFF);
    sceGuClearColor(0);
    sceGuClear(1);
    if (blur)
        sceGuEnable(6);
    int n = 1;
    if (blur)
        n = 4;
    for (int i = 0; i < n; i++) {
        TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(0x60);
        Vec2 of[4];
        of[0].x = -0.5f;
        of[0].y = -0.5f;
        of[1].x = 0.5f;
        of[1].y = -0.5f;
        of[2].x = -0.5f;
        of[2].y = 0.5f;
        of[3].x = 0.5f;
        of[3].y = 0.5f;
        SetPos(vertex, 256.0f, 128.0f);
        for (int j = 0; j < 4; j++) {
            if (blur) {
                vertex[j].x += of[i].x;
                vertex[j].y += of[i].y;
                vertex[j].color = 0x40FFFFFF;
            } else {
                vertex[j].color = 0xFFFFFFFF;
            }
        }
        SetUv(vertex, 256.0f, 128.0f);
        sceGuDrawArray(4, (void *)0x80019F, 4, 0, vertex);
    }
    sceGuCopyImage(1, 0, 0, 0x100, 0x80, 0x100, (char *)((unsigned)ed + 0xDC000u), 0, 0, 0x100, g_PrimFilterBuffer);
    sceGuTexFlush();
    sceGuTexSync();
    sceGuDrawBufferList((void *)1, (int *)Back(), 0x200);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuDepthBuffer((void *)0x88000, 0x200);
    sceGuClearColor(0);
    sceGuOffset(0x710, 0x778);
    Gfx_ResetState();
    sceGuEnable(1);
    GameCamera_ApplyViewport((GameCamera *)g_Camera, 0);
}
