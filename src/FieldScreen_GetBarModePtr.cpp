#include "game/field_screen_funcs.h"

extern "C" char g_ScreenBars[];

void *FieldScreen_GetBarModePtr(void)
{
    return g_ScreenBars;
}
