#include "game/vec.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Vtx { float u, v; int color; Vec3 pos; } Vtx;
typedef struct Hex { Vtx v[8]; } Hex;
typedef struct Work { Hex hex[126]; Mat44A m0[126]; Mat44A mat[126]; Vec3 pos[126]; Vec3 dir[126]; Vec3 rot[126]; Vec3 spin[126]; Vec3 scale[126]; unsigned char alpha[4][126]; unsigned char wait[126]; } Work;
typedef struct Shatter { Work *w; int f4, f8; unsigned char fC, fD, fE, fF, f10, f11; } Shatter;
typedef struct Corner { Vec3 v[6]; } Corner;
extern Shatter D_08B6C970;
extern Corner D_08A2B460;
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Vec3Add(Vec3 *, const Vec3 *, const Vec3 *);
void Vfpu_Vec3Sub(Vec3 *, const Vec3 *, const Vec3 *);
void func_0899879C(Vec3 *, const Vec3 *);
float Random_Float01(void);
float Random_FloatSigned(void);
void Vfpu_Mat4Identity(Mat44A *);
void func_089989F8(Vec4A *, float, float, float, float);
void func_08998CAC(Mat44A *, Mat44A *, Vec4A *);
int Random_Next(void);
static inline unsigned char Mod(unsigned int a, unsigned char m) { return a & m; }
#define Rand7() Mod(Random_Next(), 7)
#define PUTD(l, v) { bool neg = Random_Float01() < 0.5f; l = (v) < 0.0f ? -spd : spd; }
#define SET_UV(i) \
    D_08B6C970.w->hex[n].v[i].u = scaleU * D_08B6C970.w->hex[n].v[i].pos.x; \
    D_08B6C970.w->hex[n].v[i].v = scaleV * D_08B6C970.w->hex[n].v[i].pos.y;
#define NEXT_A pos.x += 48.0f; n++;
#define NEXT_B pos.x += 48.0f; n++;
#define INIT_HEX(X) { \
    Vec3 d; unsigned char r; \
    func_0899879C(&D_08B6C970.w->hex[n].v[0].pos, &pos); \
    Vfpu_Vec3Add(&D_08B6C970.w->hex[n].v[1].pos, &pos, &c.v[0]); \
    Vfpu_Vec3Add(&D_08B6C970.w->hex[n].v[2].pos, &pos, &c.v[1]); \
    Vfpu_Vec3Add(&D_08B6C970.w->hex[n].v[3].pos, &pos, &c.v[2]); \
    Vfpu_Vec3Add(&D_08B6C970.w->hex[n].v[4].pos, &pos, &c.v[3]); \
    Vfpu_Vec3Add(&D_08B6C970.w->hex[n].v[5].pos, &pos, &c.v[4]); \
    Vfpu_Vec3Add(&D_08B6C970.w->hex[n].v[6].pos, &pos, &c.v[5]); \
    Vfpu_Vec3Add(&D_08B6C970.w->hex[n].v[7].pos, &pos, &c.v[0]); \
    SET_UV(0) SET_UV(1) SET_UV(2) SET_UV(3) SET_UV(4) SET_UV(5) SET_UV(6) SET_UV(7) \
    D_08B6C970.w->hex[n].v[0].color = D_08B6C970.w->hex[n].v[1].color = D_08B6C970.w->hex[n].v[2].color = D_08B6C970.w->hex[n].v[3].color = D_08B6C970.w->hex[n].v[4].color = D_08B6C970.w->hex[n].v[5].color = D_08B6C970.w->hex[n].v[6].color = D_08B6C970.w->hex[n].v[7].color = -1; \
    D_08B6C970.w->alpha[0][n] = D_08B6C970.w->alpha[1][n] = D_08B6C970.w->alpha[2][n] = D_08B6C970.w->alpha[3][n] = 255; \
    do { r = Rand7(); } while (count[r] >= 15); \
    D_08B6C970.w->wait[n] = r; \
    count[r]++; \
    Vfpu_Vec3Sub(&d, &D_08B6C970.w->hex[n].v[0].pos, &center); \
    if (D_08B6C970.w->wait[n] & 1) { \
        PUTD(D_08B6C970.w->dir[n].x, d.x) \
        D_08B6C970.w->dir[n].y = 0.0f; \
        D_08B6C970.w->dir[n].z = 0.0f; \
    } else { \
        PUTD(D_08B6C970.w->dir[n].y, d.y) \
        D_08B6C970.w->dir[n].x = 0.0f; \
        D_08B6C970.w->dir[n].z = 0.0f; \
    } \
    D_08B6C970.w->rot[n].x = 0.0f; \
    D_08B6C970.w->rot[n].y = 0.0f; \
    D_08B6C970.w->rot[n].z = 0.0f; \
    D_08B6C970.w->spin[n].x = Random_FloatSigned() * 0.15f * spd; \
    D_08B6C970.w->spin[n].y = Random_FloatSigned() * 0.15f * spd; \
    D_08B6C970.w->spin[n].z = Random_FloatSigned() * 0.15f * spd; \
    D_08B6C970.w->scale[n].x = 1.0f; \
    D_08B6C970.w->scale[n].y = 1.0f; \
    D_08B6C970.w->scale[n].z = 1.0f; \
    Vfpu_Mat4Identity(&D_08B6C970.w->mat[n]); \
    func_089989F8(&t, pos.x, pos.y, pos.z, 0.0f); \
    func_08998CAC(&D_08B6C970.w->mat[n], &D_08B6C970.w->mat[n], &t); \
    X \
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
    pos.x = 0.0f; pos.z = 0.0f; center.x = 240.0f; center.z = 0.0f; center.y = 136.0f; n = 0; scaleU = 1.0f / 480.0f; scaleV = 1.0f / 272.0f; pos.y = -8.0f;
    for (row = 0; row < 5; row++) {
        pos.x = 0.0f;
        for (i = 0; i < 10; i++) INIT_HEX(NEXT_A)
        pos.x = 24.0f;
        pos.y += 32.0f;
        for (j = 0; j < 11; j++) INIT_HEX(NEXT_B)
        pos.y += 32.0f;
    }
    D_08B6C970.fD = 0;
    D_08B6C970.fC = 30;
    D_08B6C970.f11 = 255;
}
#ifdef __cplusplus
}
#endif
