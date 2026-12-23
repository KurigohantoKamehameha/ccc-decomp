#include "game/funcs.h"
struct N { struct N *next; struct N *prev; };
struct L { struct N *head; };
extern "C" void List_ClearNoFail_0899F7D8(struct L *l){ struct N *n = l->head->next; while (n != l->head) { struct N *d = n; n = n->next; if (d) Mem_Free(d); } struct N *h = l->head; h->next = h; h->prev = h; }
