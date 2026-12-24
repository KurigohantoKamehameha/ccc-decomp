#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_data.h"
extern "C" int TexRef_GetTexture(TexRef *);

extern "C" int Model_GetTextureAt(Model *o, int i)
{
    int r = 0;
    if (((ModelData *)o->data) && i >= 0 && i < ((ModelData *)o->data)->textureCount)
        r = TexRef_GetTexture(&((TexRef *)o->textures)[i]);
    return r;
}
