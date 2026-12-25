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

void FieldModel_PlayAnim(int *param_1, int param_2, int param_3)
{
    unsigned int *puVar1;

    puVar1 = (unsigned int *)(*param_1 + param_2 * 0x240);
    Model_AddMotion((Model *)puVar1, (Motion *)(param_1[0x19] + param_3 * 8));
    Model_PlayMotion((Model *)puVar1, 0, 0, 1, '\0', 0.0);
    return;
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
    PaletteAnim_Dtor((PaletteAnim *)&fieldModel->paletteAnim, 2);
    MaterialAnim_Dtor(&fieldModel->materialAnim, 2);
    Motion_Dtor(&fieldModel->motion, 2);
    ColorAnim_Dtor((ColorAnim *)&fieldModel->colorAnim, 2);
    UvAnimData_Dtor((UvAnimData *)&fieldModel->uvAnim, 2);
    Mem_Free(fieldModel);
}

int FieldModel_AcquireInstance(int *param_1)
{
    int iVar1;
    int iVar2;
    int iVar3;

    iVar1 = 0;
    if (iVar1 < param_1[0x125]) {
        iVar2 = *param_1;
        iVar3 = 0;
        do {
            iVar1 = iVar1 + 1;
            if (*(char *)(iVar2 + 0x230) == '\0') {
                *(unsigned char *)(iVar2 + 0x230) = 1;
                Model_ResetPlayback((void *)(*param_1 + iVar3));
                return *param_1 + iVar3;
            }
            iVar3 = iVar3 + 0x240;
            iVar2 = iVar2 + 0x240;
        } while (iVar1 < param_1[0x125]);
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

void *FieldModel_NewInstance(int **arg0)
{
    T *p = new (Heap_NewOrFail(Heap_Get(3), 0x230, 0x23, 0x10, D_089BDAE0, 0x9D)) T;
    Model_InitFrom((Model *)p, (Model *)*arg0, **arg0, 0);
    Model_CopyAnims((Model *)p, (Model *)*arg0);
    if (p->motionCount)
        Model_PlayMotion((Model *)p, 0, 0, 1, 0, 0.0f);
    return p;
}

struct E {
    char p[0x230];
    unsigned char used;
    char q[0x240 - 0x231];
};

struct O {
    struct E *models;
    char p[0x494 - 4];
    int modelCount;
};

void FieldModel_ReleaseInstance(void *o, void *p)
{
    int i;
    for (i = 0; i < ((O *)o)->modelCount; i++) {
        if (&((O *)o)->models[i] != (E *)p)
            continue;
        ((O *)o)->models[i].used = 0;
        Model_FreeBoneTweens((Model *)(&((O *)o)->models[i]));
        Model_FreeMaterialTweens((Model *)(&((O *)o)->models[i]));
        break;
    }
}
