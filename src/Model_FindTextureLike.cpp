#include "game/model_funcs.h"

int Model_FindTextureLike(Model *model, const char *arg1)
{
    return Model_GetTexture(model, Model_FindTextureIndexLike(model, arg1));
}
