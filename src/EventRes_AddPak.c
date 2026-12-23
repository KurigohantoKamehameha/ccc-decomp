struct E { int a, b; };
struct O { char p[0x1FA4]; struct E e[15]; char q[0x2CD0 - 0x1FA4 - 15 * 8]; int n; };
void EventRes_AddPak(struct O *o, int a, int b){ int i; int n = o->n; if (n < 15) { for (i = 0; i < 15; i++) { if (o->e[i].a == 0) { o->e[i].a = a; o->e[i].b = b; o->n = n + 1; break; } } } }
