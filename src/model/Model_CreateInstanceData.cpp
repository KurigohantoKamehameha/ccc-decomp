#include "game/vec.h"
#include "game/tex_ref.h"
#include "game/model.h"
#include "game/model_data.h"
#include "game/heap3_funcs.h"
#include "game/model_funcs.h"
#include "game/tex_ref_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/mem_globals.h"

extern "C" {
void *func_0898854C(char *, int, int, void *(*)(void *), int);
void *__vec_new(void *, int, int, void *(*)(void *));
}

inline struct TexRef *NewPool(int m)
{
    struct TexRef *texture = 0;
    int n;
    int p = (int)Heap3_NewArrayTagged((n = m) * sizeof(struct TexRef) + g_ArrayHeaderSize, 1);
    if (p) {
        int zd = g_ArrayHeaderSize;
        texture = (struct TexRef *)func_0898854C(
            (char *)(p + zd), n, sizeof(struct TexRef), (void *(*)(void *))TexRef_Ctor, 0);
    }
    return texture;
}

void Model_CreateInstanceData(Model *model, unsigned char tagged)
{
    model->useTaggedHeap = tagged;
    if (model->skinMatrices) {
        Model_FreeMemory(model, model->skinMatrices);
        model->skinMatrices = 0;
    }
    if (model->boneMatrices) {
        Model_FreeMemory(model, model->boneMatrices);
        model->boneMatrices = 0;
    }
    int size = ((ModelData *)model->data)->boneCount * sizeof(struct Mat44);
    if (tagged) {
        model->skinMatrices = (Mat4 *)Model_NewTaggedMemoryOrFail(model, size);
        model->boneMatrices = (Mat4 *)Model_NewTaggedMemoryOrFail(model, size);
    } else {
        model->skinMatrices = (Mat4 *)Model_NewMemoryOrFail(model, size);
        model->boneMatrices = (Mat4 *)Model_NewMemoryOrFail(model, size);
    }
    for (int i = 0; i < ((ModelData *)model->data)->boneCount; i++) {
        Vfpu_Mat4Identity(&model->skinMatrices[i]);
        Vfpu_Mat4Identity(&model->boneMatrices[i]);
    }
    if (tagged)
        model->textures = NewPool(((ModelData *)model->data)->textureCount);
    else
        model->textures = __vec_new(
            0, ((ModelData *)model->data)->textureCount, sizeof(struct TexRef), (void *(*)(void *))TexRef_Ctor);
    if (!(((ModelData *)model->data)->flags & 4)) {
        for (int i = 0; i < ((ModelData *)model->data)->textureCount; i++) {
            void *t = ((ModelData *)model->data)->textures[i].texture;
            if (t)
                TexRef_SetTexture(&((TexRef *)model->textures)[i], t);
        }
    } else {
        for (int i = 0; i < ((ModelData *)model->data)->textureCount; i++) {
            void *t = ((ModelData *)model->data)->textures[i].texture;
            if (t) {
                if (((ModelData *)model->data)->textureResources[i])
                    TexRef_SetTexture(&((TexRef *)model->textures)[i], ((ModelData *)model->data)->textureResources[i]);
                else
                    TexRef_SetTexture(&((TexRef *)model->textures)[i], t);
            }
        }
    }
    Model_BuildBindPose(model);
    if (((ModelData *)model->data)->flags & 1)
        Model_BuildDrawLists(model);
}
