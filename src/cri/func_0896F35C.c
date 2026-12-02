struct N { char pad[4]; struct N* next; char p8[0x28]; int f30; }; struct L { struct N* head; }; struct G { char pad[0x3C]; struct L* l; }; extern struct G* D_08AF0D30;
void func_0896F35C(int v){ struct N* p; for (p = D_08AF0D30->l->head; p != 0; p = p->next) p->f30 = v; }
