#include "game/field_screen_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/field_screen_globals.h"

void FieldScreen_SetFilterOn(unsigned char a)
{
    int *p = (int *)ScreenFilter_Get();
    *p = a ? (*(int *)&g_SavedScreenFilter) : 0;
}
