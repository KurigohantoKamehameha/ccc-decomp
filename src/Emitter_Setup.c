#include "game/vec.h"

typedef struct Rec { unsigned short f0, f2, f4; char p6; signed char f7, f8, f9; unsigned short fA; signed char fC, fD; } Rec;
typedef struct Em { unsigned short f0, f2; float f4; unsigned short f8, fA, fC, fE, f10, f12, f14, f16, f18, f1A, f1C, f1E; } Em;
typedef struct O { Vec4 *k0; char *k4, *k8, *kC, *k10, *k14, *k18, *k1C, *k20, *k24, *k28, *k2C, *k30, *k34; char p38[0xC]; char s44[0x14]; char s58[0x20]; char s78[0x1C]; char s94[0x10]; float fA4; int fA8; int fAC; float fB0, fB4, fB8, fBC, fC0, fC4, fC8, fCC, fD0; unsigned char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; unsigned char c0 : 1, c1 : 2, c3 : 2, c5 : 3; short d6; short d8; short dA; unsigned char dc; signed char dd; char de; char pdf[0xF4 - 0xDF]; int f4, f8; } O;
typedef struct G { char p[0xD8]; int fD8; } G;
    G *EffectContext_GetEffect(void); int func_089560F8(char *); int func_08956100(char *); int func_08956108(char *); int func_089560BC(char *); unsigned func_089560B4(char *);
    void EmitterPosAnim_Init(void *, char *); void EmitterDirAnim_Init(void *, char *); void EmitterShapeAnim_Init(void *, char *); void EmitterRateAnim_Init(void *, char *);
    float sqrtf(float);
static __inline char *Off(char *b, int o) { char *r = 0; if (o) r = b + o; return r; }
#define S(k, f) p = e->f ? base + e->f : 0; o->k = p;
static __inline unsigned char Chk3(O *o) { return func_089560B4(o->k4) >= 0xB && func_089560B4(o->k4) < 0x10; }
int Emitter_Setup(O *o, char *base, Rec *r, short id, unsigned char c, int fl)
{
    Em *e;
    char *p;
    int ret = 1;
    if (r->f4) {
        e = (Em *)(base + r->f4);
        if (e->f8 != 3 || EffectContext_GetEffect()->fD8) {
            o->fC4 = r->f0;
            o->fC8 = r->f2;
            o->fD0 = 0.0f;
            o->dA = id;
            ret = 1;            o->dd = r->f8;
            if (r->fC > 0) o->fC0 = sqrtf(r->fC * 0.01f); else o->fC0 = r->fC;
            o->dc = c;
            o->d6 = e->f0;
            o->de = e->f2;
            o->fA4 = e->f4 * 0.01f;
            o->fA8 = e->f8;
            S(k4, fA)
            S(k8, fC)
            S(kC, fE)
            S(k10, f10)
            S(k14, f12)
            S(k20, f14)
            S(k24, f16)
            S(k28, f18)
            S(k30, f1C)
            if (o->fA8 != 1) {
                o->k2C = Off(base, e->f1A);
                o->k34 = Off(base, e->f1E);
                if (o->k14) {
                    p = 0; if (func_089560F8(o->k14)) p = base + func_089560F8(o->k14); o->k18 = p;
                    p = 0; if (func_08956100(o->k14)) p = base + func_08956100(o->k14); o->k1C = p;
                    o->f4 = o->k18 ? func_08956108(o->k18) : 1;
                    o->f8 = o->k1C ? func_08956108(o->k1C) : 1;
                } else {
                    o->f4 = ret;
                    o->f8 = ret;
                }
            }
            o->fAC = func_089560BC(o->k8);
            EmitterPosAnim_Init(o->s44, o->k4);
            EmitterDirAnim_Init(o->s58, o->k8);
            EmitterShapeAnim_Init(o->s78, o->kC);
            EmitterRateAnim_Init(o->s94, o->k10);
            o->k0 = (Vec4 *)(r->fA ? base + r->fA : 0);
            if (o->k0 && o->fA8 != 6) {
                o->fB0 = o->k0->x;
                o->fB4 = o->k0->y;
                o->fB8 = o->k0->z;
                o->fBC = o->k0->w;
            } else {
                o->fB4 = -1.0f;
                o->fBC = -1.0f;
            }
            *(short *)((char *)o + 0xD4) = 0;
            o->b0 = 1;
            o->b1 = (unsigned char)(r->f2 == 0);
            o->b4 = Chk3(o);
            o->b5 = (unsigned char)r->f9;
            o->b6 = (unsigned char)(o->fB4 <= 0.0f ? 0 : 1);
            o->b7 = (unsigned char)(o->fBC <= 0.0f ? 0 : 1);
            o->c0 = fl;
            o->c1 = (unsigned char)r->f7;
            o->c3 = (unsigned char)r->fD;
            if (o->b4) o->fA4 = -o->fA4;
            return ret;
        }
    }
    return 0;
}
