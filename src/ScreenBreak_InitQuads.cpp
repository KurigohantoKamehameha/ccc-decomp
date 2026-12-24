#include "game/screen_break.h"
#include "game/vec.h"

extern ScreenBreak g_ScreenBreak;
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Corner {
    Vec3 v[4];
} Corner;

extern Corner D_08A2B400;
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Vec3Add(Vec3 *, const Vec3 *, const Vec3 *);
void Vfpu_Vec3Sub(Vec3 *, const Vec3 *, const Vec3 *);
void Vfpu_Vec3Normalize(Vec3 *, const Vec3 *);
void Vfpu_Vec3Scale(Vec3 *, const Vec3 *, float);
void Vfpu_Vec3Copy(Vec3 *, const Vec3 *);
float Random_FloatSigned(void);
void Vfpu_Mat4Identity(Mat44A *);
void Vfpu_Vec4Set(Vec4A *, float, float, float, float);
void Vfpu_Mat4Translate(Mat44A *, Mat44A *, Vec4A *);
int Random_Next(void);

static inline float ScreenU(float x)
{
    float r = 1.0f / 480.0f;
    r *= x;
    return r;
}

static inline float ScreenV(float x)
{
    float r = 1.0f / 272.0f;
    r *= x;
    return r;
}

#define NEXT_A                                                                                                         \
    g_ScreenBreak.work->delay[n] = Random_Next() & 7;                                                                  \
    pos.x += 48.0f;                                                                                                    \
    n++;
#define NEXT_B                                                                                                         \
    g_ScreenBreak.work->delay[n++] = Random_Next() & 7;                                                                \
    pos.x += 48.0f;
#define INIT_QUAD(X)                                                                                                   \
    {                                                                                                                  \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->quads[n].v[0].x, &pos, &c.v[0]);                                     \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->quads[n].v[1].x, &pos, &c.v[1]);                                     \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->quads[n].v[2].x, &pos, &c.v[2]);                                     \
        Vfpu_Vec3Add((Vec3 *)&g_ScreenBreak.work->quads[n].v[3].x, &pos, &c.v[3]);                                     \
        g_ScreenBreak.work->quads[n].v[0].u = ScreenU(g_ScreenBreak.work->quads[n].v[0].x);                            \
        g_ScreenBreak.work->quads[n].v[0].v = ScreenV(g_ScreenBreak.work->quads[n].v[0].y);                            \
        g_ScreenBreak.work->quads[n].v[1].u = ScreenU(g_ScreenBreak.work->quads[n].v[1].x);                            \
        g_ScreenBreak.work->quads[n].v[1].v = ScreenV(g_ScreenBreak.work->quads[n].v[1].y);                            \
        g_ScreenBreak.work->quads[n].v[2].u = ScreenU(g_ScreenBreak.work->quads[n].v[2].x);                            \
        g_ScreenBreak.work->quads[n].v[2].v = ScreenV(g_ScreenBreak.work->quads[n].v[2].y);                            \
        g_ScreenBreak.work->quads[n].v[3].u = ScreenU(g_ScreenBreak.work->quads[n].v[3].x);                            \
        g_ScreenBreak.work->quads[n].v[3].v = ScreenV(g_ScreenBreak.work->quads[n].v[3].y);                            \
        g_ScreenBreak.work->quads[n].v[0].color = g_ScreenBreak.work->quads[n].v[1].color =                            \
            g_ScreenBreak.work->quads[n].v[2].color = g_ScreenBreak.work->quads[n].v[3].color = -1;                    \
        g_ScreenBreak.work->alpha[n] = g_ScreenBreak.work->red[n] = g_ScreenBreak.work->green[n] =                     \
            g_ScreenBreak.work->blue[n] = 255;                                                                         \
        Vfpu_Vec3Copy(&g_ScreenBreak.work->position[n], &pos);                                                         \
        Vfpu_Vec3Sub(&g_ScreenBreak.work->velocity[n], &g_ScreenBreak.work->position[n], &center);                     \
        Vfpu_Vec3Normalize(&g_ScreenBreak.work->velocity[n], &g_ScreenBreak.work->velocity[n]);                        \
        Vfpu_Vec3Scale(&g_ScreenBreak.work->velocity[n], &g_ScreenBreak.work->velocity[n], 5.0f);                      \
        g_ScreenBreak.work->rotation[n].x = 0.0f;                                                                      \
        g_ScreenBreak.work->rotation[n].y = 0.0f;                                                                      \
        g_ScreenBreak.work->rotation[n].z = 0.0f;                                                                      \
        g_ScreenBreak.work->spin[n].x = Random_FloatSigned() * 0.15f * 2.0f;                                           \
        g_ScreenBreak.work->spin[n].y = Random_FloatSigned() * 0.15f * 2.0f;                                           \
        g_ScreenBreak.work->spin[n].z = Random_FloatSigned() * 0.15f * 2.0f;                                           \
        g_ScreenBreak.work->scale[n].x = 1.0f;                                                                         \
        g_ScreenBreak.work->scale[n].y = 1.0f;                                                                         \
        g_ScreenBreak.work->scale[n].z = 1.0f;                                                                         \
        Vfpu_Mat4Identity(&g_ScreenBreak.work->matrices[n]);                                                           \
        Vfpu_Vec4Set(&t, pos.x, pos.y, pos.z, 0.0f);                                                                   \
        Vfpu_Mat4Translate(&g_ScreenBreak.work->matrices[n], &g_ScreenBreak.work->matrices[n], &t);                    \
        X                                                                                                              \
    }

void ScreenBreak_InitQuads(void)
{
    Corner c;
    Vec3 pos, center;
    Vec4A t;
    int row, col, n;
    memcpy(&c, &D_08A2B400, sizeof(c));
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    center.x = 240.0f;
    center.y = 136.0f;
    center.z = 0.0f;
    n = 0;
    for (row = 0; row < 6; row++) {
        pos.x = 24.0f;
        for (col = 0; col < 10; col++)
            INIT_QUAD(NEXT_A)
        pos.y += 24.0f;
        pos.x = 0.0f;
        for (col = 0; col < 11; col++)
            INIT_QUAD(NEXT_B)
        pos.y += 24.0f;
    }
    g_ScreenBreak.holdFrames = 0;
    g_ScreenBreak.duration = 30;
    g_ScreenBreak.noiseAlpha = 255;
}
#ifdef __cplusplus
}
#endif
