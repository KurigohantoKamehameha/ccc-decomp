#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

struct HexVtx {
    float u, v;
    unsigned int color;
    float x, y, z;
};
struct Hex {
    struct HexVtx v[8];
};
struct LineVtx {
    unsigned int color;
    float x, y, z;
};
struct Data {
    struct Hex hexes[0x69];
    char pad1[0xBB08 - 0x69 * 0xC0];
    unsigned char alphas[0x69];
};
struct Global970 {
    struct Data *data;
    signed char flags;
    char pad[3];
    void *tex;
    char pad2[5];
    unsigned char f11;
};
extern struct Global970 g_ScreenBreak;
int func_08996A84(void);
void sceGuSetAllStatus(int);
void sceGuSetMatrix(int, struct Mat44A *);
void sceVfpuOrthoMatrix(struct Mat44A *, float, float, float, float, float, float);
void func_089994E4(struct Mat44A *, struct Vec3WA *, struct Vec3WA *, struct Vec3WA *);
void sceGuEnable(int);
void sceGuBlendFunc(int, int, int, int, int);
void sceGuTexOffset(float, float);
void sceGuTexWrap(int, int);
void sceGuTexFunc(int, int);
void sceGuTexFilter(int, int);
void func_08997110(int, int, int, int);
void func_0899728C(int, int, int, int, void *);
void sceGuScissor(int, int, int, int);
void sceKernelDcacheWritebackRange(void *, int);
void sceGuDrawArrayN(int, int, int, int, void *, void *);
void func_0899699C(int);
void sceGuDisable(int, int);
void *sceGuGetMemory(int);
void EffectCamera_GetProjection(struct Mat44A *);
struct Mat44A *EffectCamera_GetView(struct Mat44A *);
void EffectScreen_DrawNoise(unsigned char);
void ScreenBreak_DrawShards(void) {
    unsigned int rgb = 0x00FFFF00;
    int st;
    struct Mat44A m0, m1, m2;
    struct Vec3WA at, eye, up;
    struct Mat44A m3, m4;
    if (!(g_ScreenBreak.flags & 1) || !(g_ScreenBreak.flags & 2) || !g_ScreenBreak.data) return;
    st = func_08996A84();
    sceGuSetAllStatus(0);
    at.x = 0.0f; at.y = 0.0f; at.z = 0.0f; at.w = 0;
    eye.x = 0.0f; eye.y = 0.0f; eye.z = 50.0f; eye.w = 0;
    up.x = 0.0f; up.y = 1.0f; up.z = 0.0f; up.w = 0;
    Vfpu_Mat4Identity(&m0);
    sceGuSetMatrix(3, &m0);
    Vfpu_Mat4Identity(&m0);
    sceVfpuOrthoMatrix(&m0, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(0, &m0);
    Vfpu_Mat4Identity(&m1);
    func_089994E4(&m1, &eye, &at, &up);
    sceGuSetMatrix(1, &m1);
    Vfpu_Mat4Identity(&m2);
    sceGuSetMatrix(2, &m2);
    sceGuEnable(4);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(0, 0);
    sceGuTexFunc(0, 0);
    sceGuTexFilter(1, 1);
    func_08997110(1, 0, 0, 0);
    func_0899728C(0, 0x100, 0x80, 0x100, g_ScreenBreak.tex);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuEnable(9);
    sceKernelDcacheWritebackRange(g_ScreenBreak.data->hexes, 0x4EC0);
    sceGuDrawArrayN(5, 0x19F, 8, 0x69, 0, g_ScreenBreak.data->hexes);
    func_0899699C(9);
    sceGuDisable(0x15, 1);
    sceGuBlendFunc(0, 6, 0xA, 0, -1);
    if (!(g_ScreenBreak.flags & 8)) {
        struct LineVtx *v = (struct LineVtx *)sceGuGetMemory(0x2DF0);
        int count = 0;
        int i;
        int idx = 0;
        for (i = 0; i < 0x69; i++) {
            v[idx].x = g_ScreenBreak.data->hexes[i].v[1].x;
            v[idx].y = g_ScreenBreak.data->hexes[i].v[1].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.data->alphas[i] << 24) | rgb;
            idx++;
            v[idx].x = g_ScreenBreak.data->hexes[i].v[2].x;
            v[idx].y = g_ScreenBreak.data->hexes[i].v[2].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.data->alphas[i] << 24) | rgb;
            idx++;
            v[idx].x = g_ScreenBreak.data->hexes[i].v[3].x;
            v[idx].y = g_ScreenBreak.data->hexes[i].v[3].y;
            v[idx].color = ((unsigned int)g_ScreenBreak.data->alphas[i] << 24) | rgb; v[idx].z = 0.0f;
            idx++;
            v[idx].x = g_ScreenBreak.data->hexes[i].v[4].x;
            v[idx].y = g_ScreenBreak.data->hexes[i].v[4].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.data->alphas[i] << 24) | rgb;
            idx++;
            v[idx].x = g_ScreenBreak.data->hexes[i].v[5].x;
            v[idx].y = g_ScreenBreak.data->hexes[i].v[5].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.data->alphas[i] << 24) | rgb;
            idx++;
            v[idx].x = g_ScreenBreak.data->hexes[i].v[6].x;
            v[idx].y = g_ScreenBreak.data->hexes[i].v[6].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.data->alphas[i] << 24) | rgb;
            idx++;
            v[idx].x = g_ScreenBreak.data->hexes[i].v[7].x;
            v[idx].y = g_ScreenBreak.data->hexes[i].v[7].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.data->alphas[i] << 24) | rgb;
            idx++;
            count++;
        }
        sceGuDrawArrayN(2, 0x19C, 7, count, 0, v);
    }
    EffectCamera_GetProjection(&m3);
    sceGuSetMatrix(0, &m3);
    sceGuSetMatrix(1, EffectCamera_GetView(&m4));
    EffectScreen_DrawNoise(g_ScreenBreak.f11);
    sceGuSetAllStatus(st);
}
