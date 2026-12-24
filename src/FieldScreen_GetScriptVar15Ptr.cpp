#include "game/field_screen_funcs.h"

extern "C" {
extern char g_ScreenBars;

void *FieldScreen_GetScriptVar15Ptr(void)
{
    return (&g_ScreenBars) + 8;
}
}
