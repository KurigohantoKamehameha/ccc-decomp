struct L { int n; L* prev; L* next; };
extern "C" void DList_InsertAfter(L* l, L* node){ node->prev = l; node->next = l->next; l->next->prev = node; l->next = node; }
