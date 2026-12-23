#include "game/poem.h"
#include "game/layout.h"

struct R { char a, b, c; unsigned char ok; };
struct T { char p[0x90]; short f90; char q[0xDC - 0x92]; void *fDC; void *fE0; void *fE4; void *fE8; char r[0xF6 - 0xEC]; unsigned short fF6; };

extern char D_089BD554[1]; extern unsigned short D_08A1FA48; extern char EffectFollow_Update[], EffectFollow_Init[];
int Layout_GetFrame(Layout *); struct R Layout_GetPartColorNamed(Layout *, char *); struct T *EffectSystem_Create(int, int);
void Poem_UpdateLight(struct Poem *o){ if (Layout_GetFrame(o->state) % 5 == 0) { struct R r; struct T *t; r = Layout_GetPartColorNamed(o->state, D_089BD554); if (r.ok && (t = EffectSystem_Create(0x2032230, 1))) { t->f90 |= 0x4000; t->fDC = EffectFollow_Update; t->fE4 = o; t->fE0 = EffectFollow_Init; t->fE8 = o; t->fF6 |= D_08A1FA48; } } }
