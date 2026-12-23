#include "game/model.h"

struct E { char name[0x30]; };
struct T { int a, b, n; struct E *e; };

char *strstr(const char *, const char *);
int Model_FindMaterialLike(struct Model *o, const char *s){ int i, n; if (((struct T *)o->data)) { n = ((struct T *)o->data)->n; for (i = 0; i < n; i++) { struct E *e = &((struct T *)o->data)->e[i]; if (e && strstr(e->name, s)) return i; } } return -1; }
