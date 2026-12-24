#include "game/field_screen_funcs.h"

extern "C" {
extern char g_ScreenBars;

void *FieldScreen_GetScriptVar14Ptr(int arg0, int arg1, int arg2, int arg3)
{
    return (&g_ScreenBars) + 4;
}
}
