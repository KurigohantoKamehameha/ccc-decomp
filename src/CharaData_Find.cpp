struct N { int *data; struct N *next; };
extern "C" struct N D_08B64DE8;
extern "C" int *CharaData_Find(int k){ for (struct N *n = D_08B64DE8.next; n != &D_08B64DE8; n = n->next) { int *d = n->data; if (*d == k) return d; } return 0; }
