#include "game/field_settings_funcs.h"
#include "game/mem_funcs.h"

void FieldSettings_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
