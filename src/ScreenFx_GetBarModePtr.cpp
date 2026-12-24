#include "game/screen_fx_funcs.h"

extern "C" int FieldScreen_GetBarModePtr();

int ScreenFx_GetBarModePtr(void)
{
    return FieldScreen_GetBarModePtr();
}
