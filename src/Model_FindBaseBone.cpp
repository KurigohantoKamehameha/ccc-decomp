#include "game/model.h"
#include "game/tex_ref.h"
#include "game/model_parts.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

struct E64 {
    int w[16];
};

ModelBone *Model_FindBaseBone(Model *o, int id)
{
    Model *p = o->baseModel;
    ModelData *s;
    int i;
    if (!p)
        return 0;
    s = ((ModelData *)p->data);
    if (!s)
        return 0;
    for (i = 0; i < s->boneCount; i++) {
        ModelBone *q = &s->bones[i];
        if (q->id == id)
            return q;
    }
    return 0;
}
