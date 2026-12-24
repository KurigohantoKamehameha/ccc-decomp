#include "game/field_screen_funcs.h"

extern "C" {
extern char g_ScreenBars;

void *FieldScreen_GetScriptVar14Ptr(void)
{
    return (&g_ScreenBars) + 4;
}
}
