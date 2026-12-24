#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct Pool {
    char pad[0x9D80];
    Vec3 pos[126];
    Vec3 vel[126];
    Vec3 spin[126];
    Vec3 rate[126];
    char padB520[0xBB08 - 0xB520];
    unsigned char life[126];
    unsigned char r[126];
    unsigned char g[126];
    unsigned char b[126];
    unsigned char a[126];
} Pool;
typedef struct Fx { Pool *pool; signed char flags; char pad5[7]; unsigned char duration; unsigned char holdFrames; unsigned char frame; char kind; unsigned char totalFrames; unsigned char noiseAlpha; } Fx;
extern Fx g_ScreenBreak;
int Random_Next(void);
void ScreenBreak_UpdateQuads(void)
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
    for (i = 0; i < 126; i++) {
        if (g_ScreenBreak.pool->a[i] < g_ScreenBreak.totalFrames / 2) {
            g_ScreenBreak.pool->r[i] -= 0x20;
            g_ScreenBreak.pool->g[i] -= 0x20;
            g_ScreenBreak.pool->b[i] -= 0x20;
        }
        if (g_ScreenBreak.holdFrames < g_ScreenBreak.frame) {
            v = g_ScreenBreak.pool->life[i] - g_ScreenBreak.pool->life[i] / (g_ScreenBreak.duration - g_ScreenBreak.frame);
            if (v < 0)
                v = 0;
            g_ScreenBreak.pool->life[i] = v;
            Vfpu_Vec3Add(&g_ScreenBreak.pool->spin[i], &g_ScreenBreak.pool->spin[i], &g_ScreenBreak.pool->rate[i]);
            Vfpu_Vec3Add(&g_ScreenBreak.pool->pos[i], &g_ScreenBreak.pool->pos[i], &g_ScreenBreak.pool->vel[i]);
        }
    }
}
