struct N { N* prev; N* next; };
extern "C" void func_0890E618(N* n, N* m){ if (n->next) { n->next->prev = m; m->next = n->next; } n->next = m; m->prev = n; }
