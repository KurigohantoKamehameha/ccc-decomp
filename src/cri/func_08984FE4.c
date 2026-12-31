#include "game/ref.h"

extern char D_08A25508[1]; void func_089848EC(int, const char*); struct S { int f0, f4, f8, fC, f10; REF(char) f14; };
void func_08984FE4(struct S* s, int a){ char* p = s->f14 + (a - s->f10) / s->f0; if (*p == 0) { func_089848EC(0, D_08A25508); return; } *p = 0; s->f8--; }
