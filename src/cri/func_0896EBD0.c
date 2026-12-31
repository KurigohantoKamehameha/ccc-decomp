#include "game/ref.h"

extern char D_08A218CC[1]; void func_089848EC(int, const char*); struct N { REF(struct N) f0; REF(struct N) f4; REF(struct N) f8; char p[0xC]; int f18; }; extern REF(struct N) D_08AF0D30; int func_0897419C(struct N*);
struct N* func_0896EBD0(struct N* n){ struct N* p; struct N* last; if (D_08AF0D30 == 0) { func_089848EC(0, D_08A218CC); return 0; } for (p = D_08AF0D30->f4; p != 0; p = p->f4) { if (p->f18 == 0) break; } if (p == 0) return 0; if (func_0897419C(p) == 0) return 0; p->f0->f4 = p->f4; if (p->f4 != 0) p->f4->f0 = p->f0; p->f4 = 0; if (n->f8 == 0) { n->f8 = p; p->f0 = n; return p; } last = n->f8; while (last->f4 != 0) last = last->f4; last->f4 = p; p->f0 = last; return p; }
