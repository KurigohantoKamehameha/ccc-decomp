#include "game/screen_fx_funcs.h"

extern "C" int FieldScreen_GetScriptVar15Ptr();

int ScreenFx_GetScriptVar15Ptr(void)
{
    return FieldScreen_GetScriptVar15Ptr();
}
