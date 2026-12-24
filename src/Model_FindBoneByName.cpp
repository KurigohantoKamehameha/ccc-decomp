#include "game/model.h"
#include "game/model_data.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"

extern "C" {
int Model_FindBoneByName(Model *o, const char *name)
{
    ModelBone *items = ((ModelData *)o->data)->bones;
    int i = 0;
    if (i < ((ModelData *)o->data)->boneCount) {
        ModelBone *p = items + i;
        do {
            if (strcmp(p->name, name) == 0)
                return i;
            ++i;
            ++p;
        } while (i < ((ModelData *)o->data)->boneCount);
    }
    return -1;
}
}
