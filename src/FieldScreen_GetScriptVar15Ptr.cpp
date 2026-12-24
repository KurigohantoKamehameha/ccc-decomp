#include "game/field_screen_funcs.h"
#include "game/field_screen_globals.h"

extern "C" {

void *FieldScreen_GetScriptVar15Ptr(void)
{
    return (((char *)g_ScreenBars)) + 8;
}
}
