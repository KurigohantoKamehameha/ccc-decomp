struct E { int key; char data[0x40]; };
struct L { int n; struct E *e; };
extern "C" void *func_088054B8(struct L *l, int k){ for (int i = 0; i < l->n; i++) if (l->e[i].key == k) return l->e[i].data; return 0; }
