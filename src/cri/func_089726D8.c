#include "game/ref.h"
#include "game/addr.h"

struct S { int f0; REF(struct S) f4; REF(struct S) f8; }; int func_089720F8(struct S*, Addr);
struct S* func_089726D8(struct S* s, int k){ while (s) { struct S* r; if (func_089720F8(s, k)) return s; if (s->f8) { r = func_089726D8(s->f8, k); if (r) return r; } s = s->f4; } return 0; }
