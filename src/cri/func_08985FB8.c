#include "game/ref.h"

struct T { int f0; REF_FUNCTION(void, f4, (int)); int f8; char p[0xC]; int f18, f1C; }; struct H { REF(struct T) t; };
int func_08985FB8(int a, struct H* h){ struct T* t = h->t; t->f18 = 1; if (t->f4) t->f4(t->f8); t->f1C = 1; return 0; }
