#include "game/ref.h"

struct S { int f0, f4, f8; REF(char) fC; REF(char) f10; };
char* func_08983ED4(struct S* s, char* p){ if (s == 0 || p == 0) return 0; if (p < s->fC || s->f10 < p) return 0; return p; }
