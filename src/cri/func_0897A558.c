/* 0x0897A558 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct N { struct N* next; };
void func_0897A558(struct N** head, struct N* n){ n->next = *head; *head = n; }
