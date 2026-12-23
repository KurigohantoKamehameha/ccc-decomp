struct N { N* prev; N* next; };
extern "C" N* ListLink_Ctor(N* n){ n->prev = 0; n->next = 0; return n; }
