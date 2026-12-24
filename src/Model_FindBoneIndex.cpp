#include "game/model.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

extern "C" {
int Model_FindBoneIndex(Model *o, int id)
{
    ModelData *l = (ModelData *)o->data;
    ModelBone *items;
    int i;
    if (l == 0)
        return -1;
    items = l->bones;
    i = 0;
    if (i < l->boneCount) {
        ModelBone *p = items;
        do {
            if (p->id == id)
                return i;
            ++i;
            ++p;
        } while (i < l->boneCount);
    }
    return -1;
}
}
