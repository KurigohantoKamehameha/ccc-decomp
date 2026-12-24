#include "game/model.h"
#include "game/model_data.h"
extern "C" int Model_FindBone(Model *, int);
extern "C" ModelBone *Model_GetBone(Model *, int);

extern "C" ModelBone *Model_GetBoneById(Model *o, int id)
{
    return Model_GetBone(o, Model_FindBone(o, id));
}
