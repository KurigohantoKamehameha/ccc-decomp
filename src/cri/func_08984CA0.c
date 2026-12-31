#include "game/ref.h"
#include "game/addr.h"

extern char D_08A254BC[1]; void func_089848EC(int, const char*); void func_08984744(void*);
struct S { int f0; int f4; char p[0xC]; REF(signed char) f14; REF(void) f18; };
void func_08984CA0(struct S* s){ int i; for (i = 0; i < s->f4; i++) { if (s->f14[i]) break; } if (i != s->f4) func_089848EC(0, D_08A254BC); if (s->f18) { func_08984744(s->f18); s->f18 = 0; } }
