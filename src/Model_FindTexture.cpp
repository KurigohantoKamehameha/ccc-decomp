#include "game/model_funcs.h"

int Model_FindTexture(void *o, int arg1)
{
    return Model_GetTexture((Model *)o, Model_FindTextureIndex((Model *)o, (const char *)arg1));
}
