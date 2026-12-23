#include "game/model.h"

struct E { char p[0x2C]; int f2C; char q[0x38 - 0x30]; };
struct T { char p[0x18]; int n; struct E *e; };

void Model_SetPartVisible(struct Model *, int);
void Model_SetMeshVisible(struct Model *o, int i, unsigned char on){ struct T *t = o->data; if (!t || i >= t->n || i < 0) return; if (o->flags & 0x20) { Model_SetPartVisible(o, i); return; } if (!on) t->e[i].f2C |= 1; else t->e[i].f2C &= ~1; }
