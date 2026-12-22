#ifdef __cplusplus
extern "C" {
#endif
typedef struct V3 { float x, y, z; } V3;
typedef struct __attribute__((aligned(16))) V4 { float x, y, z, w; } V4;
typedef struct __attribute__((aligned(16))) M4 { float m[4][4]; } M4;
typedef struct Vtx { float u, v; int color; V3 pos; } Vtx;
typedef struct Quad { Vtx v[4]; } Quad;
typedef struct Work { char p0[0x4EC0]; Quad quad[126]; M4 mat[126]; V3 pos[126]; V3 dir[126]; V3 rot[126]; V3 spin[126]; V3 scale[126]; unsigned char alpha[4][126]; unsigned char wait[126]; } Work;
typedef struct Shatter { Work *w; int f4, f8; unsigned char fC, fD, fE, fF, f10, f11; } Shatter;
typedef struct Corner { V3 v[4]; } Corner;
extern Shatter D_08B6C970;
extern Corner D_08A2B400;
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Vec3Add(V3 *, const V3 *, const V3 *);
void Vfpu_Vec3Sub(V3 *, const V3 *, const V3 *);
void Vfpu_Vec3Normalize(V3 *, const V3 *);
void Vfpu_Vec3Scale(V3 *, const V3 *, float);
void func_0899879C(V3 *, const V3 *);
float func_08946C70(void);
void Vfpu_Mat4Identity(M4 *);
void func_089989F8(V4 *, float, float, float, float);
void func_08998CAC(M4 *, M4 *, V4 *);
int func_08946A84(void);
static inline float ScreenU(float x) { float r = 1.0f / 480.0f; r *= x; return r; }
static inline float ScreenV(float x) { float r = 1.0f / 272.0f; r *= x; return r; }
#define NEXT_A D_08B6C970.w->wait[n] = func_08946A84() & 7; pos.x += 48.0f; n++;
#define NEXT_B D_08B6C970.w->wait[n++] = func_08946A84() & 7; pos.x += 48.0f;
#define INIT_QUAD(X) { \
    Vfpu_Vec3Add(&D_08B6C970.w->quad[n].v[0].pos, &pos, &c.v[0]); \
    Vfpu_Vec3Add(&D_08B6C970.w->quad[n].v[1].pos, &pos, &c.v[1]); \
    Vfpu_Vec3Add(&D_08B6C970.w->quad[n].v[2].pos, &pos, &c.v[2]); \
    Vfpu_Vec3Add(&D_08B6C970.w->quad[n].v[3].pos, &pos, &c.v[3]); \
    D_08B6C970.w->quad[n].v[0].u = ScreenU(D_08B6C970.w->quad[n].v[0].pos.x); \
    D_08B6C970.w->quad[n].v[0].v = ScreenV(D_08B6C970.w->quad[n].v[0].pos.y); \
    D_08B6C970.w->quad[n].v[1].u = ScreenU(D_08B6C970.w->quad[n].v[1].pos.x); \
    D_08B6C970.w->quad[n].v[1].v = ScreenV(D_08B6C970.w->quad[n].v[1].pos.y); \
    D_08B6C970.w->quad[n].v[2].u = ScreenU(D_08B6C970.w->quad[n].v[2].pos.x); \
    D_08B6C970.w->quad[n].v[2].v = ScreenV(D_08B6C970.w->quad[n].v[2].pos.y); \
    D_08B6C970.w->quad[n].v[3].u = ScreenU(D_08B6C970.w->quad[n].v[3].pos.x); \
    D_08B6C970.w->quad[n].v[3].v = ScreenV(D_08B6C970.w->quad[n].v[3].pos.y); \
    D_08B6C970.w->quad[n].v[0].color = D_08B6C970.w->quad[n].v[1].color = D_08B6C970.w->quad[n].v[2].color = D_08B6C970.w->quad[n].v[3].color = -1; \
    D_08B6C970.w->alpha[0][n] = D_08B6C970.w->alpha[1][n] = D_08B6C970.w->alpha[2][n] = D_08B6C970.w->alpha[3][n] = 255; \
    func_0899879C(&D_08B6C970.w->pos[n], &pos); \
    Vfpu_Vec3Sub(&D_08B6C970.w->dir[n], &D_08B6C970.w->pos[n], &center); \
    Vfpu_Vec3Normalize(&D_08B6C970.w->dir[n], &D_08B6C970.w->dir[n]); \
    Vfpu_Vec3Scale(&D_08B6C970.w->dir[n], &D_08B6C970.w->dir[n], 5.0f); \
    D_08B6C970.w->rot[n].x = 0.0f; \
    D_08B6C970.w->rot[n].y = 0.0f; \
    D_08B6C970.w->rot[n].z = 0.0f; \
    D_08B6C970.w->spin[n].x = func_08946C70() * 0.15f * 2.0f; \
    D_08B6C970.w->spin[n].y = func_08946C70() * 0.15f * 2.0f; \
    D_08B6C970.w->spin[n].z = func_08946C70() * 0.15f * 2.0f; \
    D_08B6C970.w->scale[n].x = 1.0f; \
    D_08B6C970.w->scale[n].y = 1.0f; \
    D_08B6C970.w->scale[n].z = 1.0f; \
    Vfpu_Mat4Identity(&D_08B6C970.w->mat[n]); \
    func_089989F8(&t, pos.x, pos.y, pos.z, 0.0f); \
    func_08998CAC(&D_08B6C970.w->mat[n], &D_08B6C970.w->mat[n], &t); \
    X \
}
void func_089506D0(void)
{
    Corner c;
    V3 pos, center;
    V4 t;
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
    D_08B6C970.fD = 0;
    D_08B6C970.fC = 30;
    D_08B6C970.f11 = 255;
}
#ifdef __cplusplus
}
#endif
