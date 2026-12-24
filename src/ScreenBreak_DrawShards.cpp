#include "game/screen_break.h"
#include "game/vec.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_screen_funcs.h"
#include "game/psp_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/screen_break_globals.h"

extern "C" {
void sceKernelDcacheWritebackRange(void *, int);

void ScreenBreak_DrawShards(int arg0)
{
    unsigned int rgb = 0x00FFFF00;
    int st;
    struct Mat44A m0, m1, m2;
    struct Vec3WA at, eye, up;
    struct Mat44A m3, m4;
    if (!(g_ScreenBreak.flags & 1) || !(g_ScreenBreak.flags & 2) || !g_ScreenBreak.work)
        return;
    st = (int)sceGuGetAllStatus();
    sceGuSetAllStatus(0);
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 0.0f;
    at.w = 0;
    eye.x = 0.0f;
    eye.y = 0.0f;
    eye.z = 50.0f;
    eye.w = 0;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    up.w = 0;
    Vfpu_Mat4Identity(&m0);
    sceGuSetMatrix(3, &m0);
    Vfpu_Mat4Identity(&m0);
    sceVfpuOrthoMatrix(&m0, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(0, &m0);
    Vfpu_Mat4Identity(&m1);
    Vfpu_Mat4LookAt(&m1, &eye, &at, &up);
    sceGuSetMatrix(1, &m1);
    Vfpu_Mat4Identity(&m2);
    sceGuSetMatrix(2, &m2);
    sceGuEnable(4);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(0, 0);
    sceGuTexFunc(0, 0);
    sceGuTexFilter(1, 1);
    sceGuTexMode(1, 0, 0, 0);
    sceGuTexImage(0, 0x100, 0x80, 0x100, g_ScreenBreak.texture);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuEnable(9);
    sceKernelDcacheWritebackRange(g_ScreenBreak.work->shards, 0x4EC0);
    sceGuDrawArrayN(5, 0x19F, 8, 0x69, 0, g_ScreenBreak.work->shards);
    sceGuDisable(9);
    sceGuSetStatus(0x15, 1);
    sceGuBlendFunc(0, 6, 0xA, 0, -1);
    if (!(g_ScreenBreak.flags & 8)) {
        struct ColorVertex *v = (struct ColorVertex *)sceGuGetMemory(0x2DF0);
        int count = 0;
        int i;
        int idx = 0;
        for (i = 0; i < 0x69; i++) {
            v[idx].x = g_ScreenBreak.work->shards[i].v[1].x;
            v[idx].y = g_ScreenBreak.work->shards[i].v[1].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            idx++;
            v[idx].x = g_ScreenBreak.work->shards[i].v[2].x;
            v[idx].y = g_ScreenBreak.work->shards[i].v[2].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            idx++;
            v[idx].x = g_ScreenBreak.work->shards[i].v[3].x;
            v[idx].y = g_ScreenBreak.work->shards[i].v[3].y;
            v[idx].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            v[idx].z = 0.0f;
            idx++;
            v[idx].x = g_ScreenBreak.work->shards[i].v[4].x;
            v[idx].y = g_ScreenBreak.work->shards[i].v[4].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            idx++;
            v[idx].x = g_ScreenBreak.work->shards[i].v[5].x;
            v[idx].y = g_ScreenBreak.work->shards[i].v[5].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            idx++;
            v[idx].x = g_ScreenBreak.work->shards[i].v[6].x;
            v[idx].y = g_ScreenBreak.work->shards[i].v[6].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            idx++;
            v[idx].x = g_ScreenBreak.work->shards[i].v[7].x;
            v[idx].y = g_ScreenBreak.work->shards[i].v[7].y;
            v[idx].z = 0.0f;
            v[idx].color = ((unsigned int)g_ScreenBreak.work->alpha[i] << 24) | rgb;
            idx++;
            count++;
        }
        sceGuDrawArrayN(2, 0x19C, 7, count, 0, v);
    }
    EffectCamera_GetProjection((Mat4 *)&m3);
    sceGuSetMatrix(0, &m3);
    sceGuSetMatrix(1, EffectCamera_GetView(&m4));
    EffectScreen_DrawNoise(g_ScreenBreak.noiseAlpha);
    sceGuSetAllStatus((void *)st);
}
}
