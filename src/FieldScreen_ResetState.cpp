#include "game/field_screen_funcs.h"
#include "game/libc_funcs.h"
#include "game/screen_filter_funcs.h"

extern "C" char g_SavedScreenFilter[];
extern "C" char g_SavedFieldState[];

void FieldScreen_ResetState(void)
{
    memset((&g_SavedScreenFilter), 0, 0x38);
    memset((&g_SavedFieldState), 0, 0x48);
    ScreenFilter_Clear();
}
