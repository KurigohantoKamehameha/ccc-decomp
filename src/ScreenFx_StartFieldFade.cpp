#include "game/screen_fx_funcs.h"

extern "C" int FieldScreen_StartFieldFade(int, int, int);

void ScreenFx_StartFieldFade(int a, int b, int c)
{
    FieldScreen_StartFieldFade(a, b, c);
}
