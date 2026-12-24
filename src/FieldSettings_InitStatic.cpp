#include "game/field_settings_funcs.h"

extern "C" char g_SavedFieldState[];

void FieldSettings_InitStatic(void)
{
    FieldSettings_Ctor(g_SavedFieldState);
}
