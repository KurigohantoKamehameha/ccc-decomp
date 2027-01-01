#include "game/ref.h"
#include "game/addr.h"
#include "game/field_model.h"
#include "game/color_anim_funcs.h"
#include "game/field_model_funcs.h"
#include "game/field_model_instance_funcs.h"
#include "game/heap3_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/new_size.h"
#include "game/palette_anim_funcs.h"
#include "game/path_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/model.h"

extern "C" {
void func_08988788(void *, int, int, void *, void *, int);
void __vec_delete(void *, int, int, void *, int, int);
void *__vec_new(int, int, int, void (*)(void));
}

void FieldModel_PlayAnim(int *fieldModel, int modelIndex, int motionIndex)
{
    unsigned int *model;

    model = (unsigned int *)AS_POINTER(*fieldModel + modelIndex * 0x240);
    Model_AddMotion((Model *)model, (Motion *)((Addr)((FieldModel *)fieldModel)->motions + motionIndex * 8));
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

inline void *operator new(NewSize, void *p)
{
    return p;
}

struct T {
    char pad[0x88];
    int motionCount;

    T() { Model_Ctor(this); }
};

void *FieldModel_NewInstance(REF(int) * fieldModel)
{
    T *instance = new (Heap_NewOrFail(
        Heap_Get(HEAP_GAME), 0x230, 0x23, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D)) T;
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

void FieldModel_SetPaletteAnim(
    FieldModel *fieldModel, int texId, int row, int start, int backwards, int count, float speed)
{
    int i;
    Addr texture = Model_GetTexture(&fieldModel->models->model, texId);
    if (texture == 0)
        return;
    PaletteAnim_SetParams(&fieldModel->paletteAnim, row, start, backwards, count, speed);
    PaletteAnim_SetTexture(&fieldModel->paletteAnim, (Texture *)texture);
    for (i = 0; i < fieldModel->modelCount; i++)
        Model_SetFlags(&fieldModel->models[i].model, MODEL_TEXTURES_CHANGE);
}

struct UvAnimDataInit {
    int w[9];

    UvAnimDataInit() { UvAnimData_Ctor(this); }
};

struct ColorAnimInit {
    int w[2];

    ColorAnimInit() { ColorAnim_Ctor((ColorAnim *)this); }
};

struct MotionInit {
    int w[2];

    MotionInit() { Motion_Ctor((Motion *)this); }
};

struct MaterialAnimInit {
    int w[3];

    MaterialAnimInit() { MaterialAnim_Ctor((MaterialAnim *)this); }
};

struct PaletteAnimInit {
    int w[264];

    PaletteAnimInit() { PaletteAnim_Ctor((PaletteAnim *)this); }
};

struct FieldModelInit {
    REF(FieldModelInstance) models;
    char name[32];
    UvAnimDataInit uvAnim;
    ColorAnimInit colorAnim;
    MotionInit motion;
    MaterialAnimInit materialAnim;
    int motions, pad68[2];
    PaletteAnimInit paletteAnim;
    int category, modelCount, flags, pad49C;

    static void *operator new(NewSize n) { return Mem_New(n); }
};

char *FieldModel_New(char *name, int instanceCount, short loadFlags, unsigned int modelFlags, float scale)
{
    FieldModelInit *fieldModel = new FieldModelInit;
    fieldModel->models = (FieldModelInstance *)__vec_new(0, instanceCount, 0x240, (void (*)())FieldModelInstance_Ctor);
    fieldModel->motions = 0;
    if (loadFlags & FIELD_MODEL_LOAD_ONE_LIST_FIELD)
        modelFlags |= MODEL_ONE_LIST_FIELD;
    if (loadFlags & FIELD_MODEL_LOAD_ONE_LIST_CHARA)
        modelFlags |= MODEL_ONE_LIST_CHARA;
    Model_Load((unsigned int *)fieldModel->models, (UAddr)name, modelFlags | MODEL_OWN_TEXTURES, 0);
    Model_SetScale(&fieldModel->models->model, scale);
    fieldModel->models->used = 0;
    Model_ShowMesh(&fieldModel->models->model, "brectShape", 0);
    for (int i = 1; i < instanceCount; i++) {
        Model_InitFrom(&fieldModel->models[i].model, &fieldModel->models->model, 0, 0);
        Model_SetScale(&fieldModel->models[i].model, scale);
        fieldModel->models[i].used = 0;
        Model_ShowMesh(&fieldModel->models[i].model, "brectShape", 0);
    }
    fieldModel->category = -1;
    fieldModel->flags = 0;
    fieldModel->modelCount = instanceCount;
    if (loadFlags) {
#ifdef CCC_PORT
        // The longest names need 34 characters. On the PSP the end lands where it does no harm.
        char base[64];
        char path[64];
#else
        char base[32];
        char path[32];
#endif
        Path_StripExt(name, base);
        if (loadFlags & FIELD_MODEL_LOAD_UV_ANIM) {
            sprintf(path, "%s.Imta", base);
            UvAnimData_LoadFile((UvAnimData *)&fieldModel->uvAnim, path);
            for (int i = 0; i < instanceCount; i++)
                Model_SetUvAnim(&fieldModel->models[i].model, (int *)(&fieldModel->uvAnim));
        }
        if (loadFlags & FIELD_MODEL_LOAD_MATERIAL_ANIM) {
            sprintf(path, "%s.Impt", base);
            MaterialAnim_LoadFile((MaterialAnim *)&fieldModel->materialAnim, path);
            for (int i = 0; i < instanceCount; i++)
                Model_SetMaterialAnim(&fieldModel->models[i].model, (MaterialAnim *)&fieldModel->materialAnim);
        }
        if (loadFlags & FIELD_MODEL_LOAD_MOTION) {
            sprintf(path, "%s.Imm", base);
            Motion_LoadFile((Motion *)&fieldModel->motion, path);
            fieldModel->motion.w[1] = 0;
            for (int i = 0; i < instanceCount; i++) {
                Model_AddMotion(&fieldModel->models[i].model, (Motion *)&fieldModel->motion);
                Model_PlayMotion(&fieldModel->models[i].model, 0, 0, 1, 0, 0.0f);
            }
        }
        if (loadFlags & FIELD_MODEL_LOAD_COLOR_ANIM) {
            sprintf(path, "%s.Imma", base);
            ColorAnim_Load((ColorAnim *)&fieldModel->colorAnim, path);
            for (int i = 0; i < instanceCount; i++)
                Model_SetColorAnim(&fieldModel->models[i].model, (Addr)(&fieldModel->colorAnim));
        }
    }
    return (char *)fieldModel;
}

void FieldModel_SetLoop(FieldModel *model, int loop)
{
    for (int i = 0; i < model->modelCount; i++) {
        FieldModelInstance *instance = &model->models[i];
        instance->model.loop = loop != 0;
    }
}
