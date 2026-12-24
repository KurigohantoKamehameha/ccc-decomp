#include "game/field_settings_funcs.h"

extern "C" char g_SavedFieldState[];

int FieldSettings_InitStatic(void)
{
    return (int)FieldSettings_Ctor(g_SavedFieldState);
}
