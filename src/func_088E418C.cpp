struct L { int n; L* prev; L* next; };
extern "C" void func_088E418C(L* l){ l->n = 0; l->prev = l; l->next = l; }
