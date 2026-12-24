#include "game/model.h"
#include "game/model_data.h"

extern "C" int Model_GetBoneId(Model *o, int i)
{
    ModelData *s = ((ModelData *)o->data);
    if (!s)
        return -1;
    if (i < 0 || i >= s->boneCount)
        return -1;
    return s->bones[i].id;
}
