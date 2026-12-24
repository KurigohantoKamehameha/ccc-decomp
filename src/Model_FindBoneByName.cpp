#include "game/model.h"
#include "game/model_data.h"

extern "C" {
int strcmp(const char *a, const char *b);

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
