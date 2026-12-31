#include "game/addr.h"
#include "game/bg_field_model.h"
#include "game/color_anim_funcs.h"
#include "game/field_model_slot_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/uv_anim_data_funcs.h"

void *FieldModelSlot_Ctor(void *slotArg)
{
    BgFieldModel *slot = (BgFieldModel *)slotArg;
    slot->flags = 0;
    Model_Ctor(&slot->model);
    UvAnimData_Ctor(slot->uvAnim);
    ColorAnim_Ctor((ColorAnim *)&slot->colorAnim);
    Motion_Ctor((Motion *)&slot->motion);
    MaterialAnim_Ctor((MaterialAnim *)slot->materialAnim);
    PaletteAnim_Ctor(&slot->paletteAnim);
    slot->fadeActive = 0;
    slot->fadeDuration = 0;
    slot->fadeTime = 0;
    slot->fadeFrom = 0.0f;
    slot->fadeTo = 0.0f;
    return slot;
}

void FieldModelSlot_Dtor(Addr slot, int flags)
{
    if (slot) {
        PaletteAnim_Dtor(&((BgFieldModel *)slot)->paletteAnim, 2);
        MaterialAnim_Dtor(((BgFieldModel *)slot)->materialAnim, 2);
        Motion_Dtor(&((BgFieldModel *)slot)->motion, 2);
        ColorAnim_Dtor((ColorAnim *)&((BgFieldModel *)slot)->colorAnim, 2);
        UvAnimData_Dtor((UvAnimData *)((BgFieldModel *)slot)->uvAnim, 2);
        Model_Dtor(&((BgFieldModel *)slot)->model, 2);
        if (flags & 1) {
            Mem_Free((void *)slot);
        }
    }
}
