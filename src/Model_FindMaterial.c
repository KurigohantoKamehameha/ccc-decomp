#include "game/model.h"
#include "game/model_data.h"
struct E { char name[0x30]; };


int strcmp(const char *, const char *);
int Model_FindMaterial(struct Model *o, const char *s){ int i, n; if (((struct ModelData *)o->data)) { n = ((struct ModelData *)o->data)->materialCount; for (i = 0; i < n; i++) { struct E *e = &((struct ModelData *)o->data)->materials[i]; if (e && strcmp(e->name, s) == 0) return i; } } return -1; }
