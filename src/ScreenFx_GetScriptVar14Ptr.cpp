#include "game/screen_fx_funcs.h"

extern "C" int FieldScreen_GetScriptVar14Ptr();

int ScreenFx_GetScriptVar14Ptr(void)
{
    return FieldScreen_GetScriptVar14Ptr();
}
