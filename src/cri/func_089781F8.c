#include "game/ref.h"

struct N { REF(struct N) next; }; struct S { char p[0x220]; int f220; char q[0x30]; int f254; char r[8]; REF(struct N) f260; }; void func_08977AD4(struct S*, struct N*); struct N* func_089777E0(struct N*, int);
int func_089781F8(struct S* s){ struct N* list = 0; struct N* n = s->f260; while (n != 0) { struct N* cur = n; struct N* r; n = n->next; func_08977AD4(s, cur); r = func_089777E0(cur, 0); if (r != 0) { r->next = list; list = r; } } s->f260 = list; if (list != 0) s->f254 = 4; else { s->f220 = 0; s->f254 = 0; } return 0; }
