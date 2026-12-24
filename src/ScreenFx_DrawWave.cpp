#include "game/screen_fx_funcs.h"

extern "C" int FieldScreen_DrawWave();

void ScreenFx_DrawWave(void)
{
    FieldScreen_DrawWave();
}
