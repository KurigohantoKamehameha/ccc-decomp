struct L { int n; L* prev; L* next; };
extern "C" void DList_Init(L* l){ l->n = 0; l->prev = l; l->next = l; }
