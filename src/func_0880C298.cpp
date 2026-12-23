#include "game/vec.h"

extern "C" {
struct Actor { char p[0x20]; int f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C; float f50, f54, f58, f5C; int f60, f64, f68, f6C, f70, f74, f78, f7C, f80, f84; int f88[16]; int fC8, fCC, fD0, fD4, fD8, fDC, fE0, fE4; char q[0x258]; int f340; char q2[0x3C]; float f380, f384, f388; char q3[0x54]; int f3E0[4]; char q4[0x4DC]; int f8CC; char q5[0x34]; int f904, f908; char q6[0x4C]; int f958, f95C, f960; char q7[0x1C]; char f980[0x10]; char q8[0x78]; int fA08, fA0C; char q9[8]; unsigned char fA18; char r0[7]; Vec3W fA20, fA30, fA40, fA50, fA60, fA70; int fA80; char r1[0x4C]; unsigned char fAD0; char r2[0x108F]; int f1B60; char r3[0x10]; int f1B74, f1B78; char r4[8]; int f1B84, f1B88; char r5[0x10]; int f1B9C, f1BA0, f1BA4, f1BA8; char r6[0x18]; int f1BC4, f1BC8, f1BCC, f1BD0; float f1BD4, f1BD8, f1BDC; short f1BE0; };
void *memset(void *, int, unsigned int);
void func_0880BC10(Actor *);
inline void Set(Vec3W &v, float x, float y, float z) { v.x = x; v.y = y; v.z = z; }
void func_0880C298(Actor *s)
{
    Set(s->fA20, 0, 0, 0);
    s->fA40 = s->fA20;
    Set(s->fA30, 0, 0, 0);
    s->fA50 = s->fA30;
    s->fA60.x = 1.0f;
    Set(s->fA70, 0, 0, 0);
    s->fA80 = 0;
    s->fAD0 = 0;
    s->f340 = 0;
    s->f380 = 0;
    s->f384 = 0;
    s->f388 = 0;
    s->f2C = 0;
    s->f30 = -1;
    s->f34 = -1;
    s->f20 = 0;
    s->f3C = 1;
    s->f40 = 0;
    s->f44 = 0;
    s->f48 = 0;
    s->f4C = 0;
    s->f7C = 18000;
    s->f50 = 0;
    s->f58 = 0;
    s->f54 = 0;
    s->f5C = 0;
    s->f64 = 0;
    s->f68 = 0;
    s->f95C = 0;
    s->f960 = 0;
    s->f84 = -1;
    memset(s->f88, -1, 0x40);
    s->fC8 = 0;
    s->f80 = 0;
    s->f70 = 0;
    s->f6C = 0;
    s->fD4 = 0;
    s->fE4 = 0;
    s->f958 = 0;
    s->f28 = 1;
    s->f1B74 = -1;
    s->f1B78 = -1;
    s->f1B84 = -1;
    s->f1B88 = 0;
    s->f1B9C = 0;
    s->f1BA0 = 0;
    memset(s->f3E0, 0, 0x10);
    s->f3E0[2] = -1;
    s->fD8 = 0;
    s->fDC = 0;
    s->fE0 = 0;
    s->f8CC = 0;
    s->f904 = 0;
    s->f908 = 0;
    s->fA08 = 0;
    s->fA0C = 0;
    s->fA18 = 0;
    s->f1B60 = 0;
    s->f1BA4 = 0;
    s->f1BC4 = -1;
    s->f1BC8 = -1;
    s->f1BCC = -1;
    s->f1BA8 = 0;
    memset(s->f980, 0, 0x10);
    s->f1BD4 = 16.0f;
    s->f1BDC = 1.0f;
    s->f1BD8 = 1.0f;
    s->f1BE0 = 0;
    s->f1BD0 = -1;
    func_0880BC10(s);
}
}
