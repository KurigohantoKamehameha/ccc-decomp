#include "game/field_screen_funcs.h"
#include "game/screen_fx_funcs.h"

void ScreenFx_SetFilterOn(int p0)
{
    FieldScreen_SetFilterOn((p0 & 0xFF));
}
