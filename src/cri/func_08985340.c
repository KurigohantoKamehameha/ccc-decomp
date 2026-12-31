#include "game/ref.h"

struct S { REF_FUNCTION(void*, f0, (void*, int)); REF(void) f4; char p[8]; int f10; }; extern char D_08A255DC[1], D_08A2560C[1]; void func_089848EC(int, const char*);
void* func_08985340(struct S* s, int n){ if (n < 0) { func_089848EC(0, D_08A2560C); return 0; } s->f10++; if (s->f0 == 0) { func_089848EC(0, D_08A255DC); return 0; } return s->f0(s->f4, n); }
