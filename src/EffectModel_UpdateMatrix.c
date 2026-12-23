#include "game/vec.h"
#include "game/effect_model.h"
struct P { unsigned int f0; int f4; char p8[8]; char f10[0x30]; char f40[0x200]; struct Mat4 f240; float f280, f284, f288; };

void Vfpu_Mat4Identity(struct Mat4 *); void Mat4_ScaleRow0(struct Mat4 *, struct Mat4 *, float); void Mat4_ScaleRow1(struct Mat4 *, struct Mat4 *, float); void Mat4_ScaleRow2(struct Mat4 *, struct Mat4 *, float); void Vfpu_Mat4Mul(struct Mat4 *, struct Mat4 *, struct Mat4 *); void func_08998CAC(void *, struct Mat4 *, void *); void Model_UpdateTweens(struct P *); void Model_UpdateAnims(struct P *);
void EffectModel_UpdateMatrix(struct EffectModel *o){ struct P *p; struct Mat4 m; if (!o) return; p = o->model; if (!p->f4) return; Vfpu_Mat4Identity(&m); Mat4_ScaleRow0(&m, &m, p->f280); Mat4_ScaleRow1(&m, &m, p->f284); Mat4_ScaleRow2(&m, &m, p->f288); Vfpu_Mat4Mul(&m, &p->f240, &m); m.m[12] = 0; m.m[13] = 0; m.m[14] = 0; m.m[15] = 1.0f; func_08998CAC(p->f40, &m, p->f10); Model_UpdateTweens(p); Model_UpdateAnims(p); }
