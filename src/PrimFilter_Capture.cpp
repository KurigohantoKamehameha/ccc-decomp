#include "game/gfx_vertex.h"
#include "game/vec.h"

extern "C" { extern int g_FrameIndex; extern void *g_Camera; void sceGuStart(int, void *, int); void sceGuDrawBufferList(int, void *, int); void sceGuDepthBuffer(void *, int); void func_0899699C(int); void sceGuTexFilter(int, int); void sceGuTexFunc(int, int); void sceGuScissor(int, int, int, int); void func_08997110(int, int, int, int); void guState_08996E08(int); void sceGuDisable(int, int); void sceGuEnable(int); void func_0899728C(int, int, int, int, void *); void *sceGuGetMemory(int); void func_08996FA8(int); void sceGuDrawArray(int, int, int, void *, void *); void sceGuCopyImage(int, int, int, int, int, int, void *, int, int, int, void *); void sceGuTexSync(void); void func_08997350(void); void sceGuSetAllStatus(int); char *sceGeEdramGetAddr(void); void func_08996DD4(int); void sceGuOffset(int, int); void Gfx_ResetState(void); void GameCamera_ApplyViewport(void *, int); void sceGuBlendFunc(int, int, int, unsigned, unsigned); int func_08996A84(void); void sceGuDepthMask(int); void sceGuViewport(int, int, int, int); void func_08996744(int); void sceGuCallList(void *); }
inline char *Back(void) { int second = 0; if (g_FrameIndex & 1) second = 1; char *b = 0; if (second) b = (char *)0x44000; return b; }
inline void Pos(TexColorVertex *v, float w, float h) { v[0].x = 0.0f; v[0].y = 0.0f; v[0].z = 0.0f; v[1].x = w; v[1].y = 0.0f; v[1].z = 0.0f; v[2].x = 0.0f; v[2].y = h; v[2].z = 0.0f; v[3].x = w; v[3].y = h; v[3].z = 0.0f; }
inline void Uv(TexColorVertex *v, float w, float h) { v[0].u = 0.0f; v[0].v = 0.0f; v[1].u = w; v[1].v = 0.0f; v[2].u = 0.0f; v[2].v = h; v[3].u = w; v[3].v = h; }
inline void Col(TexColorVertex *v, unsigned c) { for (int i = 0; i < 4; i++) v[i].color = c; }
extern "C" { extern int g_PrimFilterFlags; extern void *g_PrimFilterBuffer; }
extern "C" void PrimFilter_Capture(void)
{
    if (!(g_PrimFilterFlags & 7)) return;
    int blur = 0;
    if (g_PrimFilterFlags & 5) blur = 1;
    g_PrimFilterFlags &= ~3;
    if (!g_PrimFilterBuffer) return;
    sceGuDrawBufferList(1, (void *)0xCC000, 0x100);
    func_0899699C(5);
    sceGuTexFilter(1, 1);
    sceGuTexFunc(0, 0);
    sceGuScissor(0, 0, 0x100, 0x80);
    sceGuEnable(9);
    func_0899699C(6);
    func_08997110(1, 0, 0, 0);
    func_0899699C(4);
    func_0899699C(1);
    guState_08996E08(1);
    sceGuDisable(0x15, 0);
    char *ed = sceGeEdramGetAddr();
    func_0899728C(0, 0x200, 0x200, 0x200, Back() + (int)ed);
    TexColorVertex *v = (TexColorVertex *)sceGuGetMemory(0x60);
    Pos(v, 256.0f, 128.0f);
    Col(v, 0xFFFFFFFF);
    Uv(v, 480.0f, 272.0f);
    sceGuDrawArray(4, 0x80019F, 4, 0, v);
    func_08996DD4(0);
    sceGuEnable(4);
    sceGuDrawBufferList(1, (void *)0xDC000, 0x100);
    sceGuScissor(0, 0, 0x100, 0x80);
    func_0899728C(0, 0x100, 0x80, 0x100, (char *)((unsigned)ed + 0xCC000u));
    sceGuBlendFunc(0, 2, 10, 0, 0xFFFFFFFF);
    func_08996DD4(0);
    guState_08996E08(1);
    if (blur) sceGuEnable(6);
    int n = 1;
    if (blur) n = 4;
    for (int i = 0; i < n; i++) {
        TexColorVertex *v = (TexColorVertex *)sceGuGetMemory(0x60);
        Vec2 of[4];
        of[0].x = -0.5f; of[0].y = -0.5f;
        of[1].x = 0.5f; of[1].y = -0.5f;
        of[2].x = -0.5f; of[2].y = 0.5f;
        of[3].x = 0.5f; of[3].y = 0.5f;
        Pos(v, 256.0f, 128.0f);
        for (int j = 0; j < 4; j++) {
            if (blur) {
                v[j].x += of[i].x;
                v[j].y += of[i].y;
                v[j].color = 0x40FFFFFF;
            } else {
                v[j].color = 0xFFFFFFFF;
            }
        }
        Uv(v, 256.0f, 128.0f);
        sceGuDrawArray(4, 0x80019F, 4, 0, v);
    }
    sceGuCopyImage(1, 0, 0, 0x100, 0x80, 0x100, (char *)((unsigned)ed + 0xDC000u), 0, 0, 0x100, g_PrimFilterBuffer);
    func_08997350();
    sceGuTexSync();
    sceGuDrawBufferList(1, Back(), 0x200);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuDepthBuffer((void *)0x88000, 0x200);
    func_08996DD4(0);
    sceGuOffset(0x710, 0x778);
    Gfx_ResetState();
    sceGuEnable(1);
    GameCamera_ApplyViewport(g_Camera, 0);
}