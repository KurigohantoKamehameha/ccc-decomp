/* 0x08977AD4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct N { struct N* next; }; struct S { char p[0x260]; struct N* f260; };
void func_08977AD4(struct S* s, struct N* n){ struct N* p = s->f260; if (p == 0 || n == 0) return; if (p == n) { s->f260 = p->next; return; } while (p->next != 0) { if (p->next == n) { p->next = n->next; return; } p = p->next; } }
