struct E { int f0; char p[0x24]; int f28; char q[4]; };
struct T { int n; struct E *e; };
struct E *Minimap_FindEnemyFlag(struct T *t, int key){ int i; if (!t) return 0; for (i = 0; i < t->n; i++) { if (t->e[i].f0 == 8 && t->e[i].f28 == key) return &t->e[i]; } return 0; }
