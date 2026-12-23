#include "game/vec.h"

typedef struct M4 M4;
typedef struct O { char p0[4]; int k4, k8, kC, k10; char p14[0x38 - 0x14]; Vec3 last; char s44[8]; char s4C[0xC]; char s58[8]; Vec3 v60; char s6C[0xC]; char s78[8]; Vec3 v80; float f8C, f90; char s94[8]; float f9C; unsigned short nA0; char pA2[0xC4 - 0xA2]; float fC4, fC8, fCC, fD0; signed char d4, d5; char pD6[2]; short d8; short dA; unsigned char dc; char pDD[3]; char sE0[8]; } O;
typedef struct Q { char p0[0x1BC]; float last[16]; char p1FC[0x23C - 0x1FC]; signed char f23C, f23D; short id; } Q;
typedef struct Arg { O *o; Vec3 a; Vec3 b; Vec3 c; float t; short id; unsigned char dc; } Arg;
void sceVfpuMemset(void *, int, int); O *func_08943A2C(short); float func_089441A0(void); M4 *func_08941040(O *, void *); Q *func_0894D2C0(void *); Q *func_0894D320(void *);
void func_08941E10(O *, Vec3 *, Vec3 *, void *, void *);
void func_08942378(O *, Vec3 *, Q *, Vec3 *, M4 *); void Vfpu_Vec3Add(Vec3 *, Vec3 *, Vec3 *);
void func_08942560(O *, Vec3 *, void *, Vec3 *, Vec3 *, Vec3 *, float, float); void func_0894D1B0(void *, Arg *);
static __inline float Get(Q *q, unsigned char i) { return q->last[i]; }
static __inline void Set(Q *q, unsigned char i, float v) { q->last[i] = v; }
void func_08942D8C(O *o)
{
    O *sa;
    M4 *en;
    Arg arg;
    void *r2;
    float s;
    int zn;
    unsigned ta;
    float d2;
    float step, gap;
    sceVfpuMemset(&arg, 0, sizeof(Arg));
    float ja;
    Q *q;
    zn = 0;
    sa = func_08943A2C(o->d8);
    r2 = sa->sE0;
    arg.o = o;
    arg.t = o->fCC;
    arg.dc = o->dc;
    step = func_089441A0();
    gap = o->f9C;
    en = func_08941040(o, o->s6C);
    for (q = func_0894D2C0(r2); q; q = func_0894D320(r2)) {
        float va;
        float c2;
        float last = Get(q, sa->dc);
        va = sa->fCC - step;
        c2 = va - last;
        if (c2 < o->fC4 || (!(c2 < o->fC8) && !((unsigned)o->d4 & 2))) {
            if (c2 < o->fC4 || (o->d5 & 0x20)) continue;
        }
        if (o->f9C > 0.0f) {
            Vec3 pos;
            float ax;
            Vec3 rel;
            ta = 0;
            float prev = Get(q, o->dc);
            s = c2 - o->fC4;
            d2 = prev;
            if (s < step) ta = 1;
            ja = va - d2;
            if (!ta && ja < o->f9C) continue;
            arg.id = q->id;
            func_08941E10(o, &pos, &arg.a, q, o->s4C);
            for (ax = 0.0f; ax < step; ax += gap) {
                if (!(o->d4 & 2) && !(o->fCC + ax < o->fC8) && ax != 0.0f) {
                    if (o->d5 & 0x20) break;
                }
                for (zn = 0; zn < o->nA0; zn = zn + 1) {
                    func_08942378(o, &rel, q, &o->v60, en);
                    Vfpu_Vec3Add(&arg.b, &pos, &rel);
                    func_08942560(o, &arg.c, q, &o->v80, &arg.b, &arg.b, o->f8C, o->f90);
                    if (o->d4 & 0x10) {
                        arg.a.z = 0.0f;
                        arg.b.z = 0.0f;
                        arg.c.z = 0.0f;
                    }
                    func_0894D1B0(o->sE0, &arg);
                }
            }
            Set(q, o->dc, va);
        }
        else if (0x40 & q->f23C) {
            arg.id = q->id;
            Vec3 pos;
            func_08941E10(o, &pos, &arg.a, q, o->s4C);
            Vec3 rel;
            for (zn = 0; o->nA0 > zn; ++zn) {
                func_08942378(o, &rel, q, &o->v60, en);
                Vfpu_Vec3Add(&arg.b, &pos, &rel);
                func_08942560(o, &arg.c, q, &o->v80, &arg.b, &arg.b, o->f8C, o->f90);
                if (o->d4 & 0x10) {
                    arg.a.z = 0.0f;
                    arg.b.z = 0.0f;
                    arg.c.z = 0.0f;
                }
                func_0894D1B0(o->sE0, &arg);
            }
        }
    }
}
