#include "game/ref.h"

struct N { char pad[4]; REF(struct N) next; char p8[0x28]; int f30; }; struct L { REF(struct N) head; }; struct G { char pad[0x3C]; REF(struct L) l; }; extern REF(struct G) D_08AF0D30;
void func_0896F35C(int v){ struct N* p; for (p = D_08AF0D30->l->head; p != 0; p = p->next) p->f30 = v; }
