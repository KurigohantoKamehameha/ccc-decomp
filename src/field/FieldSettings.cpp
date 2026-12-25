#include "game/field_screen_globals.h"
#include "game/field_settings_funcs.h"
#include "game/mem_funcs.h"

void *FieldSettings_Ctor(void *self)
{
    int none;
    none = -1;
    *((int *)(((signed char *)self) + 0)) = 0;
    *((float *)(((signed char *)self) + 4)) = 0.0f;
    *((float *)(((signed char *)self) + 8)) = 0.0f;
    *((int *)(((signed char *)self) + 0xC)) = 0;
    *((int *)(((signed char *)self) + 0x10)) = 0;
    *((int *)(((signed char *)self) + 0x14)) = none;
    *((int *)(((signed char *)self) + 0x18)) = 0;
    *((float *)(((signed char *)self) + 0x1C)) = 0.0f;
    *((float *)(((signed char *)self) + 0x20)) = 0.0f;
    *((int *)(((signed char *)self) + 0x24)) = 0;
    *((int *)(((signed char *)self) + 0x28)) = -1;
    *((float *)(((signed char *)self) + 0x2C)) = 0.0f;
    *((float *)(((signed char *)self) + 0x30)) = 0.0f;
    *((int *)(((signed char *)self) + 0x34)) = 0;
    *((int *)(((signed char *)self) + 0x38)) = 0;
    *((int *)(((signed char *)self) + 0x3C)) = 0;
    *((int *)(((signed char *)self) + 0x40)) = 0;
    *((int *)(((signed char *)self) + 0x44)) = 0;
    return self;
}

void FieldSettings_Dtor(void *settings, int flags)
{
    if (settings && (flags & 1))
        Mem_Free(settings);
}

void FieldSettings_InitStatic(void)
{
    FieldSettings_Ctor(g_SavedFieldState);
}
