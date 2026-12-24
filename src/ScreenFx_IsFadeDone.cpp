#include "game/screen_fx_funcs.h"

extern "C" int FieldScreen_IsFadeDone();

int ScreenFx_IsFadeDone(void)
{
    return FieldScreen_IsFadeDone();
}
