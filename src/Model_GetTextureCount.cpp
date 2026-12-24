#include "game/model.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

int Model_GetTextureCount(Model *o)
{
    int r = 0;
    if (((ModelData *)o->data))
        r = ((ModelData *)o->data)->textureCount;
    return r;
}
