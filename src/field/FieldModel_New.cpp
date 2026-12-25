#include "game/field_model.h"
#include "game/material_anim_funcs.h"
#include "game/model_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/field_model_instance_funcs.h"
#include "game/mem_funcs.h"
#include "game/path_funcs.h"
#include "game/color_anim_funcs.h"
#include "game/motion_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
void *__vec_new(int, int, int, void (*)(void));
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
    int w[6];

    MaterialAnimInit() { MaterialAnim_Ctor((MaterialAnim *)this); }
};

struct PaletteAnimInit {
    int w[264];

    PaletteAnimInit() { PaletteAnim_Ctor((PaletteAnim *)this); }
};

struct FieldModelInit {
    FieldModelInstance *models;
    char name[32];
    UvAnimDataInit uvAnim;
    ColorAnimInit colorAnim;
    MotionInit motion;
    MaterialAnimInit materialAnim;
    PaletteAnimInit paletteAnim;
    int category, modelCount, flags, pad49C;

    static void *operator new(unsigned n) { return Mem_New(n); }
};

extern "C" char *FieldModel_New(char *name, int n, short flags, unsigned int fl, float f)
{
    FieldModelInit *fieldModel = new FieldModelInit;
    fieldModel->models = (FieldModelInstance *)__vec_new(0, n, 0x240, (void (*)())FieldModelInstance_Ctor);
    fieldModel->materialAnim.w[3] = 0;
    if (flags & 0x10)
        fl |= 0x10;
    if (flags & 0x20)
        fl |= 8;
    Model_Load((unsigned int *)fieldModel->models, (unsigned int)name, fl | 2, 0);
    Model_SetScale(&fieldModel->models->model, f);
    fieldModel->models->used = 0;
    Model_ShowMesh(&fieldModel->models->model, "brectShape", 0);
    for (int i = 1; i < n; i++) {
        Model_InitFrom(&fieldModel->models[i].model, &fieldModel->models->model, 0, 0);
        Model_SetScale(&fieldModel->models[i].model, f);
        fieldModel->models[i].used = 0;
        Model_ShowMesh(&fieldModel->models[i].model, "brectShape", 0);
    }
    fieldModel->category = -1;
    fieldModel->flags = 0;
    fieldModel->modelCount = n;
    if (flags) {
        char base[32];
        char path[32];
        Path_StripExt(name, base);
        if (flags & 1) {
            sprintf(path, "%s.Imta", base);
            UvAnimData_LoadFile((UvAnimData *)&fieldModel->uvAnim, path);
            for (int i = 0; i < n; i++)
                Model_SetUvAnim(&fieldModel->models[i].model, (int *)(&fieldModel->uvAnim));
        }
        if (flags & 2) {
            sprintf(path, "%s.Impt", base);
            MaterialAnim_LoadFile((MaterialAnim *)&fieldModel->materialAnim, path);
            for (int i = 0; i < n; i++)
                Model_SetMaterialAnim(&fieldModel->models[i].model, (MaterialAnim *)&fieldModel->materialAnim);
        }
        if (flags & 4) {
            sprintf(path, "%s.Imm", base);
            Motion_LoadFile((Motion *)&fieldModel->motion, path);
            fieldModel->motion.w[1] = 0;
            for (int i = 0; i < n; i++) {
                Model_AddMotion(&fieldModel->models[i].model, (Motion *)&fieldModel->motion);
                Model_PlayMotion(&fieldModel->models[i].model, 0, 0, 1, 0, 0.0f);
            }
        }
        if (flags & 8) {
            sprintf(path, "%s.Imma", base);
            ColorAnim_Load((ColorAnim *)&fieldModel->colorAnim, path);
            for (int i = 0; i < n; i++)
                Model_SetColorAnim(&fieldModel->models[i].model, (int)(&fieldModel->colorAnim));
        }
    }
    return (char *)fieldModel;
}
