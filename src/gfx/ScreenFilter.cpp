#include "game/libc_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/screen_filter_globals.h"

void *ScreenFilter_Get(void)
{
    return ((char *)&g_ScreenFilter);
}

void ScreenFilter_Clear(void)
{
    (int)memset(&g_ScreenFilter, 0, 0x38);
}

void ScreenFilter_Set(int src)
{
    memcpy(&g_ScreenFilter, (const void *)src, 0x38);
}

void ScreenFilter_SetEnabled(int enabled)
{
    (*(int *)&g_ScreenFilter) = enabled;
}
