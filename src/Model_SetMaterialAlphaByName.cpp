#include "game/model.h"
#include "game/model_funcs.h"

void Model_SetMaterialAlphaByName(Model *o, int id, unsigned char v)
{
    Model_SetMaterialAlpha(o, Model_FindMaterialIndex(o, (const char *)id), v);
}
