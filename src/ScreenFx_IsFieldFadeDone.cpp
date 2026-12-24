#include "game/screen_fx_funcs.h"

extern "C" int FieldScreen_IsFieldFadeDone();

int ScreenFx_IsFieldFadeDone(void)
{
    return FieldScreen_IsFieldFadeDone();
}
