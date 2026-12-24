#include "game/field_screen_funcs.h"
#include "game/libc_funcs.h"
#include "game/screen_filter_funcs.h"

extern "C" char g_SavedScreenFilter[];
extern "C" char g_SavedFieldState[];

int FieldScreen_ResetState(int arg0, int arg1, int arg2, int arg3)
{
    memset((&g_SavedScreenFilter), 0, 0x38);
    memset((&g_SavedFieldState), 0, 0x48);
    int r2 = ScreenFilter_Clear();
    return r2;
}
