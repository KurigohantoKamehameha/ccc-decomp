#include "game/color_anim_funcs.h"
#include "game/field_model_slot_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/uv_anim_data_funcs.h"

void *FieldModelSlot_Ctor(void *arg0)
{
    (*(int *)((char *)arg0 + 0)) = 0;
    Model_Ctor(((void *)((signed char *)arg0 + 0x10)));
    UvAnimData_Ctor(((void *)((signed char *)arg0 + 0x240)));
    ColorAnim_Ctor((ColorAnim *)(void *)((signed char *)arg0 + 0x264));
    Motion_Ctor((Motion *)(void *)((signed char *)arg0 + 0x26C));
    MaterialAnim_Ctor((MaterialAnim *)(void *)((signed char *)arg0 + 0x274));
    PaletteAnim_Ctor((PaletteAnim *)(void *)((signed char *)arg0 + 0x280));
    (*(int *)((char *)arg0 + 0x6A0)) = 0;
    (*(int *)((char *)arg0 + 0x6A4)) = 0;
    (*(int *)((char *)arg0 + 0x6A8)) = 0;
    (*(float *)((char *)arg0 + 0x6AC)) = 0.0f;
    (*(float *)((char *)arg0 + 0x6B0)) = 0.0f;
    return arg0;
}

void FieldModelSlot_Dtor(int p0, int p1)
{
    if (!(p0 == 0)) {
        PaletteAnim_Dtor((PaletteAnim *)((char *)p0 + 640), 0x2);
        MaterialAnim_Dtor(((char *)p0 + 628), 0x2);
        Motion_Dtor(((char *)p0 + 620), 0x2);
        ColorAnim_Dtor((ColorAnim *)((char *)p0 + 612), 0x2);
        UvAnimData_Dtor((UvAnimData *)((char *)p0 + 576), 0x2);
        Model_Dtor((Model *)((char *)p0 + 16), 0x2);
        if (!((p1 & 0x1) == 0)) {
            Mem_Free((void *)p0);
        }
    }
    return;
}
