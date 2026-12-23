#include "game/poem_task.h"
#include "game/layout.h"

struct R { char a, b, c; unsigned char ok; };
struct T { char p[0x90]; short f90; char q[0xDC - 0x92]; void *fDC; void *fE0; void *fE4; void *fE8; char r[0xF6 - 0xEC]; unsigned short fF6; };

extern char D_089BD5E8[1]; extern unsigned short D_08A1FA48; extern char func_088BBBEC[], func_088BBBE4[];
int func_088B6CEC(Layout *); struct R Layout_GetPartColorNamed(Layout *, char *); struct T *EffectSystem_Create(int, int);
void PoemTask_SpawnLight(struct PoemTask *o){ if (func_088B6CEC(((char *)&o->layout)) % 2 == 0) { struct R r; struct T *t; r = Layout_GetPartColorNamed(((char *)&o->layout), D_089BD5E8); if (r.ok && (t = EffectSystem_Create(0x20C8032, 1))) { t->f90 |= 0x4000; t->fDC = func_088BBBEC; t->fE4 = o; t->fE0 = func_088BBBE4; t->fE8 = o; t->fF6 |= D_08A1FA48; } } }
