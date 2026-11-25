/* 0x0890E618 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Inserts node m after node n. */
struct N { N* prev; N* next; };
extern "C" void func_0890E618(N* n, N* m){ if (n->next) { n->next->prev = m; m->next = n->next; } n->next = m; m->prev = n; }
