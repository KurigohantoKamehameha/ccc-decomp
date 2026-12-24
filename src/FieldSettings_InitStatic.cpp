#include "game/field_settings_funcs.h"
#include "game/field_screen_globals.h"

void FieldSettings_InitStatic(void)
{
    FieldSettings_Ctor(g_SavedFieldState);
}
