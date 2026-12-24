#include "game/screen_fx_funcs.h"

extern "C" int FieldScreen_ResetState();

void ScreenFx_Reset(void)
{
    FieldScreen_ResetState();
}
