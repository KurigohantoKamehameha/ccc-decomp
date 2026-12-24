#include "game/model.h"
#include "game/model_data.h"
#include "game/model_parts.h"
struct E { char name[0x20]; void *tex; char pad24[0xC]; };
struct K { char p[0x2C]; int texture; char q[0xC]; };

char *strstr(const char *, const char *); void TexRef_SetTexture(void *, void *);
void Model_RestoreTexture(struct Model *o, char *s)
{
    int i, j;
    if (((ModelData *)o->data)) {
        for (i = 0; i < ((ModelData *)o->data)->textureCount; i++) {
            if (strstr(((struct E *)((ModelData *)o->data)->textures)[i].name, s) && ((struct E *)((ModelData *)o->data)->textures)[i].tex) {
                if ((((ModelData *)o->data)->flags & 4) == 0) {
                    TexRef_SetTexture(((char *)o->textures) + i * 0x18, ((struct E *)((ModelData *)o->data)->textures)[i].tex);
                } else {
                    void *p = ((ModelData *)o->data)->textureResources[i];
                    if (p)
                        TexRef_SetTexture(((char *)o->textures) + i * 0x18, p);
                    else
                        TexRef_SetTexture(((char *)o->textures) + i * 0x18, ((struct E *)((ModelData *)o->data)->textures)[i].tex);
                }
                for (j = 0; j < ((ModelData *)o->data)->materialCount; j++) {
                    if (((struct K *)((ModelData *)o->data)->materials)[j].texture == i)
                        ((ModelMaterialCmds *)o->materials)[j].flags |= 4;
                }
            }
        }
    }
}
