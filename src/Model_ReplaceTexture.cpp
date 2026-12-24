#include "game/model.h"
#include "game/model_data.h"
#include "game/model_parts.h"
#include "game/tex_ref.h"

extern "C" {
char *strstr(const char *, const char *);
void TexRef_SetTexture(void *, void *);

void Model_ReplaceTexture(struct Model *o, char *s, struct TexRef *q)
{
    int i, j;
    if (((ModelData *)o->data) && s && q) {
        for (i = 0; i < ((ModelData *)o->data)->textureCount; i++) {
            if (strstr(((struct ModelTexture *)((ModelData *)o->data)->textures)[i].name, s)) {
                TexRef_SetTexture(((char *)o->textures) + i * 0x18, q->texture);
                for (j = 0; j < ((ModelData *)o->data)->materialCount; j++) {
                    if (((struct ModelMaterial *)((ModelData *)o->data)->materials)[j].texture == i)
                        ((ModelMaterialCmds *)o->materials)[j].flags |= 4;
                }
            }
        }
    }
}
}
