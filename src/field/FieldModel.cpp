#include "game/field_model.h"
#include "game/color_anim_funcs.h"
#include "game/field_model_funcs.h"
#include "game/field_model_globals.h"
#include "game/field_model_instance_funcs.h"
#include "game/heap3_funcs.h"
#include "game/heap_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/uv_anim_data_funcs.h"

extern "C" {
void func_08988788(void *, int, int, void *, void *, int);
void __vec_delete(void *, int, int, void *, int, int);
}

void FieldModel_PlayAnim(int *fieldModel, int modelIndex, int motionIndex)
{
    unsigned int *model;

    model = (unsigned int *)(*fieldModel + modelIndex * 0x240);
    Model_AddMotion((Model *)model, (Motion *)(fieldModel[0x19] + motionIndex * 8));
    Model_PlayMotion((Model *)model, 0, 0, 1, '\0', 0.0);
}

void FieldModel_Delete(FieldModel *fieldModel)
{
    if (fieldModel == 0)
        return;
    ColorAnim_Unload((ColorAnim *)&fieldModel->colorAnim);
    MaterialAnim_Release((MaterialAnim *)&fieldModel->materialAnim);
    Motion_Release((Motion *)&fieldModel->motion);
    ColorAnim_Unload((ColorAnim *)&fieldModel->colorAnim);
    if (fieldModel->motions)
        func_08988788(fieldModel->motions, -1, 8, Motion_Dtor, Heap3_Delete, 0);
    if (fieldModel->models)
        __vec_delete(fieldModel->models, -1, 0x240, FieldModelInstance_Dtor, 1, 0);
    PaletteAnim_Dtor(&fieldModel->paletteAnim, 2);
    MaterialAnim_Dtor(&fieldModel->materialAnim, 2);
    Motion_Dtor(&fieldModel->motion, 2);
    ColorAnim_Dtor((ColorAnim *)&fieldModel->colorAnim, 2);
    UvAnimData_Dtor((UvAnimData *)&fieldModel->uvAnim, 2);
    Mem_Free(fieldModel);
}

Model *FieldModel_AcquireInstance(FieldModel *fieldModel)
{
    int i;
    for (i = 0; i < fieldModel->modelCount; i++) {
        if (!fieldModel->models[i].used) {
            fieldModel->models[i].used = 1;
            Model_ResetPlayback((Model *)&fieldModel->models[i]);
            return (Model *)&fieldModel->models[i];
        }
    }
    return 0;
}

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct T {
    char pad[0x88];
    int motionCount;

    T() { Model_Ctor(this); }
};

void *FieldModel_NewInstance(int **fieldModel)
{
    T *instance = new (
        Heap_NewOrFail(Heap_Get(3), 0x230, 0x23, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D)) T;
    Model_InitFrom((Model *)instance, (Model *)*fieldModel, **fieldModel, 0);
    Model_CopyAnims((Model *)instance, (Model *)*fieldModel);
    if (instance->motionCount)
        Model_PlayMotion((Model *)instance, 0, 0, 1, 0, 0.0f);
    return instance;
}

void FieldModel_ReleaseInstance(FieldModel *fieldModel, Model *instance)
{
    int i;
    for (i = 0; i < fieldModel->modelCount; i++) {
        if (&fieldModel->models[i].model != instance)
            continue;
        fieldModel->models[i].used = 0;
        Model_FreeBoneTweens(&fieldModel->models[i].model);
        Model_FreeMaterialTweens(&fieldModel->models[i].model);
        break;
    }
}
