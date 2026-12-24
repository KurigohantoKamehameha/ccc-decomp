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

void FieldModel_Delete(FieldModel *o)
{
    if (o == 0)
        return;
    ColorAnim_Unload(&o->colorAnim);
    MaterialAnim_Release(&o->materialAnim);
    Motion_Release(&o->motion);
    ColorAnim_Unload(&o->colorAnim);
    if (o->motions)
        func_08988788(o->motions, -1, 8, Motion_Dtor, Heap3_Delete, 0);
    if (o->models)
        __vec_delete(o->models, -1, 0x240, FieldModelInstance_Dtor, 1, 0);
    PaletteAnim_Dtor(&o->paletteAnim, 2);
    MaterialAnim_Dtor(&o->materialAnim, 2);
    Motion_Dtor(&o->motion, 2);
    ColorAnim_Dtor(&o->colorAnim, 2);
    UvAnimData_Dtor(&o->uvAnim, 2);
    Mem_Free(o);
}
}
