#include "game/actor.h"

struct X { int f0; int p; int f8; };
struct Q { int a; int f4; };
struct R { int a, b; struct Q *f8; };

struct X *CharaData_Find(int); void func_0884BA10(int); void MotionPak_Release(int);
void Chara_ReleaseMotion(struct Actor *o){ struct X *x; if (!o) return; x = CharaData_Find(o->id); if (x && (x->f8 & 0x200)) func_0884BA10(x->f0); { int *q = &((struct R *)o->model)->f8->f4; MotionPak_Release(*q); } { int *q = &((struct R *)o->model)->f8->f4; *q = 0; } }
