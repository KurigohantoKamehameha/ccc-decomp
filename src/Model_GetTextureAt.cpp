#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
#include "game/model_funcs.h"
#include "game/tex_ref_funcs.h"

int Model_GetTextureAt(Model *o, int i)
{
    int r = 0;
    if (((ModelData *)o->data) && i >= 0 && i < ((ModelData *)o->data)->textureCount)
        r = (int)TexRef_GetTexture(&((TexRef *)o->textures)[i]);
    return r;
}
