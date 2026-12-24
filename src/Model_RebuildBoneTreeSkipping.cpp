#include "game/model_data.h"

extern "C" {

ModelBone *Model_GetBoneById(void *, int);
ModelBone *Model_GetBone(void *, int);
void Model_RebuildBone(void *, int);
#define VISIT(BONE, I)                                                                                                 \
    id = BONE->id;                                                                                                     \
    if (list && n) {                                                                                                   \
        for (I = 0; I < n; I++) {                                                                                      \
            if (list[I] == id) {                                                                                       \
                found = true;                                                                                          \
                break;                                                                                                 \
            }                                                                                                          \
        }                                                                                                              \
    }                                                                                                                  \
    if (!found)                                                                                                        \
        Model_RebuildBoneTreeSkipping(m, id, list, n, 0);                                                              \
    else                                                                                                               \
        Model_RebuildBoneTreeSkipping(m, id, list, n, 1);

void Model_RebuildBoneTreeSkipping(void *m, int root, int *list, int n, unsigned char skip)
{
    ModelBone *b = Model_GetBoneById(m, root);
    if (b) {
        int id;
        int i, j;
        bool found = false;
        if (!skip) {
            Model_RebuildBone(m, b->id);
            ModelBone *c = Model_GetBone(m, b->child);
            if (c) {
                VISIT(c, i)
            }
        }
        found = false;
        b = Model_GetBone(m, ((int)b->nextSibling));
        if (b) {
            VISIT(b, j)
        }
        found = false;
    }
}
}
