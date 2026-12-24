#include "game/field_model.h"
#include "game/color_anim_funcs.h"
#include "game/field_model_funcs.h"
#include "game/field_model_instance_funcs.h"
#include "game/heap3_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/motion_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/uv_anim_data_funcs.h"

extern "C" {
void func_08988788(void *, int, int, void *, void *, int);
void __vec_delete(void *, int, int, void *, int, int);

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
}
