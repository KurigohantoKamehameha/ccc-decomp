#include "game/screen_break.h"
#include "game/vec.h"

extern ScreenBreak g_ScreenBreak;
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Corner {
    Vec3 v[6];
} Corner;

extern Corner D_08A2B460;
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Vec3Add(Vec3 *, const Vec3 *, const Vec3 *);
void Vfpu_Vec3Sub(Vec3 *, const Vec3 *, const Vec3 *);
void Vfpu_Vec3Copy(Vec3 *, const Vec3 *);
float Random_Float01(void);
float Random_FloatSigned(void);
void Vfpu_Mat4Identity(Mat44A *);
void Vfpu_Vec4Set(Vec4A *, float, float, float, float);
void Vfpu_Mat4Translate(Mat44A *, Mat44A *, Vec4A *);
int Random_Next(void);

static inline unsigned char Mod(unsigned int a, unsigned char m)
{
    return a & m;
}

#define Rand7() Mod(Random_Next(), 7)
#define PUTD(l, v)                                                                                                     \
    {                                                                                                                  \
        bool neg = Random_Float01() < 0.5f;                                                                            \
        l = (v) < 0.0f ? -spd : spd;                                                                                   \
    }
#define SET_UV(i)                                                                                                      \
    g_ScreenBreak.work->shards[n].v[i].u = scaleU * g_ScreenBreak.work->shards[n].v[i].x;                              \
    g_ScreenBreak.work->shards[n].v[i].v = scaleV * g_ScreenBreak.work->shards[n].v[i].y;
#define NEXT_A                                                                                                         \
    pos.x += 48.0f;                                                                                                    \
    n++;
#define NEXT_B                                                                                                         \
    pos.x += 48.0f;                                                                                                    \
    n++;
#define INIT_HEX(X)                                                                                                    \
    {                                                                                                                  \
        Vec3 d;                                                                                                        \
        unsigned char r;                                                                                               \
        Vfpu_Vec3Copy((Vec3 *)&g_ScreenBreak.work->shards[n].v[0].x, &pos);                                            \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[1].x, &pos, &c.v[0]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[2].x, &pos, &c.v[1]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[3].x, &pos, &c.v[2]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[4].x, &pos, &c.v[3]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[5].x, &pos, &c.v[4]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[6].x, &pos, &c.v[5]);                                    \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->shards[n].v[7].x, &pos, &c.v[0]);                                    \
        SET_UV(0)                                                                                                      \
        SET_UV(1) SET_UV(2) SET_UV(3) SET_UV(4) SET_UV(5) SET_UV(6) SET_UV(7) g_ScreenBreak.work->shards[n]            \
            .v[0]                                                                                                      \
            .color = g_ScreenBreak.work->shards[n].v[1].color = g_ScreenBreak.work->shards[n].v[2].color =             \
            g_ScreenBreak.work->shards[n].v[3].color = g_ScreenBreak.work->shards[n].v[4].color =                      \
                g_ScreenBreak.work->shards[n].v[5].color = g_ScreenBreak.work->shards[n].v[6].color =                  \
                    g_ScreenBreak.work->shards[n].v[7].color = -1;                                                     \
        g_ScreenBreak.work->alpha[n] = g_ScreenBreak.work->red[n] = g_ScreenBreak.work->green[n] =                     \
            g_ScreenBreak.work->blue[n] = 255;                                                                         \
        do {                                                                                                           \
            r = Rand7();                                                                                               \
        } while (count[r] >= 15);                                                                                      \
        g_ScreenBreak.work->delay[n] = r;                                                                              \
        count[r]++;                                                                                                    \
        Vfpu_Vec3Sub(&d, (Vec3 *)&g_ScreenBreak.work->shards[n].v[0].x, &center);                                      \
        if (g_ScreenBreak.work->delay[n] & 1) {                                                                        \
            PUTD(g_ScreenBreak.work->velocity[n].x, d.x)                                                               \
            g_ScreenBreak.work->velocity[n].y = 0.0f;                                                                  \
            g_ScreenBreak.work->velocity[n].z = 0.0f;                                                                  \
        } else {                                                                                                       \
            PUTD(g_ScreenBreak.work->velocity[n].y, d.y)                                                               \
            g_ScreenBreak.work->velocity[n].x = 0.0f;                                                                  \
            g_ScreenBreak.work->velocity[n].z = 0.0f;                                                                  \
        }                                                                                                              \
        g_ScreenBreak.work->rotation[n].x = 0.0f;                                                                      \
        g_ScreenBreak.work->rotation[n].y = 0.0f;                                                                      \
        g_ScreenBreak.work->rotation[n].z = 0.0f;                                                                      \
        g_ScreenBreak.work->spin[n].x = Random_FloatSigned() * 0.15f * spd;                                            \
        g_ScreenBreak.work->spin[n].y = Random_FloatSigned() * 0.15f * spd;                                            \
        g_ScreenBreak.work->spin[n].z = Random_FloatSigned() * 0.15f * spd;                                            \
        g_ScreenBreak.work->scale[n].x = 1.0f;                                                                         \
        g_ScreenBreak.work->scale[n].y = 1.0f;                                                                         \
        g_ScreenBreak.work->scale[n].z = 1.0f;                                                                         \
        Vfpu_Mat4Identity(&g_ScreenBreak.work->matrices[n]);                                                           \
        Vfpu_Vec4Set(&t, pos.x, pos.y, pos.z, 0.0f);                                                                   \
        Vfpu_Mat4Translate(&g_ScreenBreak.work->matrices[n], &g_ScreenBreak.work->matrices[n], &t);                    \
        X                                                                                                              \
    }

void ScreenBreak_InitShards(void)
{
    float spd = 2.0f;
    int count[8] = {0};
    Corner c;
    Vec3 pos, center;
    Vec4A t;
    float scaleU, scaleV;
    int row, i, n, j;
    memcpy(&c, &D_08A2B460, sizeof(c));
    pos.x = 0.0f;
    pos.z = 0.0f;
    center.x = 240.0f;
    center.z = 0.0f;
    center.y = 136.0f;
    n = 0;
    scaleU = 1.0f / 480.0f;
    scaleV = 1.0f / 272.0f;
    pos.y = -8.0f;
    for (row = 0; row < 5; row++) {
        pos.x = 0.0f;
        for (i = 0; i < 10; i++)
            INIT_HEX(NEXT_A)
        pos.x = 24.0f;
        pos.y += 32.0f;
        for (j = 0; j < 11; j++)
            INIT_HEX(NEXT_B)
        pos.y += 32.0f;
    }
    g_ScreenBreak.holdFrames = 0;
    g_ScreenBreak.duration = 30;
    g_ScreenBreak.noiseAlpha = 255;
}
#ifdef __cplusplus
}
#endif
