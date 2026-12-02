struct N { struct N* next; }; struct L { struct N* head; struct N* tail; };
void func_0897A568(struct L* l, struct N* n){ if (l->tail) l->tail->next = n; else { struct N* p = (struct N*)l; while (p->next) p = p->next; p->next = n; } l->tail = n; }
