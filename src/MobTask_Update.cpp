#include "game/vec.h"
#include "game/mob_layout.h"
extern "C" { void *memcpy(void *, const void *, unsigned); void *memset(void *, int, unsigned); void Vfpu_Mat4Identity(Mat4A *); void Vfpu_Mat4Mul(Mat4A *, Mat4A *, Mat4A *); void func_08998CAC(Mat4A *, Mat4A *, Vec4A *); void sceVfpuMatrix4RotX(Mat4A *, Mat4A *, float); void sceVfpuMatrix4RotY(Mat4A *, Mat4A *, float); void sceVfpuMatrix4RotZ(Mat4A *, Mat4A *, float); }
struct Row { float a; int b, c, d, e; unsigned f14; };
struct It { unsigned flags; int f4; char p8[12]; int f14; char p18[8]; int f20; int f24, f28, f2C, f30; float f34, f38; char p3c[24]; float f54, f58; char p5c[24]; float f74, f78; char p7c[24]; float f94, f98; char p9c[8]; unsigned fA4; char pA8[8]; float fB0, fB4; char pB8[8]; unsigned fC0; char pC4[8]; float fCC, fD0; char pD4[8]; unsigned fDC; char pE0[8]; float fE8; char pEC[12]; unsigned fF8; char pFC[24]; unsigned f114; char p118[24]; unsigned f130; char p134[8]; Row rows[3]; int f184; char p188[24]; Mat4A mat; };
struct Kf { int f0; float f4, f8, fC, f10, f14, f18, f1C; int f20, f24, f28, f2C, f30; };

struct Cam { float scale; char p4[0xC]; Vec2A pos; };
struct Own { unsigned flags; int f4; char p8[20]; MobLayout *f1C; int f20; char *f24; char p28[16]; float f38; char p3c[28]; float f58; char p5c[28]; float f78; char p7c[292]; Mat4A mat; };
extern "C" { extern Cam *g_LayoutCamera; extern Mat4A g_LayoutCameraMatrix; void Mob_Update(void *); void RenderTask_BuildMatrix(MobLayout *, int, It *, Mat4A *); }
inline Vec2A Sub2(const Vec2A &a, const Cam *b) { Vec2A r; r.x = a.x - b->pos.x; r.y = a.y - b->pos.y; return r; }
extern "C" int MobTask_Update(MobLayout *l, Own *o)
{
    MobLayout *s = o->f1C;
    if (o->f4 == -1) return 1;
    Mat4A a, b;
    Kf *kf = ((Kf *)s->f50);
    char *mob = o->f24;
    Mat4A *mat = &o->mat;
    if (mob) {
        memcpy(&b, mat, 0x40);
        if (o->flags & 0x20) {
            Vec2A p;
            p.x = b.m[12];
            p.y = b.m[13];
            p = Sub2(p, g_LayoutCamera);
            b.m[12] = p.x;
            b.m[13] = p.y;
            if (g_LayoutCamera->scale != 1.0f) Vfpu_Mat4Mul(&b, &g_LayoutCameraMatrix, &b);
        }
        Mob_Update(mob);
        memcpy(&a, mob + 0x40, 0x40);
        Vfpu_Mat4Mul(&a, &b, &a);
    } else {
        memcpy(&a, mat, 0x40);
    }
    for (int i = 0; i < s->count; i++) {
        It *it = &((It *)s->parts)[i];
        if (!(it->flags & 1)) continue;
        Mat4A *pm;
        if (it->f30 != -1) {
            It *par = &((It *)l->parts)[it->f30];
            pm = &par->mat;
            if (it->flags & 0x400) it->f4 = par->f4;
            if (kf) kf[i].f30 |= 0x10000;
        } else {
            pm = 0;
        }
        RenderTask_BuildMatrix(s, i, it, pm);
        if (o->flags & 0x800) {
            Mat4A c;
            memcpy(&c, mat, 0x40);
            memcpy(&a, &it->mat, 0x40);
            Vfpu_Mat4Mul(&a, &c, &a);
            memcpy(&it->mat, &a, 0x40);
        }
        if (it->f30 != -1) {
            ((It *)l->parts)[it->f30].f38 = a.m[12];
            ((It *)l->parts)[it->f30].f58 = a.m[13];
            ((It *)l->parts)[it->f30].f78 = a.m[14];
        }
    }
    o->f38 = a.m[12];
    o->f58 = a.m[13];
    o->f78 = a.m[14];
    return 1;
}