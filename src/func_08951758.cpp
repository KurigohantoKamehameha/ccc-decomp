#ifdef __cplusplus
extern "C" {
#endif
typedef struct V3 { float x, y, z; } V3;
typedef struct __attribute__((aligned(16))) V4 { float x, y, z, w; } V4;
typedef struct __attribute__((aligned(16))) M4 { float m[4][4]; } M4;
typedef struct Vtx { float u, v; int color; V3 pos; } Vtx;
typedef struct Hex { Vtx v[8]; } Hex;
typedef struct Work { Hex hex[126]; M4 m0[126]; M4 mat[126]; V3 pos[126]; V3 dir[126]; V3 rot[126]; V3 spin[126]; V3 scale[126]; unsigned char alpha[4][126]; unsigned char wait[126]; } Work;
typedef struct Shatter { Work *w; int f4, f8; unsigned char fC, fD, fE, fF, f10, f11; } Shatter;
typedef struct Corner { V3 v[6]; } Corner;
extern Shatter D_08B6C970;
extern Corner D_08A2B460;
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Vec3Add(V3 *, const V3 *, const V3 *);
void Vfpu_Vec3Sub(V3 *, const V3 *, const V3 *);
void func_0899879C(V3 *, const V3 *);
float func_08946C30(void);
float func_08946C70(void);
void Vfpu_Mat4Identity(M4 *);
void func_089989F8(V4 *, float, float, float, float);
void func_08998CAC(M4 *, M4 *, V4 *);
int func_08946A84(void);
static inline unsigned char Mod(unsigned int a, unsigned char m) { return a & m; }
#define Rand7() Mod(func_08946A84(), 7)
#define PUTD(l, v) { bool neg = func_08946C30() < 0.5f; l = (v) < 0.0f ? -spd : spd; }
#define SET_UV(i) \
    D_08B6C970.w->hex[n].v[i].u = scaleU * D_08B6C970.w->hex[n].v[i].pos.x; \
    D_08B6C970.w->hex[n].v[i].v = scaleV * D_08B6C970.w->hex[n].v[i].pos.y;
#define NEXT_A pos.x += 48.0f; n++;
#define NEXT_B pos.x += 48.0f; n++;
#define INIT_HEX(X) { \
    V3 d; unsigned char r; \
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
    D_08B6C970.w->spin[n].x = func_08946C70() * 0.15f * spd; \
    D_08B6C970.w->spin[n].y = func_08946C70() * 0.15f * spd; \
    D_08B6C970.w->spin[n].z = func_08946C70() * 0.15f * spd; \
    D_08B6C970.w->scale[n].x = 1.0f; \
    D_08B6C970.w->scale[n].y = 1.0f; \
    D_08B6C970.w->scale[n].z = 1.0f; \
    Vfpu_Mat4Identity(&D_08B6C970.w->mat[n]); \
    func_089989F8(&t, pos.x, pos.y, pos.z, 0.0f); \
    func_08998CAC(&D_08B6C970.w->mat[n], &D_08B6C970.w->mat[n], &t); \
    X \
}
void func_08951758(void)
{
    float spd = 2.0f;
    int count[8] = {0};
    Corner c;
    V3 pos, center;
    V4 t;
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
