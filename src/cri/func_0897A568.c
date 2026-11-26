/* 0x0897A568 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct N { struct N* next; }; struct L { struct N* head; struct N* tail; };
void func_0897A568(struct L* l, struct N* n){ if (l->tail) l->tail->next = n; else { struct N* p = (struct N*)l; while (p->next) p = p->next; p->next = n; } l->tail = n; }
