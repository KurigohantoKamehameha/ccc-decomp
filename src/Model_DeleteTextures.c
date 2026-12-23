#include "game/model.h"
#include "game/model_data.h"
void TexBank_DeleteResource(void *);
void Model_FreeMemory(Model *, void **);
void Model_DeleteTextures(Model *s)
{
    int i;
    if (((ModelData *)s->data) && ((ModelData *)s->data)->textures) {
        for (i = 0; i < ((ModelData *)s->data)->materialCount; i++) {
            void *e = ((ModelData *)s->data)->textures[i];
            if (e) {
                TexBank_DeleteResource(e);
                ((ModelData *)s->data)->textures[i] = 0;
            }
        }
        Model_FreeMemory(s, ((ModelData *)s->data)->textures);
        ((ModelData *)s->data)->textures = 0;
        ((ModelData *)s->data)->flags &= ~4;
    }
}
