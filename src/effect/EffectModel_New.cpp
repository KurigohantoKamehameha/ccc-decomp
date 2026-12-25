#include "game/vec.h"
#include "game/effect_model.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/heap_funcs.h"
#include "game/model_funcs.h"
#include "game/effect_model_globals.h"

struct Mat4V {
    Vec4 v[4];
};

extern "C" {
int sceKernelDcacheWritebackRange(const void *, unsigned);
}

struct ModelBase {
    unsigned flags;
    void *data;
    char pad08[0x228];

    ModelBase() { Model_Ctor(this); }
};

struct EffectModelObj : ModelBase {
    Vec4 v230;
    Mat4V m240;
    Vec3 v280;
    int size;

    EffectModelObj() : v230(), m240(), v280() { flags |= 0x800; }
};

inline void *operator new(unsigned int, void *p)
{
    return p;
}

inline EffectModelObj *NewModel()
{
    EffectModelObj *model = 0;
    void *mem = Heap_NewOrFail(Heap_Get(3), sizeof(EffectModelObj), 0x23, 0x10,
        "p:/Game2/Fate/Fate//IePSPlib/Graphic/3D/../../System/../System/IePSPMemory.h", 0x9D);
    if (mem)
        model = new (mem) EffectModelObj;
    return model;
}

inline EffectModelObj *NewTaggedModel()
{
    EffectModelObj *model = 0;
    void *mem = Heap_NewTaggedOrFail(Heap_Get(3), sizeof(EffectModelObj), 0x23, 0x10,
        "p:/Game2/Fate/Fate//IePSPlib/Graphic/3D/../../System/../System/IePSPMemory.h", 0x9E);
    if (mem)
        model = new (mem) EffectModelObj;
    return model;
}

EffectModel *EffectModel_New(EffectModel *effectModel, void *data, int size, unsigned char tagged)
{
    if (!effectModel) {
        effectModel = (EffectModel *)EffectHeap_New(0x14);
        effectModel->model = 0;
        effectModel->motion = 0;
        effectModel->uvAnim = 0;
        effectModel->visible = 0;
        effectModel->isClone = 0;
    }
    EffectModelObj *model;
    if (tagged)
        model = NewTaggedModel();
    else
        model = NewModel();
    if (model) {
        model->flags |= 0x800;
        model->data = data;
        Model_Relocate((Model *)model);
        Model_CreateInstanceData((Model *)model, tagged);
        model->size = size;
        sceKernelDcacheWritebackRange(model->data, size);
        effectModel->model = model;
    }
    return effectModel;
}
