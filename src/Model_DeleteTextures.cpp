#include "game/model.h"
#include "game/model_data.h"
#include "game/model_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
void Model_DeleteTextures(Model *s)
{
    int i;
    if (((ModelData *)s->data) && ((ModelData *)s->data)->textureResources) {
        for (i = 0; i < ((ModelData *)s->data)->textureCount; i++) {
            void *e = ((ModelData *)s->data)->textureResources[i];
            if (e) {
                TexBank_DeleteResource((Texture *)e);
                ((ModelData *)s->data)->textureResources[i] = 0;
            }
        }
        Model_FreeMemory(s, ((ModelData *)s->data)->textureResources);
        ((ModelData *)s->data)->textureResources = 0;
        ((ModelData *)s->data)->flags &= ~4;
    }
}
}
