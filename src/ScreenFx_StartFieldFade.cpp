#include "game/screen_fx_funcs.h"

extern "C" int FieldScreen_StartFieldFade(int, int, int);

int ScreenFx_StartFieldFade(int a, int b, int c)
{
    return FieldScreen_StartFieldFade(a, b, c);
}
