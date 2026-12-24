#include "game/libc_funcs.h"
#include "game/screen_filter_funcs.h"

extern "C" char g_ScreenFilter[];

int ScreenFilter_Clear(void)
{
    int r0 = (int)memset((&g_ScreenFilter), 0, 0x38);
    return r0;
}
