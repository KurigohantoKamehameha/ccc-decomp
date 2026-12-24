#include "game/model.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

int Model_FindBone(Model *o, int id)
{
    if (id >= 0) {
        ModelData *s = ((ModelData *)o->data);
        if (s) {
            ModelBone *b = ((ModelBone *)s->bones);
            int n = s->boneCount;
            int i;
            for (i = 0; i < n; i++, b++) {
                if (b->id == id)
                    return i;
            }
        }
        return -1;
    }
    return -1;
}
