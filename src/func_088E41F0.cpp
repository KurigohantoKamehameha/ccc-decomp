struct L { int n; L* prev; L* next; };
extern "C" int func_088E41F0(L* l){ int n = 0; L* p; for (p = l->prev; p != l; p = p->prev) n++; return n; }
