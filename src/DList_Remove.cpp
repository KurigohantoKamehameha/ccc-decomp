struct L { int n; L* prev; L* next; };
extern "C" void DList_Remove(L* n){ n->prev->next = n->next; n->next->prev = n->prev; n->next = 0; n->prev = 0; }
