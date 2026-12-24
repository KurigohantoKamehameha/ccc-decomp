#include "game/screen_break.h"
#include "game/vec.h"
#include "game/random_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/screen_break_globals.h"

extern "C" {

void ScreenBreak_UpdateShards(void)
{
    int i;
    int n;
    int v;
    if (!(g_ScreenBreak.flags & 8)) {
        g_ScreenBreak.noiseAlpha = Random_Next() & 0xFF;
    } else {
        n = 20 - g_ScreenBreak.frame;
        if (n < 1)
            n = 1;
        v = g_ScreenBreak.noiseAlpha - g_ScreenBreak.noiseAlpha / n;
        if (v < 0)
            v = 0;
        g_ScreenBreak.noiseAlpha = v;
    }
    for (i = 0; i < 105; i++) {
        if (g_ScreenBreak.work->delay[i] < g_ScreenBreak.totalFrames / 2) {
            g_ScreenBreak.work->red[i] -= 0x10;
            if (g_ScreenBreak.work->red[i] < 0x20)
                g_ScreenBreak.work->red[i] = 0xFF;
            g_ScreenBreak.work->green[i] -= 0x10;
            if (g_ScreenBreak.work->green[i] < 0x20)
                g_ScreenBreak.work->green[i] = 0xFF;
            g_ScreenBreak.work->blue[i] -= 0x10;
            if (g_ScreenBreak.work->blue[i] < 0x20)
                g_ScreenBreak.work->blue[i] = 0xFF;
        }
        if (g_ScreenBreak.work->delay[i] < g_ScreenBreak.frame / 2 && g_ScreenBreak.holdFrames < g_ScreenBreak.frame) {
            v = g_ScreenBreak.work->alpha[i] -
                g_ScreenBreak.work->alpha[i] / (g_ScreenBreak.duration - g_ScreenBreak.frame);
            if (v < 0)
                v = 0;
            g_ScreenBreak.work->alpha[i] = v;
            Vfpu_Vec3Add(
                &g_ScreenBreak.work->velocity[i], &g_ScreenBreak.work->velocity[i], &g_ScreenBreak.work->velocity[i]);
            Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[i].v[0].x, (Vec3 *)&g_ScreenBreak.work->shards[i].v[0].x,
                &g_ScreenBreak.work->velocity[i]);
        }
    }
}
}
