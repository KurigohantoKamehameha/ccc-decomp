struct E { char p[0x2C]; int f2C; char q[0x38 - 0x30]; };
struct T { char p[0x18]; int n; struct E *e; };
struct O { int f0; struct T *f4; };
void Model_SetPartVisible(struct O *, int);
void Model_SetMeshVisible(struct O *o, int i, unsigned char on){ struct T *t = o->f4; if (!t || i >= t->n || i < 0) return; if (o->f0 & 0x20) { Model_SetPartVisible(o, i); return; } if (!on) t->e[i].f2C |= 1; else t->e[i].f2C &= ~1; }
