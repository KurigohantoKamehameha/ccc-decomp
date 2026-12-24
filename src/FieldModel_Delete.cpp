#include "game/funcs.h"
#include "game/field_model.h"

extern "C" {
void ColorAnim_Unload(void *);
void MaterialAnim_Release(void *);
void Motion_Release(void *);
void Motion_Dtor(void *, int);
void Heap3_Delete(void *);
void FieldModelInstance_Dtor(void *, int);
void func_08988788(void *, int, int, void *, void *, int);
void __vec_delete(void *, int, int, void *, int, int);
void PaletteAnim_Dtor(void *, int);
void MaterialAnim_Dtor(void *, int);
void ColorAnim_Dtor(void *, int);
void UvAnimData_Dtor(void *, int);

void FieldModel_Delete(FieldModel *fieldModel)
{
    if (fieldModel == 0)
        return;
    ColorAnim_Unload(&fieldModel->colorAnim);
    MaterialAnim_Release(&fieldModel->materialAnim);
    Motion_Release(&fieldModel->motion);
    ColorAnim_Unload(&fieldModel->colorAnim);
    if (fieldModel->motions)
        func_08988788(fieldModel->motions, -1, 8, Motion_Dtor, Heap3_Delete, 0);
    if (fieldModel->models)
        __vec_delete(fieldModel->models, -1, 0x240, FieldModelInstance_Dtor, 1, 0);
    PaletteAnim_Dtor(&fieldModel->paletteAnim, 2);
    MaterialAnim_Dtor(&fieldModel->materialAnim, 2);
    Motion_Dtor(&fieldModel->motion, 2);
    ColorAnim_Dtor(&fieldModel->colorAnim, 2);
    UvAnimData_Dtor(&fieldModel->uvAnim, 2);
    Mem_Free(fieldModel);
}
}
