#include "game/ref.h"

struct N { REF(struct N) next; }; struct L { REF(struct N) head; REF(struct N) tail; };
void func_0897A568(struct L* l, struct N* n){ if (l->tail) l->tail->next = n; else { struct N* p = (struct N*)l; while (p->next) p = p->next; p->next = n; } l->tail = n; }
