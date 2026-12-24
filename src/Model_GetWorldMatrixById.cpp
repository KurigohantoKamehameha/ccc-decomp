#include "game/model.h"

extern "C" int Model_FindBone(Model *, int);
extern "C" void Model_GetBoneWorldMatrix(Model *, int, int);

extern "C" void Model_GetWorldMatrixById(Model *o, int id, void *x)
{
    if (o->data)
        Model_GetBoneWorldMatrix(o, Model_FindBone(o, id), (int)x);
}
