struct D { int f[4]; };
struct N { struct D *data; struct N *next; };
extern "C" struct N D_08B64DF8;
extern "C" struct D *AreaShape_FindByFieldObj(int k){ for (struct N *n = D_08B64DF8.next; n != &D_08B64DF8; n = n->next) { struct D *d = n->data; if (d->f[2] == k) return d; } return 0; }
