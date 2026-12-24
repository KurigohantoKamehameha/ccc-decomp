#include "game/screen_filter_funcs.h"
#include "game/screen_filter_globals.h"

void *ScreenFilter_Get(void)
{
    return ((char *)&g_ScreenFilter);
}
