#include "game/field_screen_funcs.h"
#include "game/screen_filter_funcs.h"

extern "C" int g_SavedScreenFilter;

void FieldScreen_SetFilterOn(unsigned char a)
{
    int *p = (int *)ScreenFilter_Get();
    *p = a ? g_SavedScreenFilter : 0;
}
