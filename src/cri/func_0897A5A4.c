#include "game/ref.h"

struct N { REF(struct N) next; int pri; }; struct L { REF(struct N) head; REF(struct N) tail; };
struct N* func_0897A5A4(struct L* l){ struct N *best, *prev, *p, *n; if (l->head == 0) return 0; best = l->head; prev = (struct N*)l; p = best; while (p->next != 0) { n = p->next; if (best->pri < n->pri) { best = n; prev = p; } p = n; } prev->next = best->next; best->next = 0; l->tail = 0; return best; }
