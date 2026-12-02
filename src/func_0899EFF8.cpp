struct N { struct N *next; struct N *prev; };
struct L { struct N *head; };
extern "C" void Mem_Free(void *);
extern "C" void func_0899EFF8(struct L *l){ struct N *n = l->head->next; while (n != l->head) { struct N *d = n; n = n->next; if (d) Mem_Free(d); } struct N *h = l->head; h->next = h; h->prev = h; }
