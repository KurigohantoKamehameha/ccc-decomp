#include "game/screen_filter_funcs.h"

extern "C" char g_ScreenFilter[];

void *ScreenFilter_Get(void)
{
    return g_ScreenFilter;
}
