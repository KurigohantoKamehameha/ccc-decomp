#include "game/model.h"

extern "C" int Model_FindMaterialIndex(Model *, int);
extern "C" void Model_SetMaterialAlpha(Model *, int, unsigned char);

extern "C" void Model_SetMaterialAlphaByName(Model *o, int id, unsigned char v)
{
    Model_SetMaterialAlpha(o, Model_FindMaterialIndex(o, id), v);
}
