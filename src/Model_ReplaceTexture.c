#include "game/model.h"
#include "game/model_data.h"
#include "game/model_parts.h"
struct E { char name[0x30]; };
struct K { char p[0x2C]; int texture; char q[0xC]; };

struct Q { char p[0x14]; void *texture; };

char *strstr(const char *, const char *); void TexRef_SetTexture(void *, void *);
void Model_ReplaceTexture(struct Model *o, char *s, struct Q *q){ int i, j; if (((ModelData *)o->data) && s && q) { for (i = 0; i < ((ModelData *)o->data)->textureCount; i++) { if (strstr(((struct E *)((ModelData *)o->data)->textures)[i].name, s)) { TexRef_SetTexture(((char *)o->textures) + i * 0x18, q->texture); for (j = 0; j < ((ModelData *)o->data)->materialCount; j++) { if (((struct K *)((ModelData *)o->data)->materials)[j].texture == i) ((ModelMaterialCmds *)o->materials)[j].flags |= 4; } } } } }
