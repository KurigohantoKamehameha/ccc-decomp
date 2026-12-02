struct N { N* prev; N* next; };
extern "C" N* func_0890E5AC(N* n){ n->prev = 0; n->next = 0; return n; }
