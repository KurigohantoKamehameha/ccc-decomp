#include "game/screen_filter_funcs.h"

extern "C" int g_ScreenFilter;

void ScreenFilter_SetEnabled(int x)
{
    g_ScreenFilter = x;
}
