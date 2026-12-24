#include "game/screen_filter_funcs.h"
#include "game/screen_filter_globals.h"

void ScreenFilter_SetEnabled(int x)
{
    (*(int *)&g_ScreenFilter) = x;
}
