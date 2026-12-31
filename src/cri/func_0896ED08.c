#include "game/ref.h"

struct S { REF(struct S) f0; REF(struct S) f4; int f8; REF_FUNCTION(void, fC, (struct S*)); char p[8]; int f18; char q[0x18]; int f34; int f38; }; extern REF(struct S) D_08AF0D30; void func_08973C38(int); void func_0896ECC8(struct S*); void func_0897432C(struct S*); void func_0896EB90(struct S*);
void func_0896ED08(struct S* s){ struct S* g = D_08AF0D30; struct S* last; if (g == 0 || g == s) return; if (s->f18 == 0) return; if (s->fC != 0) s->fC(s); if (s->f38 != 0) { func_08973C38(s->f38); s->f38 = 0; } if (s->f34 != 0) { func_08973C38(s->f34); s->f34 = 0; } func_0896ECC8(s); last = g; while (last->f4 != 0) last = last->f4; last->f4 = s; s->f0 = last; func_0897432C(s); func_0896EB90(s); }
