/* 0x0899FE38 — matches SNC 1.2.7503.0 -O2 CPP. */
struct N { struct N *next; struct N *prev; };
struct L { struct N *head; };
extern "C" void func_088E1B34(void *);
extern "C" void func_0899FE38(struct L *l){ struct N *n = l->head->next; while (n != l->head) { struct N *d = n; n = n->next; if (d) func_088E1B34(d); } struct N *h = l->head; h->next = h; h->prev = h; }

