#include "game/libc_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/screen_filter_globals.h"

void ScreenFilter_Set(int p0)
{
    memcpy((&g_ScreenFilter), (const void *)p0, 0x38);
}
