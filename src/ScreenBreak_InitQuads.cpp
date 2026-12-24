#include "game/vec.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Vtx { float u, v; int color; Vec3 pos; } Vtx;
typedef struct Quad { Vtx v[4]; } Quad;
typedef struct Work { char p0[0x4EC0]; Quad quad[126]; Mat44A mat[126]; Vec3 pos[126]; Vec3 dir[126]; Vec3 rot[126]; Vec3 spin[126]; Vec3 scale[126]; unsigned char alpha[4][126]; unsigned char wait[126]; } Work;
typedef struct Shatter { Work *w; int flags, texture; unsigned char duration, holdFrames, frame, kind, totalFrames, noiseAlpha; } Shatter;
typedef struct Corner { Vec3 v[4]; } Corner;
extern Shatter g_ScreenBreak;
extern Corner D_08A2B400;
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Vec3Add(Vec3 *, const Vec3 *, const Vec3 *);
void Vfpu_Vec3Sub(Vec3 *, const Vec3 *, const Vec3 *);
void Vfpu_Vec3Normalize(Vec3 *, const Vec3 *);
void Vfpu_Vec3Scale(Vec3 *, const Vec3 *, float);
void func_0899879C(Vec3 *, const Vec3 *);
float Random_FloatSigned(void);
void Vfpu_Mat4Identity(Mat44A *);
void func_089989F8(Vec4A *, float, float, float, float);
void func_08998CAC(Mat44A *, Mat44A *, Vec4A *);
int Random_Next(void);
static inline float ScreenU(float x) { float r = 1.0f / 480.0f; r *= x; return r; }
static inline float ScreenV(float x) { float r = 1.0f / 272.0f; r *= x; return r; }
#define NEXT_A g_ScreenBreak.w->wait[n] = Random_Next() & 7; pos.x += 48.0f; n++;
#define NEXT_B g_ScreenBreak.w->wait[n++] = Random_Next() & 7; pos.x += 48.0f;
#define INIT_QUAD(X) { \
    Vfpu_Vec3Add(&g_ScreenBreak.w->quad[n].v[0].pos, &pos, &c.v[0]); \
    Vfpu_Vec3Add(&g_ScreenBreak.w->quad[n].v[1].pos, &pos, &c.v[1]); \
    Vfpu_Vec3Add(&g_ScreenBreak.w->quad[n].v[2].pos, &pos, &c.v[2]); \
    Vfpu_Vec3Add(&g_ScreenBreak.w->quad[n].v[3].pos, &pos, &c.v[3]); \
    g_ScreenBreak.w->quad[n].v[0].u = ScreenU(g_ScreenBreak.w->quad[n].v[0].pos.x); \
    g_ScreenBreak.w->quad[n].v[0].v = ScreenV(g_ScreenBreak.w->quad[n].v[0].pos.y); \
    g_ScreenBreak.w->quad[n].v[1].u = ScreenU(g_ScreenBreak.w->quad[n].v[1].pos.x); \
    g_ScreenBreak.w->quad[n].v[1].v = ScreenV(g_ScreenBreak.w->quad[n].v[1].pos.y); \
    g_ScreenBreak.w->quad[n].v[2].u = ScreenU(g_ScreenBreak.w->quad[n].v[2].pos.x); \
    g_ScreenBreak.w->quad[n].v[2].v = ScreenV(g_ScreenBreak.w->quad[n].v[2].pos.y); \
    g_ScreenBreak.w->quad[n].v[3].u = ScreenU(g_ScreenBreak.w->quad[n].v[3].pos.x); \
    g_ScreenBreak.w->quad[n].v[3].v = ScreenV(g_ScreenBreak.w->quad[n].v[3].pos.y); \
    g_ScreenBreak.w->quad[n].v[0].color = g_ScreenBreak.w->quad[n].v[1].color = g_ScreenBreak.w->quad[n].v[2].color = g_ScreenBreak.w->quad[n].v[3].color = -1; \
    g_ScreenBreak.w->alpha[0][n] = g_ScreenBreak.w->alpha[1][n] = g_ScreenBreak.w->alpha[2][n] = g_ScreenBreak.w->alpha[3][n] = 255; \
    func_0899879C(&g_ScreenBreak.w->pos[n], &pos); \
    Vfpu_Vec3Sub(&g_ScreenBreak.w->dir[n], &g_ScreenBreak.w->pos[n], &center); \
    Vfpu_Vec3Normalize(&g_ScreenBreak.w->dir[n], &g_ScreenBreak.w->dir[n]); \
    Vfpu_Vec3Scale(&g_ScreenBreak.w->dir[n], &g_ScreenBreak.w->dir[n], 5.0f); \
    g_ScreenBreak.w->rot[n].x = 0.0f; \
    g_ScreenBreak.w->rot[n].y = 0.0f; \
    g_ScreenBreak.w->rot[n].z = 0.0f; \
    g_ScreenBreak.w->spin[n].x = Random_FloatSigned() * 0.15f * 2.0f; \
    g_ScreenBreak.w->spin[n].y = Random_FloatSigned() * 0.15f * 2.0f; \
    g_ScreenBreak.w->spin[n].z = Random_FloatSigned() * 0.15f * 2.0f; \
    g_ScreenBreak.w->scale[n].x = 1.0f; \
    g_ScreenBreak.w->scale[n].y = 1.0f; \
    g_ScreenBreak.w->scale[n].z = 1.0f; \
    Vfpu_Mat4Identity(&g_ScreenBreak.w->mat[n]); \
    func_089989F8(&t, pos.x, pos.y, pos.z, 0.0f); \
    func_08998CAC(&g_ScreenBreak.w->mat[n], &g_ScreenBreak.w->mat[n], &t); \
    X \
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
        for (col = 0; col < 10; col++) INIT_QUAD(NEXT_A)
        pos.y += 24.0f;
        pos.x = 0.0f;
        for (col = 0; col < 11; col++) INIT_QUAD(NEXT_B)
        pos.y += 24.0f;
    }
    g_ScreenBreak.holdFrames = 0;
    g_ScreenBreak.duration = 30;
    g_ScreenBreak.noiseAlpha = 255;
}
#ifdef __cplusplus
}
#endif
