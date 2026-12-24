#include "game/libc_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/screen_filter_globals.h"

void ScreenFilter_Clear(void)
{
    (int)memset((&g_ScreenFilter), 0, 0x38);
}
