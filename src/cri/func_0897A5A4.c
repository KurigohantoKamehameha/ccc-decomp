/* 0x0897A5A4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct N { struct N* next; int pri; }; struct L { struct N* head; struct N* tail; };
struct N* func_0897A5A4(struct L* l){ struct N *best, *prev, *p, *n; if (l->head == 0) return 0; best = l->head; prev = (struct N*)l; p = best; while (p->next != 0) { n = p->next; if (best->pri < n->pri) { best = n; prev = p; } p = n; } prev->next = best->next; best->next = 0; l->tail = 0; return best; }
