#include "game/field_screen_funcs.h"
#include "game/screen_fx_funcs.h"

void ScreenFx_SaveOrRestore(int p0)
{
    FieldScreen_SaveOrRestore((p0 & 0xFF));
}
