#include "game/model.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

ModelBone *Model_GetBoneById(Model *o, int id)
{
    return Model_GetBone(o, Model_FindBone(o, id));
}
