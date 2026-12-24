#include "game/model.h"
#include "game/model_data.h"
#include "game/model_funcs.h"

extern "C" {
typedef struct List {
    int n;
    ModelBone *ent;
} List;

typedef struct Hit {
    ModelBone *e;
    int i;
} Hit;

int Model_FindChildBones(Model *o, ModelBone *modelBone, void *out, int *cnt)
{
    List *l;
    ModelBone *ents;
    int n, i;
    *cnt = 0;
    l = (List *)o->data;
    ents = l->ent;
    n = l->n;
    if (ents == 0)
        return 0;
    if (n <= 0 || n >= 0x100)
        return 0;
    for (i = 0; i < n; i++) {
        if (ents[i].parent >= 0 && ents[ents[i].parent].id == modelBone->id) {
            ((Hit *)out)[*cnt].e = &ents[i];
            ((Hit *)out)[*cnt].i = i;
            (*cnt)++;
        }
    }
    return *cnt > 0;
}
}
