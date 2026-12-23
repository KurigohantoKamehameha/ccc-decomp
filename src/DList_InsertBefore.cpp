struct L { int n; L* prev; L* next; };
extern "C" void DList_InsertBefore(L* l, L* node){ node->prev = l->prev; node->next = l; l->prev->next = node; l->prev = node; }
