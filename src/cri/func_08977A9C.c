/* 0x08977A9C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct N { struct N* next; }; struct S { char p[0x260]; struct N* f260; };
void func_08977A9C(struct S* s, struct N* n){ struct N* p = s->f260; if (p == 0) { s->f260 = n; return; } while (p->next) p = p->next; p->next = n; }
