#include "game/model.h"
#include "game/model_funcs.h"

void Model_GetWorldMatrixById(Model *o, int id, void *x)
{
    if (o->data)
        Model_GetBoneWorldMatrix(o, (void *)Model_FindBone(o, id), x);
}
