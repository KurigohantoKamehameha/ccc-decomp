#include "game/model.h"
#include "game/model_data.h"

extern "C" ModelBone *Model_GetBone(Model *o, int i)
{
    ModelData *s = ((ModelData *)o->data);
    if (s && i >= 0 && i < s->boneCount)
        return &((ModelBone *)s->bones)[i];
    return 0;
}
