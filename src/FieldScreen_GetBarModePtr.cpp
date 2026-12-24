#include "game/field_screen_funcs.h"

extern "C" char g_ScreenBars[];

void *FieldScreen_GetBarModePtr(int arg0, int arg1, int arg2, int arg3)
{
    return g_ScreenBars;
}
