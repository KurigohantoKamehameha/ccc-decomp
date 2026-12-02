struct L { int n; L* prev; L* next; };
extern "C" void func_088E41D0(L* n){ n->prev->next = n->next; n->next->prev = n->prev; n->next = 0; n->prev = 0; }
