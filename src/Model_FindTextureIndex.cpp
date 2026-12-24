#include "game/model.h"
#include "game/model_data.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"

extern "C" {
int Model_FindTextureIndex(Model *o, const char *s)
{
    int i, n;
    if (((struct ModelData *)o->data)) {
        n = ((struct ModelData *)o->data)->textureCount;
        for (i = 0; i < n; i++) {
            struct ModelTexture *e = &((struct ModelData *)o->data)->textures[i];
            if (e && strcmp(e->name, s) == 0)
                return i;
        }
    }
    return -1;
}
}
