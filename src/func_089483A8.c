#include "game/vec.h"

struct P { unsigned int f0; int f4; char p8[8]; char f10[0x30]; char f40[0x200]; struct Mat4 f240; float f280, f284, f288; };
struct O { int a; struct P *p; };
void Vfpu_Mat4Identity(struct Mat4 *); void func_089478A0(struct Mat4 *, struct Mat4 *, float); void func_089478D8(struct Mat4 *, struct Mat4 *, float); void func_08947910(struct Mat4 *, struct Mat4 *, float); void Vfpu_Mat4Mul(struct Mat4 *, struct Mat4 *, struct Mat4 *); void func_08998CAC(void *, struct Mat4 *, void *); void func_088FBE10(struct P *); void func_088FBD38(struct P *);
void func_089483A8(struct O *o){ struct P *p; struct Mat4 m; if (!o) return; p = o->p; if (!p->f4) return; Vfpu_Mat4Identity(&m); func_089478A0(&m, &m, p->f280); func_089478D8(&m, &m, p->f284); func_08947910(&m, &m, p->f288); Vfpu_Mat4Mul(&m, &p->f240, &m); m.m[12] = 0; m.m[13] = 0; m.m[14] = 0; m.m[15] = 1.0f; func_08998CAC(p->f40, &m, p->f10); func_088FBE10(p); func_088FBD38(p); }
