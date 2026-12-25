#include "game/model_data.h"
#include "game/model_funcs.h"

void Model_RebuildBoneTreePruned(void *model, int id, int *skipIds, int count)
{
    unsigned short skipChild, skipSibling;
    struct ModelBone *child, *sibling;
    struct ModelBone *rootBone = Model_GetBoneById(model, id);
    if (!rootBone)
        return;
    Model_RebuildBone(model, rootBone->id);
    skipChild = 0;
    child = Model_GetBone(model, rootBone->child);
    if (!child)
        skipChild = 1;
    if (skipIds && count && !skipChild) {
        int i;
        for (i = 0; i < count; i++) {
            if (skipIds[i] == child->id) {
                skipChild = 1;
                break;
            }
        }
    }
    if (!skipChild)
        Model_RebuildBoneTreePruned(model, child->id, skipIds, count);
    skipSibling = 0;
    sibling = Model_GetBone(model, rootBone->nextSibling);
    if (!sibling)
        skipSibling = 1;
    if (skipIds && count && !skipSibling) {
        int i;
        for (i = 0; i < count; i++) {
            if (skipIds[i] == sibling->id) {
                skipSibling = 1;
                break;
            }
        }
    }
    if (!skipSibling)
        Model_RebuildBoneTreePruned(model, sibling->id, skipIds, count);
}
