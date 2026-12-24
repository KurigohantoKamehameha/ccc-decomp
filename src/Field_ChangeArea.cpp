#include "game/field_scene.h"
#include "game/field_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
void Field_ChangeArea(int a)
{
    struct FieldScene *f = (FieldScene *)Field_Get();
    if (!f)
        return;
    f->areaId = a;
    if (a == 0x20 || a == 0x21)
        TexBank_SetUseEdram(0);
    else
        TexBank_SetUseEdram(1);
    if (f->fadeOutFrames > 0) {
        if (!f->whiteFade)
            ScreenFx_StartFieldFade(0, 0xFF000000, f->fadeOutFrames);
        else
            ScreenFx_StartFieldFade(0xFFFFFF, 0xFFFFFFFF, f->fadeOutFrames);
        f->state = 13;
    } else
        f->state = 8;
}
}
