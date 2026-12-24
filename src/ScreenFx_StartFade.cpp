#include "game/screen_fx_funcs.h"

extern "C" int FieldScreen_StartFade(int, int, int, int);

int ScreenFx_StartFade(int a, int b, int c, int d)
{
    return FieldScreen_StartFade(a, b, c, d);
}
